#include "zBot.hpp"
#include "replay.hpp"

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
using namespace geode::prelude;

int currIndex = 0;
#ifdef ZBOT_HAS_CLICKBOT
int clickBotIndex = 0;
#endif
zReplay* indexedReplay = nullptr;
zState indexedState = NEUTRAL;

class $modify(zGJBaseGameLayer, GJBaseGameLayer) {
    void processCommands(float delta, bool isHalfTick, bool isLastTick) {
        if (!zBot::get()->ignoreInput) {
            GJBaseGameLayer::processCommands(delta, isHalfTick, isLastTick);
        }

        zBot* mgr = zBot::get();

        if (mgr->state == PLAYBACK && mgr->currentReplay) {
            if (indexedReplay != mgr->currentReplay || indexedState != PLAYBACK) {
                currIndex = 0;
#ifdef ZBOT_HAS_CLICKBOT
                clickBotIndex = 0;
#endif

                while (currIndex < mgr->currentReplay->inputs.size() &&
                       mgr->currentReplay->inputs[currIndex].frame < m_gameState.m_currentProgress) {
                    currIndex++;
#ifdef ZBOT_HAS_CLICKBOT
                    clickBotIndex++;
#endif
                }

                indexedReplay = mgr->currentReplay;
            }
            indexedState = PLAYBACK;

            while (currIndex < mgr->currentReplay->inputs.size() && 
                   mgr->currentReplay->inputs[currIndex].frame < m_gameState.m_currentProgress) {
                
                auto input = mgr->currentReplay->inputs[currIndex++];
                GJBaseGameLayer::handleButton(input.down, input.button, !input.player2);
            }

#ifdef ZBOT_HAS_CLICKBOT
            int offset = mgr->currentReplay->framerate * 0.1;

            while (clickBotIndex < mgr->currentReplay->inputs.size() && 
                   mgr->currentReplay->inputs[clickBotIndex].frame < m_gameState.m_currentProgress + offset) {
                
                auto click = mgr->currentReplay->inputs[clickBotIndex++];
                mgr->playSound(click.player2, click.button, click.down);
            }
#endif
        }
        else {
            indexedState = mgr->state;
        }
    }
};

class $modify(PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();

        zBot* mgr = zBot::get();
        if (mgr->state == PLAYBACK) {
            mgr->tps = mgr->currentReplay->framerate;

            currIndex = 0;
#ifdef ZBOT_HAS_CLICKBOT
            clickBotIndex = 0;
#endif

            while (currIndex < mgr->currentReplay->inputs.size() && 
                   mgr->currentReplay->inputs[currIndex].frame < m_gameState.m_currentProgress) {
                currIndex++;
#ifdef ZBOT_HAS_CLICKBOT
                clickBotIndex++;
#endif
            }

#ifdef ZBOT_HAS_CLICKBOT
            while (clickBotIndex < mgr->currentReplay->inputs.size() && 
                   mgr->currentReplay->inputs[clickBotIndex].frame < m_gameState.m_currentProgress) {
                clickBotIndex++;
            }
#endif
            indexedReplay = mgr->currentReplay;
            indexedState = PLAYBACK;
        }
    }
};