# Doubutsu no Mori e+ — native PS Vita port

[![Discord](https://img.shields.io/discord/754001738184392704?logo=discord&label=Discord)](https://characterdictionary.tokyo/discord)

A native PS Vita port of **どうぶつの森e＋ (Doubutsu no Mori e+, GameCube, Japan)**. It is built on the Japanese e+
decompilation and the Vita platform layer of the Animal Crossing Vita port ([ACGC-Vita-Port](https://github.com/Brendonm17/ACGC-Vita-Port),
itself a port of [ACGC-PC-Port](https://github.com/flyngmt/ACGC-PC-Port) on [ac-decomp](https://github.com/ACreTeam/ac-decomp)).

The game's original C code runs natively on the Vita's ARM CPU; GameCube GX graphics go through VitaGL.

**This repository contains no game assets or assembly.** Every game byte (models, textures, messages, fonts, audio)
is read at runtime from your own disc image.

Supported disc: **GAEJ01, disc 0, revision 1** (どうぶつの森e＋, Japan). The USA Animal Crossing, Doubutsu no Mori +
and other e+ revisions are rejected.

## Quick start (pre-built release)

1. A PS Vita on HENkaku/Ensō (or h-encore) with `ur0:data/libshacccg.suprx` installed
   ([shader compiler guide](https://samilops2.gitbook.io/vita-troubleshooting-guide/shader-compiler/extract-libshacccg.suprx)).
2. Download `Doubutsu-no-Mori-eplus-r6.vpk` from [Releases](https://github.com/bee-san/acgc-vita-eplus/releases) and
   install it with VitaShell (title ID `AFEJ00001`).
3. Put your disc image (`.iso`, `.gcm` or `.ciso`) in `ux0:data/AnimalForestEplus/rom/`.
4. Start the game. Settings are in `ux0:data/AnimalForestEplus/settings.ini` (render scale, MSAA, text speed, the
   Nintendo logo); controls in `controls.ini` (Cross = A, Circle = B by default). Saves go to
   `ux0:data/AnimalForestEplus/saves/card_a/`.

The USA port (`ACGC00001`, `ux0:data/AnimalCrossing`) is a separate app; do not copy its saves here (e+ has another
save layout).

## Text hook (Rubi / LunaTranslator)

`pc/src/pc_ac_dialogue.c` publishes the message window's visible page as UTF-8 through a purpose-built observer,
`pc_ac_dialogue_observe` at segment 0 + `0x20F0` (Thumb, r0 = page, r1 = bytes incl. NUL; 16 relocation-free bytes
`10 b5 04 46 24 46 …`). Since r6 it runs **once per typed-out page** (not per typewriter step), republishes a
repeated line, and maps the drawn pictograms to Unicode look-alikes. The speaker nameplate, choices and menus are not
part of the page. [Rubi](https://github.com/bee-san/Rubi_for_vita) 0.10.3+ has verified entries for r4, r5 and r6
(module NIDs `7FEE3308`, `C7116601`, `04B3ED1C`). The hook was verified in an emulator farm (Vita3K, 19 + 18 pages
checked against the screen), not yet on a console.

## Building from source

Requirements: [VitaSDK](https://vitasdk.org/) (the `vitasdk/vitasdk` container works), Python 3, and this port's
vitaGL fork:

```sh
bash vita/rebuild_vitagl.sh        # installs libvitaGL.a into $VITASDK/arm-vita-eabi/acgc
cmake -S vita -B build/vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake
ninja -C build/vita                # build/vita/ac_vita.vpk
```

With podman and a prebuilt vitaGL in `sdk-acgc/` (how the r6 release was built):

```sh
podman run --rm -v "$PWD":/work -v "$PWD/sdk-acgc":/usr/local/vitasdk/arm-vita-eabi/acgc \
  -w /work docker.io/vitasdk/vitasdk bash -c \
  'cmake -S vita -B build/vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake && ninja -C build/vita'
```

Host checks (no Vita needed; the disc-backed ones take the extracted `forest_msg.arc` directory):

```sh
python3 tools/tests/eplus_dialogue_hook_test.py DATA_DIR --rubi-source ../Rubi_for_vita   # all 22,328 messages
```

More detail: [vita/README.eplus.md](vita/README.eplus.md) (e+ specifics), [vita/README.md](vita/README.md) (the Vita
port), [docs/ac-decomp-README.md](docs/ac-decomp-README.md) (the decompilation).

## Revisions

| | changes |
|---|---|
| r1 | first boot to the title |
| r2 | NPC animation work arrays (startup crash) |
| r3 | byte-backed palette tables (tree colours) |
| r4 | stable Rubi observer at `+0x20F0` |
| r5 | town-combination table byte order (town-creation crash) |
| r6 | `string.bin`/`mail.bin` BMG loader (corrupt names and dates); dialogue published once per page, repeated lines, pictograms; emu64 guard for a NULL display list |

## Licences and credits

The decompilation code is CC0 1.0 ([ACreTeam/ac-decomp](https://github.com/ACreTeam/ac-decomp) and the e+ decomp
contributors); the port layers follow [vita/LICENSE.port](vita/LICENSE.port) (ACGC-PC-Port by flyngmt, ACGC-Vita-Port
by Brendonm17). vitaGL by Rinnegatamante. どうぶつの森e＋ © Nintendo; no Nintendo assets are distributed here.
