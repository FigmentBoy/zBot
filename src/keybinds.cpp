#include <imgui-cocos.hpp>
#include "gui.hpp"
#include "zBot.hpp"
#include <Geode/Bindings.hpp>
#include <Geode/modify/LoadingLayer.hpp>
using namespace geode::prelude;

$on_game(Loaded){
    zBot* mgr = zBot::get();

    listenForKeybindSettingPresses("gui_toggle", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !ImGui::GetIO().WantCaptureKeyboard) {
            GUI* gui = GUI::get();
            gui->visible = !gui->visible;

            auto pl = PlayLayer::get();

            if (!gui->visible && pl && !pl->m_isPaused) {
                PlatformToolbox::hideCursor();
            }
        }
    });

    listenForKeybindSettingPresses("frame_advance", [=](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !ImGui::GetIO().WantCaptureKeyboard) {
            mgr->frameAdvance = !mgr->frameAdvance;
        }
    });

    listenForKeybindSettingPresses("advance_frame", [=](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !ImGui::GetIO().WantCaptureKeyboard) {
            mgr->doAdvance = !mgr->doAdvance;
        }
    });

    listenForKeybindSettingPresses("toggle_playback", [=](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (!down || repeat || ImGui::GetIO().WantCaptureKeyboard || mgr->state == RECORD) {
            return;
        }

        if (mgr->state == PLAYBACK) {
            mgr->state = NEUTRAL;
        } else if (mgr->currentReplay && PlayLayer::get()) {
            mgr->state = PLAYBACK;
        }
    });

    listenForKeybindSettingPresses("toggle_recording", [=](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (!down || repeat || ImGui::GetIO().WantCaptureKeyboard) {
            return;
        }

        if (mgr->state == RECORD) {
            mgr->stopRecording();
        } else if (PlayLayer::get() && !mgr->startRecording()) {
            log::warn("Recording cannot start while Click Between Steps or Click On Steps is enabled.");
        }
    });
}