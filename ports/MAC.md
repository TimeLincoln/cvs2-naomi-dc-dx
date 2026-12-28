# Capcom vs. SNK 2 on a Mac (experimental)

This is the arcade version for Macs. It's new, and it has only been played on one Apple silicon Mac so far. The
package has a program for Intel Macs too, but nobody has tried that one yet. It needs macOS 12 or later.

## Playing

1. Unzip `cvs2-mac-VERSION-experimental.zip` and keep its files together in one folder.
2. Put the Japanese arcade disc's files in a `roms/cvs2` folder in there: `gdl-0007a.chd` and `cvs2gd.zip`, from MAME's
   `cvs2mf` set. An already decrypted `SNKGD_SL.BIN` can go straight in the main folder instead.
3. Open `play.command`.

Apple hasn't checked this program, so macOS stops it the first time. Go to System Settings, Privacy & Security, scroll
down and choose Open Anyway next to `play.command`. After that, `play.command` clears the same mark from the other
files in its folder, so you're only asked once.

F1 opens the menu. On a MacBook that's usually Fn and F1. `PLAYING.md` has the rest of the keys and settings.

## What's different

- Only the Japanese arcade disc (GDL-0007A) works. The US disc and the Dreamcast version aren't in it yet.
- It can't update itself. Look for a newer one on the releases page.
- There's no OpenGL renderer and no OSC.
- Controllers and full screen should work, but they haven't been tested.

Online play works against the other versions of the same release. If something goes wrong, `cvs2.log` in the game's
folder says what happened.

## Building it

The game is 32-bit code and Macs only run 64-bit programs. So the build compiles the game to WebAssembly, turns that
back into C with wasm2c, and compiles the result for the Mac. No emulator is involved. `port/w64` has the part around
the game: files, sound, the window and the network.

It's made on Windows, after the normal PC build. You need [zig](https://ziglang.org) 0.15,
[WABT](https://github.com/WebAssembly/wabt) 1.0.42 and `SDL3.xcframework` from the `.dmg` in
[SDL](https://github.com/libsdl-org/SDL)'s releases:

    set WABT=C:\tools\wabt-1.0.42
    set SDL3_MAC=C:\tools\SDL3\SDL3.xcframework
    python tools/mac/build.py PCBUILD VERSION OUT

`PCBUILD` is the PC build's folder. The Mac version takes its game id from there, so the two can play each other.
