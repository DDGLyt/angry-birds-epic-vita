# Angry Birds Epic for PS Vita

Unofficial fan-made port of Angry Birds Epic (All Stars 1.2.8.1, Android) to the PS Vita. The game's original C# code (`libil2cpp.so`) runs natively on the console. The Unity engine has been replaced by a custom C++ engine written for this port: scenes, animation, particles, audio, UI and GXM graphics.

**This repository does not contain the game.** You need your own APK.

## Installing

1. Install the [kubridge](https://github.com/bythos14/kubridge) 0.3.1 plugin: copy `kubridge.skprx` to `ur0:tai/` and add `ur0:tai/kubridge.skprx` under `*KERNEL` in `ur0:tai/config.txt`. Reboot the console.
2. Copy your All Stars 1.2.8.1 APK to `ux0:data/epic/base.apk`.
3. Download `epic.vpk` from the [latest release](https://github.com/DDGLyt/angry-birds-epic-vita/releases/latest) and install it with VitaShell.

The first launch prepares the game files, so it takes longer than the following ones.

Your progress is stored in `ux0:data/epic/save` and the log in `ux0:data/epic/log.txt`. If something goes wrong, please attach that log when you open an issue.

## Building (optional)

You only need this if you want to change the code or build the VPK yourself.

You need [VitaSDK](https://vitasdk.org), CMake, Ninja and Python with Pillow. `arte.py` generates the icon and the message screens, and uses the Arial font from Windows.

```
python arte.py
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To use the original game icon in your own build, run `python arte.py path/to/base.apk` instead.

## Status

Tested on real hardware: startup, world map and battles. Not tested yet: arena, events and the later areas of the map. Videos are skipped.

Identifiers and log messages in the source code are in Portuguese.

## Credits

- [kubridge](https://github.com/bythos14/kubridge), used to load the game's code
- [SDL](https://www.libsdl.org): GXM shaders in `src/sdl_gxm_shaders.h`, under the zlib license
- [VitaSDK](https://vitasdk.org) and the libraries linked into the VPK: vita2d, FreeType, libpng, libjpeg-turbo, libogg, libvorbis, bzip2 and zlib

Angry Birds and Angry Birds Epic are trademarks of Rovio Entertainment. This project is not affiliated with or endorsed by Rovio.
