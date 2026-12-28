#ifndef _zbot_hpp
#define _zbot_hpp
#include "replay.hpp"
#include <Geode/Bindings.hpp>
using namespace geode::prelude;

enum zState {
    NEUTRAL, RECORD, PLAYBACK
};

enum zError {
    ERROR_NONE,
    KEY_NOT_FOUND_ERROR,
    KEY_INVALID_ERROR,
    CURL_FAILED_ERROR,
    INVALID_HWID_ERROR,
    UNKNOWN_ERROR,
    KEY_LINKED_DIFFERENT_COMPUTER_ERROR
};

class zBot {
public:
    zState state = NEUTRAL;
    zError error = ERROR_NONE;

    bool fmodified = false;

    float extraTPS = 0.f;

    bool disableRender = false;
    bool ignoreBypass = false;
    bool justLoaded = false;
    bool ignoreInput = false;
    bool frameAdvance = false;
    bool doAdvance = false;
    bool internalRenderer = false;
    bool speedHackAudio = true;
    bool clickbotEnabled = false;

    
    double speed = 1;
    double tps = 240.f;
    zReplay* currentReplay = nullptr;

    void createNewReplay(GJGameLevel* level) {
        currentReplay = new zReplay();
        currentReplay->levelInfo.id = level->m_levelID;
        currentReplay->levelInfo.name = level->m_levelName;
        currentReplay->name = std::to_string(level->m_levelID);
        currentReplay->framerate = tps;
    }

    bool startRecording() {
        auto playLayer = PlayLayer::get();
        if (playLayer &&
            (GameManager::get()->getGameVariable("0176") ||
             GameManager::get()->getGameVariable("0177"))) {
            return false;
        }

        if (playLayer) {
            createNewReplay(playLayer->m_level);
            currentReplay->purgeAfter(playLayer->m_gameState.m_currentProgress);
        } else {
            currentReplay = nullptr;
        }

        state = RECORD;
        return true;
    }

    void stopRecording() {
        if (state == RECORD && currentReplay) {
            currentReplay->save();
        }
        state = NEUTRAL;
    }

    static auto* get() {
        static zBot* instance = new zBot();
        return instance;
    }

    void playSound(bool p2, int button, bool down);
};

#endif