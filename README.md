# nMednauto deco 2.1

A short, temporary Geometry Dash horror intro built as a Geode mod.

## What it does

- On the first main-menu load per game launch, shows a black overlay.
- Plays the MP3 supplied with the project as a one-shot sound effect.
- Flashes three original variations of the supplied horror artwork.
- Temporarily consumes touch input while the overlay is visible, so menu taps do not reach the buttons underneath.
- Removes its overlay automatically after about 8 seconds.
- Does not edit Geometry Dash files, save data, settings, permissions, or anything outside the mod.

## Compatibility/build

The GitHub Actions workflow builds Windows, macOS, iOS, Android 32-bit, and Android 64-bit variants, then combines them into one `.geode` package. Geode still compiles platform-specific binaries internally; the combined package is the single download users receive.

Push this folder to a GitHub repository, then open **Actions**. The workflow runs on every push. Download the `nMednauto-deco-2.1-universal` artifact from a successful run and extract the `.geode` file.

## Safety and limitations

This version uses a temporary full-screen overlay that swallows touch input instead of modifying the game's actual button objects. The menu remains underneath it and becomes usable again when the overlay fades out. The intro runs once per game process. Restarting Geometry Dash resets that in-memory flag. Disabling or removing the mod stops the effect on the next launch.

The project is a starter implementation and has not been compiled against your exact Geode 6.1 installation in this environment. GitHub Actions will reveal any SDK/API compatibility issues during the first build.
