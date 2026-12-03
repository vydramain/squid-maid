# squid-maid

squid-maid is a single-player tilt game for the
[3dmppc fantasy console](https://github.com/vydramain/3dmppc-polymer).
Roll balls across a dome over a flat Earth balanced on three elephants
and a turtle. Smash fridges with Alkoldun and drink enough beer to win.

The [player guide](docs/game/README.md) explains how to start a round,
calibrate tilt, and play with a gamepad or the mobile touch controls.

## Running a finished disc

Get the `pconsole.zip` or `pconsole-dev.zip` archive for 3dmppc v2.6
from the [3dmppc releases](https://github.com/vydramain/3dmppc-polymer/releases).
Extract the archive and run this command from the extracted folder.

```sh
./3dmppc /path/to/squid-maid.mppcdisc
```

## Getting the source

```sh
git clone https://github.com/vydramain/squid-maid.git
```

## Building the game

Use `pconsole-dev.zip` from the 3dmppc v2.6 release. The archive includes
the editor, console launcher, and burner.

### In 3dmppc Editor

Launch `./3dmppc-editor` from the extracted development tools folder.
Choose **Project → Open Project…** and select the cloned `squid-maid`
folder containing `disc.toml`.

Click **Build** in **Runtime Controls** or press **Ctrl+B**. Click **Run**
or press **F5** to playtest. To export a standalone disc, switch to the
**Burn** layout, open the **Export** tab, choose **Disc**, select an
output folder, and click **Export**.

### From the command line

Run these commands from the extracted development tools folder. Replace
`/path/to/squid-maid` with the path to the checkout containing `disc.toml`.

```sh
./mppcburner build /path/to/squid-maid -o squid-maid.mppcdisc
./3dmppc squid-maid.mppcdisc
```

To build the [browser version](docs/development.md#web-build), run the
setup command once per user to install the pinned Emscripten SDK, then
build the web output.

```sh
./mppcburner setup web
./mppcburner build /path/to/squid-maid -t web -o web
```

## Documentation

- [Player guide and controls](docs/game/README.md)
- [Development guide](docs/development.md) covering the web build, tests,
  audio, and repository layout
- [Original prototype design document](docs/disdoc.md) in Russian
