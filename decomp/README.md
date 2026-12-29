# Super Mario 3D Land decompilation

C++ that does what the code of *Super Mario 3D Land* (Nintendo 3DS, USA, revision 1, `CTR-P-AREE`) does, for
[3DNewLand](../README.md), the PC port. Every function of the game is written, with classes, names and comments, and checked
against the game's own code. The port runs 16,777 of the 17,670 functions from here (`../tools/nl/decomp.py`); the rest is
recompiled from the player's copy.

It includes no assets from the game: working on it takes your own copy, which building the port doesn't. The port's license
covers the port, not this folder: the game is Nintendo's.

Its real names of functions and classes come from **[RedPepper](https://github.com/3dsdecomp/redpepper)**, a matching
decompilation of the same game by 3dsdecomp and contributors under the GPL-3.0: `config/names/redpepper_functions.txt`,
`config/names/redpepper_data.txt` and `config/types/redpepper.txt` are made from its symbols and stay under that license.
All other names are ours, by what the code does. The tools were written for the decompilation behind
[A Link Between Screens](https://github.com/gminustwo/albs), the PC port of *A Link Between Worlds*, which shares parts of
Nintendo's libraries with this game.

## What is here

| | |
|---|---|
| `include/`, `src/` | The game's source: a header and a `.cpp` file for each class or group of functions, by area (`Player`, `Enemy`, `Library`, ...) |
| `config/types/` | What everything is called and what type it has: classes, fields, functions, variables, locals, comments |
| `config/bodies/` | The functions that were written by hand |
| `tools/` | What writes the sources and checks them |

The files under `include/` and `src/` were written by `tools/sources.py` out of `config/`, until every function was in (the
headers in `config/headers.txt` by hand). Since then they are the source: change them directly. Some fixes are only there, so a new
draft from `config/` (it goes into `build/tree/`) is behind them. [GUIDE.md](GUIDE.md) says what to look out for.

## How it is checked

The sources aren't a *matching* decompilation: they don't compile to the game's exact bytes, which would take the game's own
compiler (ARM Compiler, not included). Instead `tools/check.py` compiles them with clang for the 3DS's processor and runs
each function and the game's own side by side on the same made-up memory, about fifty times, and compares everything they do:
what they write, what they return, which functions they call, in which order and with what.

| | Functions | Bytes of code |
|---|---:|---:|
| The same in all runs | 15,478 | 2,046,804 (74.5%) |
| The same, with made-up answers from the functions they call | 1,832 | 502,356 (18.3%) |
| The same up to rounding | 19 | 11,380 (0.4%) |
| Made by a macro, a template or the compiler | 141 | 11,412 (0.4%) |
| Not fully reached | 165 | 156,292 (5.7%) |
| No clear result | 31 | 16,180 (0.6%) |
| Pieces of the compiler's library, in assembly | 4 | 1,916 (0.1%) |
| All | 17,670 | 2,746,340 |

- **The same in all runs** means that no run showed a difference and that the runs reached the function's code.
- **Rounding** differs in a float's last digits, because clang does the same arithmetic in another order.
- **Not fully reached** had no difference either, but the made-up memory didn't lead into every part of the function.
- **Made by a macro, a template or the compiler** have no text of their own and no result: mostly the type checks of the classes,
  copies of a template's functions, and what the compiler puts into the callers here.
- **No clear result** are 31 functions that keep a difference, or that never come to an end in the made-up memory: the program's
  start and end (`start`, `nninitSetupDaemons`, `abortWithi`, `abortProgrami`, `callTerminateHandler`, `nn::os::freeAutoStack`,
  `nn::dbg::callResultPanicHandler`), constructors that take a finished world for granted (`BunbunStateBattle`, `BunbunStateBattleVs2`,
  `al::AnimPlayerSkl`, `SeVolumeModifierHolder`, `nw::eft::Editor`, `nw::eft::Renderer`, `nw::lyt::Drawer`), three destructors of
  `nw::gfx`'s projection updaters and one of `al::SceneAudio`, `glCreateShader`, `glCreateProgram`, `glBindAttribLocation`,
  `cfl::setShader`, `nw::snd::internal::processDriverCommands`, `al::Collider::collide`, `al::ModelKeeper::getParentJointIndex`,
  `al::showPaneRecursive`, `al::hidePaneRecursive`, `al::initMapPartsActorByPlacementName`, `PlayerCollision::recordWallHit`,
  `rp::blendPlayerFrontToInput` and `Dokan::init`. The ten that keep a difference were read against the game's code
  and no mistake was found, which is less than a passed check; the others couldn't be tried.

Pieces of assembly in the compiler's library aren't functions of the source, and some functions there jump into the middle of
others (002CB5BC, 002CB61C, 002DAAFC, 002F28B8, 002C16CC).

Some of the source isn't in the game: its linker left out virtual functions that nothing calls. The headers declare them, as
they have their places in the classes' tables, and say so: `// never called: not in the game`.

`config/progress.tsv` has each function's result, and `config/explained.tsv` the differences that are none, with the reason.

The port was a second check: the first 40 seconds of all 104 courses, and moments on the maps and in the menus, ran on the
recompiled and on the decompiled code from the same moment with the same input, and their memory was compared. What still
differs was looked at and means nothing (leftovers on the stack, bytes that nothing has set).

The port takes the functions that passed. It leaves out the ones not fully reached or without a clear result, those that need
something without an address in the game, and those whose callers go on using a register in a way that C++ can't say
(`config/callers.tsv`). `config/symbols.tsv` has the addresses of all names, for its linker, and `config/texts.tsv` the
functions that have to share one copy of a text.

## Setup

- `orig/code.bin`: the decompressed `.code` of your own dump (`../tools/nl/recomp/ctr.py` writes it), 3,096,576 bytes, SHA-1
  `f2ca8e20bdd0fca4e18bf0c96f7fd05758cedbfe`. Git-ignored.
- Python 3 and MSYS2's clang (`CLANG` to choose another).
- `sh tools/engine/build.sh` once: it builds the engine that runs the functions (`build/engine.dll`).

## Tools

- `tools/check.py`: checks the sources: `tools/check.py Player/PlayerActor` one unit, without a name all of them.
  `tools/selftest.py` plants mistakes to see whether it notices.
- `tools/sources.py`: writes headers and sources out of `config/`, into `build/tree/`.
- `tools/draft.py`: one function as it comes out of the machine code with the names and types known so far. `--check ADDRESS...`
  checks it.
- `tools/unit.py`: for working on names: shows a unit, finds functions, takes lines in.
- `tools/arm.py`, `flow.py`, `translate.py`: machine code to C++. `classes.py`, `rtti.py`, `nerves.py`, `infer.py`, `structs.py`:
  classes, parents, sizes and types out of the whole program, and the nerves (what an actor can be doing) with the actor they
  belong to. `idioms.py`, `machines.py`, `texts.py`: the library's inlined functions as calls again.
- `tools/symbols.py`, `redpepper.py`: RedPepper's names, and what types follow from them. `tools/kin.py`: functions that another
  game decompiled the same way has, too, and their names.
