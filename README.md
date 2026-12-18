# SWML mod template

A starting point for a native [SWML](https://github.com/kiVts/swml) mod for Stormworks: a small working mod, and a
build that uses the same compiler settings as SWML's community build. The example counts game ticks and shows the
count on the mod's line in the SWML window.

Replace this README with your mod's own: the launcher and the website show it to players.

## What you need

- Windows with [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) (the free Build Tools are enough)
  and its **Desktop development with C++** workload
- [CMake](https://cmake.org/download/) 3.24 or newer, and [git](https://git-scm.com/)
- Stormworks with SWML installed, to test the mod

## Start your mod

1. Click **Use this template** on GitHub (or download this repository).
2. In `mod.ini`, set `id` (lowercase letters, digits and underscores), `name`, `summary` and `dll = <id>.dll`.
3. Write your code in `src/`. Every `.cpp` and `.c` file there is compiled; nothing else is.

## Build

```powershell
cmake -B build -A x64
cmake --build build --config Release
```

The first configure downloads the SWML SDK (the `sdk` folder of [kiVts/swml](https://github.com/kiVts/swml/tree/main/sdk))
at the release in `SWML_SDK_TAG` in `CMakeLists.txt`. To move to a newer SDK, change that tag and configure again. To
build against a local copy of the SDK, add `-DSWML_SDK_DIR=path/to/swml/sdk` to the first command.

The finished mod is in `build/mod/<id>/`, and the same folder zipped as `build/mod/<id>.zip`.

## Test it in the game

1. In the SWML window, click **Add mod...** and pick `build/mod/<id>.zip` (or the `mod.ini` in `build/mod/<id>/`).
2. Start the game from SWML.
3. After rebuilding, add the mod again and restart the game: a running game doesn't reload a mod's DLL.

The mod's log is `logs/mods/<id>.log` in the SWML folder (`%LOCALAPPDATA%\swml`); the loader's own log is
`logs/swml.log`.

## mod.ini

| Key | |
|---|---|
| `id` | The mod's id: its folder name, log name and the prefix of its events. |
| `name`, `summary` | What players see in the SWML window. |
| `version` | `major.minor.patch`. Raise it for every release. |
| `api` | The SWML core API the mod needs at least: 1 for the basic API, 2 for the helpers this template uses, up to 4. |
| `dll` | `<id>.dll`. |
| `multiplayer` | Who needs the mod in a multiplayer game: `local` (changes only your own game), `host` (only the host needs it), `both_or_host` (works on the host alone or on both), `everyone` (every player must have it). |
| `server` | On a dedicated server: `off` (not loaded), `data` (only its game data), `on` (the DLL loads too). |
| `depends`, `optional_depends`, `conflicts`, `load_before`, `load_after` | Other mods' ids, comma-separated. |
| `game_data` | Optional: a folder with a Stormworks data mod (new blocks, meshes) that SWML copies into the game while the mod is on. |
| `assets` | Optional: a folder of files the DLL reads while it runs. |

`settings.default.ini` holds the mod's settings and their defaults; players change them in the SWML window.

## Writing the mod

The SDK's guide is [sdk/README.md](https://github.com/kiVts/swml/blob/main/sdk/README.md): events, tasks and timers,
settings, storage, multiplayer messages and finding game code. Native game UI is in
[V3.md](https://github.com/kiVts/swml/blob/main/sdk/V3.md); settings schemas, keybinds and native controls in
[V4.md](https://github.com/kiVts/swml/blob/main/sdk/V4.md).

## Publishing it

Mods in the launcher's Community tab are built by SWML from their public source with this template's compiler
settings; your own `CMakeLists.txt` and anything outside `src/`, `mod.ini`, the README, CHANGELOG, LICENSE and the
settings files isn't used. A third-party library goes in `src/third_party/<name>/` with its license. What a
submission needs and what fails one: [Publishing a mod on SWML](https://github.com/kiVts/swml-mod-submissions/blob/main/MOD_PUBLISHING_REQUIREMENTS.md).

## License

This template is under the MIT No Attribution license (`LICENSE`): use it however you like, no credit needed. Replace
`LICENSE` with your mod's own license.
