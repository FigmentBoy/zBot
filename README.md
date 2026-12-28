# zBot
zBot is a revolutionary **free cross-platform replay bot** developed by [fig](https://github.com/figmentboy)! zBot guarantees a high level of accuracy in creating and replaying macros **without** compromising Geometry Dash's vanilla playback physics.

## Capabilities
- Comprehensive macro recording utilities, including practice fixes, a built-in speedhack, and frame advance
- Real-time macro playback at any framerate
- Cross-platform macro sharing, with support for Windows, Mac, and iOS (through [camila314's iCreate](https://icreate.pro/))

## License information
The provided version of zBot fully encompasses all of zBot's recording and playback features, with the notable omission of the zKeyChecker files. While you are permitted to build and modify the source on your own device, zBot's [license](LICENSE) does not permit the distribution of such builds.

When optional source files are absent, CMake skips them. Without `zKeyChecker`, key-gated features remain unavailable. Without `zClickbot`, replay playback omits click audio. Local configuration also requires `GEODE_SDK` to point to an installed Geode SDK.

The in-game keybind settings include separate playback and recording toggles. Replays are named by level ID and a matching replay is loaded when its level opens; playback starts only when selected or toggled on. With a valid product key, use **Import Replay File...** to choose a supported replay file; zBot copies it into its replay folder and selects it for playback. While recording, use **Save & Stop Recording** to save without completing the level; a recording indicator remains visible while the GUI is closed.