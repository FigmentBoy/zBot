#ifndef _replay_hpp
#define _replay_hpp

#include <Geode/Geode.hpp>
#include <gdr/gdr.hpp>

using namespace geode::prelude;
#define ZBF_VERSION 3.0f

struct zInput : gdr::Input {
    zInput() = default;

    zInput(int frame, int button, bool player2, bool down)
        : Input(frame, button, player2, down) {}   
};

struct zReplay : gdr::Replay<zReplay, zInput> {
    std::string name;

    zReplay() : Replay("zBot", MOD_VERSION) {}

    void save() {
        author = GJAccountManager::get()->m_username;
        duration = inputs.size() > 0 ? inputs.back().frame / framerate : 0;

        auto dir = geode::prelude::Mod::get()->getSaveDir() / "replays";
        if (auto res = file::createDirectoryAll(dir); !res) {
            log::error("Failed to create replays directory: {}", res.unwrapErr());
            return;
        }

        auto data = exportData(false);

        if (auto res = file::writeBinary(dir / (name + ".gdr"), data); !res) {
            log::error("Failed to save replay {}: {}", name, res.unwrapErr());
        }
    }

    static zReplay* fromFile(const std::string& fileName) {
        auto dir = geode::prelude::Mod::get()->getSaveDir() / "replays";
        if (!file::createDirectoryAll(dir)) return nullptr;

        auto res = file::readBinary(dir / (fileName + ".gdr"));
        if (!res) res = file::readBinary(dir / fileName);
        if (!res) return nullptr;

        zReplay* ret = new zReplay();
        *ret = zReplay::importData(res.unwrap());
        ret->name = fileName;

        return ret;
    }

    static Result<zReplay*> importFromPath(const asp::fs::Path& sourcePath) {
        auto data = file::readBinary(sourcePath);
        if (!data) {
            return Err(
                std::string("Unable to read replay file: ") +
                data.unwrapErr().toString()
            );
        }

        auto fileNameView = sourcePath.filename();
        if (!fileNameView) {
            return Err("Selected file has no filename");
        }

        auto replayName = fileNameView->string();
        auto extension = replayName.find_last_of('.');
        if (extension != std::string::npos && extension > 0) {
            replayName.resize(extension);
        }
        if (replayName.empty()) {
            return Err("Selected file has an invalid filename");
        }

        zReplay imported;
        try {
            imported = zReplay::importData(data.unwrap());
        } catch (std::exception const& error) {
            return Err(std::string("Unsupported or invalid replay file: ") + error.what());
        }

        auto dir = geode::prelude::Mod::get()->getSaveDir() / "replays";
        if (auto result = file::createDirectoryAll(dir); !result) {
            return Err(
                std::string("Unable to create replays folder: ") +
                result.unwrapErr().toString()
            );
        }

        auto importName = replayName;
        auto importPath = dir / (importName + ".gdr");
        for (size_t suffix = 2; importPath.exists(); ++suffix) {
            importName = replayName + " (" + std::to_string(suffix) + ")";
            importPath = dir / (importName + ".gdr");
        }

        if (auto result = file::writeBinary(importPath, data.unwrap()); !result) {
            return Err(
                std::string("Unable to copy replay into zBot's replays folder: ") +
                result.unwrapErr().toString()
            );
        }

        auto replay = new zReplay();
        *replay = std::move(imported);
        replay->name = importName;
        return Ok(replay);
    }

    static zReplay* findForLevel(int levelID) {
        auto dir = geode::prelude::Mod::get()->getSaveDir() / "replays";
        if (auto res = file::createDirectoryAll(dir); !res) {
            log::error("Failed to create replays directory: {}", res.unwrapErr());
            return nullptr;
        }

        auto files = file::readDirectory(dir);
        if (!files) {
            log::error("Failed to scan replays directory: {}", files.unwrapErr());
            return nullptr;
        }

        auto expectedFileName = std::to_string(levelID) + ".gdr";
        zReplay* metadataMatch = nullptr;

        for (auto const& path : files.unwrap()) {
            auto fileNameView = path.filename();
            if (!fileNameView) {
                continue;
            }
            auto fileName = fileNameView->string();
            if (fileName.size() <= 4 || fileName.substr(fileName.size() - 4) != ".gdr") {
                continue;
            }

            auto data = file::readBinary(path);
            if (!data) {
                log::warn("Skipping unreadable replay {}: {}", fileName, data.unwrapErr());
                continue;
            }

            zReplay replay;
            try {
                replay = zReplay::importData(data.unwrap());
            } catch (std::exception const& error) {
                log::warn("Skipping invalid replay {}: {}", fileName, error.what());
                continue;
            }

            auto replayName = fileName.substr(0, fileName.size() - 4);
            if (fileName == expectedFileName) {
                if (metadataMatch) {
                    delete metadataMatch;
                }
                auto result = new zReplay();
                *result = std::move(replay);
                result->name = std::move(replayName);
                return result;
            }

            if (!metadataMatch && replay.levelInfo.id == levelID) {
                metadataMatch = new zReplay();
                *metadataMatch = std::move(replay);
                metadataMatch->name = std::move(replayName);
            }
        }

        return metadataMatch;
    }

    void purgeAfter(int frame) {
        inputs.erase(std::remove_if(inputs.begin(), inputs.end(), [frame](zInput& input) {
            return input.frame >= frame;
        }), inputs.end());
    }

    void addInput(int frame, int button, bool player2, bool down) {
        log::info("Adding input: frame: {}, button: {}, player2: {}, down: {}", frame, button, player2, down);
        inputs.emplace_back(frame, button, player2, down);
    }
};

#endif