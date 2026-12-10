# polyomino-charter

polyomino-charter is a tool for generating pixel-perfect offset charts for rotation systems used in polyomino stacker games.
It aims to be as game-agnostic as possible, supporting any type of polyomino and any number of rotation states and offsets per rotation.

polyomino-charter is written in C and uses the json-c and SDL3 (including SDL3_image and SDL3_ttf) libraries.
I will warn you in advance though, I'm not an experienced C programmer.

The style of the charts is intended to replicate the charts I made for my guide,
[How To Rotate Your O-Piece](https://dunspixel.github.io/ospin-guide).
These charts are heavily inspired by [bocifer's SRS charts](https://imgur.com/a/srs-rotations-bGwLQsi)
and [Oshisaure's PPT chart](https://imgur.com/YUlBwTq).

Example outputs:

![SRS I-piece](./presets/output/srs-i.png)

![SRS T-piece](./presets/output/srs-t.png)

I had previously been making my charts manually in GIMP, which takes me a very long time (about 2-3 hours per chart).
Perhaps it only takes me that long because I'm not an artist, but I also just prefer writing code and numbers over drawing.
Because of this, I wrote this tool to make charts to the same "specifications" (in my mind) I had been using to draw my charts.

**No LLMs were used in the making of this software.**
Any bugs or segfaults you may encounter while using polyomino-charter are *my* fault and I'd have it no other way.
(I would like to fix them though so please raise an issue if you find one)

## Key Features

- Almost unlimited polyomino size, block positions, rotation states, and offsets per rotation
    - Subject to memory and integer size limitations, which probably don't matter here
- 90-degree and 180-degree charts
- State-dependent and state-agnostic rotations
- Support for unconditional first offsets
- "Extra" blocks for various visual cues, such as offset conditions and state indicators
- Optional rotation centre display
- Optional state labels (one alphanumeric character)
- Optional covering or hiding of specific playfields (e.g. for inaccessible offsets)
- Customisable colours, in case you don't like my colour choices

Some of these features exist for very specific use cases for certain games.
If you know of any polyomino stacker games with rotation features that polyomino-charter can't yet account for, please raise an issue.

An exception to this is customisable rotation centres combined with state-dependent rotations.
In this case it is best to make separate JSON files for each centre position instead.

## Limitations

- Currently only supports Linux (I don't even know how much of my code is actually portable)
- Not yet extensively tested
- Might segfault if you configure the rotation system in a way I haven't anticipated
- CLI only

I can't control my hyperfixations, but I'd like to solve the first three of these eventually.
I don't want to be a CLI elitist - I simply don't enjoy writing GUIs as much as program logic.
Please excuse my lack of interest in writing a GUI.

## Rotation Systems

Rotation systems are represented in JSON format, with one JSON file per polyomino.

You can find many examples in the `presets/` directory.
I haven't made a schema yet, so please refer to the comments on the structs in `include/system.h` for information on each property.
`struct rotation_system` represents the overall configuration.

Most of the properties are optional. You technically only need:

- At least one rotation state, which must include at least one block and one offset list
- `bounds_90` and/or `bounds_180`, depending on whether you have a relevant offset

The `presets/` directory currently includes the following:

- All tetrominoes for SRS, with the hilariously ironic exception of O
    - Well unless you count the Stardust chart, which is an extension of SRS used in one specific game
- All tetrominoes for Tetris 64's alternate rotation system
    - This rotation system is incredibly interesting, but was largely undocumented until a couple of years ago
- O tetrominoes for all games featuring a chart in *How To Rotate Your O-Piece*
    - I know the abundance of these probably looks weird but it's why I wanted to make this
    - Also yes they are all real rotation systems from real stacker games, you should play them
- A template containing all possible properties
- A template containing the absolute minimum required to generate a chart, albeit not a very useful one
- An `output/` subdirectory containing the generated charts for all presets (except for the templates)

## Building

To build, run `build` from the repo's root directory.
This simply calls `gcc` to build `polyomino-charter` and save the executable into the current working directory.

I'll hopefully make this compiler-agnostic at some point.

Building requires the following packages to be installed:
- gcc
- libjson-c-dev
- libsdl3-dev
- libsdl3-image-dev
- libsdl3-ttf-dev

## Usage

polyomino-charter has the following dependencies, which should be installable via your package manager:

- libjson-c
- libsdl3
- libsdl3-image
- libsdl3-ttf

Please check your distro's repository if you can't find the listed packages, as they might have slightly different names.
For example, in Debian, these packages are called `libjson-c5`, `libsdl3-0`, `libsdl3-image0`, and `libsdl-ttf0`.

I haven't tried to make this work in Windows yet. It should at least work in WSL for the time being.

Assuming the `polyomino-charter` executable is in your PATH, run the following command,
replacing `[input]` with the path to the JSON file you want to use and `[output]` with the path to write the generated chart to:

`polyomino-charter [input] [output]`

For example, if you're currently in the root of this repository, you can run `polyomino-charter presets/srs-t.json chart.png`
to generate a chart called `chart.png` for an SRS T-piece.

## Frequently Asked Questions

This is where I will put the frequently asked questions if people start frequently asking me questions. They have not done this yet
