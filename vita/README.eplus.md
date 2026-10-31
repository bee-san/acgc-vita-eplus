# Experimental Doubutsu no Mori e+ native port

This target uses the Japanese e+ decompilation and the Vita platform adapters
from the Animal Crossing Vita port. It requires the owner's **GAEJ01 disc 0,
revision 1** image. A USA image, Doubutsu no Mori +, and other e+ revisions are
rejected. Original game bytes are loaded from that image at runtime.

The independent title ID is `AFEJ00001`; its data root is
`ux0:data/AnimalForestEplus`. Place the image in that root's `rom/` directory.
The USA app `ACGC00001` and its `AnimalCrossing` data directory are separate.
Do not import USA saves: e+ uses a different native save layout and identity.

## Dialogue hook

`pc/src/pc_ac_dialogue.c` observes glyphs drawn inside the actual message-window
renderer and publishes the visible page's UTF-8 text through the Thumb observer
`pc_ac_dialogue_observe` (segment 0 + `0x20F0`, UTF-8 pointer in r0, bytes in r1;
its first 16 bytes are relocation-free PUSH/MOV instructions). Ruby resolves to the
rendered form; menus, choices and speaker-name draws are excluded. Storage is static
and bounded to 512 bytes.

Since r6 the page is published once, when the message window reaches its NORMAL
state (typed out), instead of at every typewriter step; a page repeating the
previous page's text is published again; the window closing clears the buffer.
Drawn pictograms map to Unicode look-alikes (`tools/eplus_text_probe.py`
PICTOGRAMS; the Gyroid icon has none). Rubi 0.10.3 has verified entries for r4, r5
and r6 by module NID. The generic `sceClibStrncpy` CALL import is still present.

## Native adaptations

The original e+ message/font banks, resource archive routes, Nintendo boot
resources and e+ save schema are retained. Native saves use virtual card A as
home. Optional GameCube GBA/SD peripherals report their real disconnected
results; no successful exchange is synthesized. Multiplayer, the USA port's
free-camera spawning, title options and trophies are disabled in this target.

## Build and validation status

The full Vita link and VPK build pass. The final ELF retains the dialogue
publisher's real Rubi-compatible import. Package metadata and CRC/readback
checks pass. Host32 ASan/UBSan checks cover the original disc resources,
2,876 native model aliases, 21,912 pointers and 989,438 numeric fields. These
are development checks. On a physical Vita, revision 2 reaches the Japanese
title and the first Japanese conversation; the owner confirmed physical START
works and the app no longer crashes. A full save/load test is still pending.

Revision 1's startup crash was a four-layer NPC animation overflowing two
three-element work arrays. Revision 2 fixes both arrays, with a host sanitizer
regression that reproduces the original overflow. Its exact tested executable
and matching ELF are preserved separately from later builds.

Revision 3 corrects three byte-backed 16-bit palette tables whose actual game
consumers expect native numeric colours. The palette and loader checks pass
(12 tests); the owner confirmed that the trees now look correct on hardware.
Rubi attaches its string-copy hooks on the console, but the capture stays on
the Nintendo logo and cannot validate the generic CALL stream. Revision 4's
verified profile and direct text selection are being checked. Remote
screenshots retain a large Shell JPEG buffer, which can prevent Rubi's UI from
opening. After a restart without remote captures, the owner confirmed it opens.
Subsequent UI tests use physical observation without remote captures.

An isolated Vita3K boot check exposed a GameCube-only allocator address check,
which was corrected and tested with an arena at the native address 0x875F0000.
The emulator later hit a host crash; no gameplay or visual boot success is
claimed from it. The emulator profile was isolated from existing user profiles.

The text probe covers all 22,328 real messages. The hook tests cover rendered
Unicode, typewriter/page boundaries, ruby, bounded UTF-8 and Rubi's real decoder.
The save probes cover the e+ native layout, round trips and card identity.
Structured model reconstruction must use original Japanese bytes with checked
field conversion and native relocation, rather than missing-data placeholders.
