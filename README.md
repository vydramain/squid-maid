# Alkoldun in Space

## Introduction

Alkoldun in Space is a single-player tilt game about getting Alkoldun home
from orbit. This repository contains the source project for its
`.mppcdisc` disc for the [3dmppc fantasy console](https://github.com/vydramain/3dmppc-polymer).

![Alkoldun in Space!](docs/media/alkoldun-space-action.png)

See the [player guide](docs/game/README.md) for the story, rules, and
physical and on-screen controls.

## Running a finished disc

Get the `pconsole.zip` or `pconsole-dev.zip` archive for 3dmppc v2.6
from the [3dmppc releases](https://github.com/vydramain/3dmppc-polymer/releases).
Extract the archive and run this command from the extracted folder.

```sh
./3dmppc /path/to/alkoldun-in-space.mppcdisc
```

## Obtaining the sources

```sh
git clone https://github.com/vydramain/squid-maid.git
```

## Building the disc

### Preparing the development tools

Use `pconsole-dev.zip` from the 3dmppc v2.6 release. The archive includes
the editor, console launcher, and burner.

### Building in 3dmppc Editor

Launch `./3dmppc-editor` from the extracted development tools folder.
Choose **Project → Open Project…** and select the cloned `squid-maid`
folder containing `disc.toml`.

Click **Build** in **Runtime Controls** or press **Ctrl+B**. Click **Run**
or press **F5** to playtest. To export a standalone disc, switch to the
**Burn** layout, open the **Export** tab, choose **Disc**, select an
output folder, and click **Export**.

### Building from the command line

Run these commands from the extracted development tools folder. Replace
`/path/to/squid-maid` with the path to the checkout containing `disc.toml`.

```sh
./mppcburner build /path/to/squid-maid -o alkoldun-in-space.mppcdisc
./3dmppc alkoldun-in-space.mppcdisc
```

To build the [browser version](docs/development.md#web-build), run the
setup command once per user to install the pinned Emscripten SDK, then
build the web output.

```sh
./mppcburner setup web
./mppcburner build /path/to/squid-maid -t web -o web
```

## Repository layout

| Path | Contents |
| --- | --- |
| [disc.toml](disc.toml) | Disc manifest, touch layout, and hardware budgets |
| [src/](src/) | C++ game code |
| [scenes/](scenes/) | Scene objects, camera, and round components |
| [assets/](assets/) | Models, textures, sound effects, and music |
| [tests/](tests/) | Host tests and disc checks |
| [docs/](docs/README.md) | Player guide, development notes, prototype design, and media |

## Development history

**October 2026 · Ludum Dare 60.** The game was made for the theme
**Old Tech**. Discarded electronics and appliances become the debris
that Alkoldun searches for a way home.
[Ludum Dare 60](https://ludumdare.io/event/ld60)

The original [prototype design](docs/disdoc.md) records the gameplay and
scope proposed for the jam build.
