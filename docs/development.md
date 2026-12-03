# Development guide

The [main README](../README.md) covers opening the project in 3dmppc
Editor and building with the 3dmppc v2.6 development tools.

## Web build

From the extracted `pconsole-dev.zip` folder, run the launcher against the
checkout containing `disc.toml`. Run the setup command once per user to
install the pinned Emscripten SDK before the first web build.

```sh
./mppcburner setup web
./mppcburner build /path/to/squid-maid -t web -o web
```

Open `web/index.html` in a browser. The output contains the console and
the bundled disc. The `[touch_pad]` section of [disc.toml](../disc.toml)
enables the D-pad, face buttons, and motion input from the phone.
The stick, triggers, bumpers, trackpads, rear buttons, and View/Menu
are hidden in the touch layout. See the [player guide](game/README.md)
for calibration and fallback controls.

## Tests

Run these commands from the squid-maid checkout. For the host unit tests,
set `PDK` to a 3dmppc v2.6 source checkout with PDK headers. The tests
compile against those headers and `src/` with a C++23 compiler. They run
on the host and stay out of the disc.

```sh
PDK=/path/to/3dmppc-polymer bash tests/run.sh
MPPCBURNER=/path/to/extracted/pconsole/mppcburner bash tests/check-touch-pad.sh
python3 tests/check-budgets.py
```

- [run.sh](../tests/run.sh) builds and runs every `tests/test-*.cpp`.
- [check-touch-pad.sh](../tests/check-touch-pad.sh) builds a copy of the
  disc and checks the manifest for the D-pad, face buttons, and gyroscope.
  Use the launcher from the extracted development tools for this check.
- [check-budgets.py](../tests/check-budgets.py) derives worst-case triangle
  usage and sound memory use from the assets and source constants, then
  checks the capacities in `disc.toml`. Those capacities are 3,072
  triangles, 6,144 frame primitives, and 512 KiB of sound memory.

## Audio

The burner bakes `assets/snd/sfx_*.wav` to PCM. The effects reside in
sound memory, and the disc drive plays them by name. The burner also
converts the 24-bit `assets/snd/mus_*.wav` files declared under
`[assets.stream]` in `disc.toml` to PCM. The drive streams these music
sections directly from the disc.

[Music logic](../src/squid-music.hpp) selects sections by phase and score.

| When | Music |
| --- | --- |
| Language selection, opening, and calibration | Loop `mus_intro` |
| Camera flight into the round, play, and pause | Shuffle `mus_intro_harmonic`, `mus_intro_nasral`, and `mus_intro`, each once per cycle |
| Three or more points, when a single bottle can win | Shuffle `mus_riff_full` and `mus_riff_sparce`, each once per cycle |
| Descent and landing | Loop `mus_interlude` |

A mood change waits until the current 9.6-second section ends. If the
drive has already taken the next section from the queue, the change
waits one more section. Restart switches to `mus_intro` immediately at
the same position, or at the beginning if the position is past its end.
Pausing keeps the current music playing.

## Scene and game code

The game uses an entity-component-system (ECS). The scene file
[main.scene.toml](../scenes/main.scene.toml) defines the objects and their
components in scene format 2.0. The `camera` object has a `lens`. The
`round` object carries the `squid_round`, `squid_view`, `squid_effects`,
and `squid_music` components.

Input, round state, tilt, and body updates run in
[squid-systems-play.hpp](../src/squid-systems-play.hpp). Effects and
logging run in [squid-systems-report.hpp](../src/squid-systems-report.hpp).
The disc's 2D layer draws the HUD and star field.
[squid-texts.hpp](../src/squid-texts.hpp) holds the Russian and English
on-screen text.

## Repository layout

| Path | Contents |
| --- | --- |
| [disc.toml](../disc.toml) | Disc manifest with sources, assets, streamed music, touch layout, and budgets |
| [src/](../src/) | C++ game code |
| [scenes/](../scenes/) | Scene objects, camera, and round components |
| [assets/](../assets/) | Sound effects and music in `snd/`, models in `models/`, and the Earth texture in `tex/` |
| [tests/](../tests/) | Host unit tests, touch-pad manifest check, and budget check |
| [docs/](./) | Player guide, development guide, and original prototype design document |
| [docs/media/](media/) | Directory reserved for screenshots |
