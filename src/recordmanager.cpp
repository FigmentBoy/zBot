#include "zBot.hpp"
#include "replay.hpp"
#include "gui.hpp"

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
using namespace geode::prelude;

class $modify(GJBaseGameLayer) {
    void handleButton(bool down, int button, bool p1) {
        GJBaseGameLayer::handleButton(down, button, p1);

        zBot* mgr = zBot::get();

        if (mgr->state == RECORD) {
            bool p2 = !p1 && m_levelSettings->m_twoPlayerMode && m_gameState.m_isDualMode;
            mgr->currentReplay->addInput(m_gameState.m_currentProgress - 1, button, p2, down);
        }
    }
};

class $modify(PlayLayer) {
    bool init(GJGameLevel* lvl, bool dontCreateObjects) {        
        zBot* mgr = zBot::get();
        bool recording = mgr->state == RECORD;
        
        if (recording) {
            mgr->createNewReplay(lvl);
        }

        bool result = PlayLayer::init(lvl, dontCreateObjects);
        if (!result) {
            return false;
        }

        if (!recording) {
            mgr->currentReplay = GUI::get()->key
                ? zReplay::findForLevel(lvl->m_levelID)
                : nullptr;
            mgr->state = NONE;
        }

        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();

        zBot* mgr = zBot::get();

        if (mgr->state == RECORD) {
            mgr->currentReplay->purgeAfter(m_gameState.m_currentProgress);
            mgr->currentReplay->addInput(m_gameState.m_currentProgress, static_cast<int>(PlayerButton::Jump), false, false);
            m_player1->m_isDashing = false;

            if (m_gameState.m_isDualMode && m_levelSettings->m_twoPlayerMode) {
                mgr->currentReplay->addInput(m_gameState.m_currentProgress, static_cast<int>(PlayerButton::Jump), true, false);
                m_player2->m_isDashing = false;
            }
        }
    }

    void levelComplete() {
        zBot* mgr = zBot::get();
        if (mgr->state == RECORD) mgr->currentReplay->save();
        PlayLayer::levelComplete();
    }

    void onExit() {
        zBot* mgr = zBot::get();
        if (mgr->state == RECORD) mgr->currentReplay->save();
        PlayLayer::onExit();
    }
};

