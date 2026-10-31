The e+ save tests use the actual Japanese game structures. Linux x86 tests
must use `-m32 -malign-double` so `u64` alignment matches GameCube and Vita.

From the repository root:

```sh
gcc -m32 -malign-double -std=gnu11 -DTARGET_PC -DVERSION=1 \
  -D_LANGUAGE_C -DF3DEX_GBI_2 -Iinclude -Ipc/include -Ivita/include -Isrc -I. \
  pc/tests/test_eplus_save_bswap.c pc/src/pc_save_bswap.c pc/src/pc_eplus_gci.c \
  -o .runtime/test-eplus-save-bswap
.runtime/test-eplus-save-bswap

gcc -m32 -malign-double -std=gnu11 -DTARGET_PC -D_GNU_SOURCE \
  -Ipc/include -Ipc/lib/glad/include -I/usr/include/SDL2 \
  pc/tests/test_eplus_card_scan.c pc/src/pc_card.c \
  -o .runtime/test-eplus-card-scan
.runtime/test-eplus-card-scan

g++ -m32 -malign-double -std=gnu++17 -DTARGET_PC -DVERSION=1 \
  -D_LANGUAGE_C -DF3DEX_GBI_2 -Iinclude -Ipc/include -Ivita/include -Isrc -I. \
  pc/tests/test_eplus_sd_adapter.cpp src/static/m_sdcard.cpp \
  -o .runtime/test-eplus-sd-adapter
.runtime/test-eplus-sd-adapter

gcc -m32 -malign-double -std=gnu11 -DTARGET_PC -DVERSION=1 \
  -D_LANGUAGE_C -DF3DEX_GBI_2 -Iinclude -Ipc/include -Ivita/include -Isrc -I. \
  pc/tests/test_eplus_gcgba.c pc/src/pc_gcgba.c \
  -o .runtime/test-eplus-gcgba
.runtime/test-eplus-gcgba

python pc/tests/test_eplus_room_snapshot.py
```

These checks cover the e+ structure sizes and offsets, known big-endian
values in Japanese-only fields, exact randomized byte roundtrips, GCI header
identity, main/backup checksums, corrupted-main recovery, separate mail and
design files (all five native file identities), and rejection of other regions
or truncated files by the scanner. Town validation checks native `GAEJ` save
identity, version 5/6, matching native land IDs and the complete padded Save
checksum; version 5 auto-write time is migrated as in the original e+ loader.

They use synthetic data. They do not establish compatibility with an existing
GameCube save fixture or successful saving/loading in a running Vita game.

Native save storage uses `GAEJ01`, `DobutsunomoriE_MURA`,
`DobutsunomoriE_LT0`–`LT4` and `DobutsunomoriE_MD0`–`MD4`. On Vita it lives
under `ux0:data/AnimalForestEplus`, separate from the USA port. NPC mail and
design APIs read/write their own files and perform the town save; ordinary
town saves persist the diary but do not overwrite mail/design storage. Each
storage write regenerates the original `landid` file-change token. It is not
an actual town ID. Disk failures propagate to the original game error UI.
The experimental native build fixes the home town to virtual slot A and
the guest town to slot B; parsed `save_slot` settings are clamped to zero.

Mid-scene room saving exports live furniture contents and switch states into
the snapshot without clearing furniture or changing the live save. The room
test compares those exporters against the original e+ room-exit helpers for
house floors and each home's island cottage under ASan/UBSan. Its fixtures
exercise only the relevant fields, not the complete actor/save ABI.

The native `src/static/m_sdcard.cpp` adapter deliberately represents an
unplugged physical GameCube SD/EXI accessory. `mCsd_*slot*` returns no slot,
availability checks return false, probes and SD I/O return `0x22` (no SD), and
the worker completion check only reports completion, never I/O success.
The preserved GameCube implementation remains below `#else`.

The disconnected operations are SD town read/write, rented-town return,
repayment/abandonment, SD train travel, SD town enumeration/removal/directory
creation, SD formatting and write-protect tests, screenshot TIFF read/write,
photo enumeration/removal and TIFF import/export. SD station APIs report
`mCD_TRANS_ERR_NOCARD` with `exist = false` and `chan = -1`; other SD town
operations report `mCD_TRANS_ERR_SD_NO_CARD` without changing gameplay data.
The test verifies terminal error codes and unchanged import/output buffers.
Normal e+ town storage and travel through the local virtual cards remain
separate from those optional physical accessory APIs.

`mCD_CheckLoadOldData` originally imports Japanese **Animal Forest +**
`GAFJ01` saves, not USA or older e+ saves. The current virtual-card adapter
exposes only e+ files, so it reports that optional + import as absent and
does not modify the conversion buffer. Japanese + conversion is unsupported.
The virtual host filesystem has no GameCube card filesystem to format;
format requests return `mCD_TRANS_ERR_WRONGDEVICE`.

Japanese Rev1 resource reconstruction checks use only the user's private disc
and exact symbol/REL metadata. From the repository root:

```sh
python pc/tools/gen_runtime_assets.py --originals /path/to/extracted/eplus --apply
python pc/tools/gen_eplus_resources.py --data-dir /path/to/extracted/eplus
python pc/tools/eplus_source_inventory.py --write-cmake pc/eplus_data_sources.cmake
python pc/tests/test_runtime_assets.py
python pc/tests/test_eplus_bootstrap.py --data-dir /path/to/extracted/eplus
python pc/tests/test_optional_archives.py --data-dir /path/to/extracted/eplus \
  --japanese-iso '/path/to/Doubutsu no Mori e+ (Japan).iso'
python pc/tests/test_scene_data.py \
  --japanese-iso '/path/to/Doubutsu no Mori e+ (Japan).iso'
```

The scene check compiles the production loader and disc reader as 32-bit C
with address/undefined-behavior sanitizers, verifies every public alias and
pointer binding, checks numeric field byte order, and confirms that native
mutable BSS texture buffers are untouched. It also checks original record
sizes, rejects conflicting field schemas, and preserves the chest model's
adjacent image despite its original oversized TLUT count. Active typed C
initializers take precedence over obsolete raw pointer-table copies.

The bootstrap check compares seven compiled matrices/display lists with the
original Japanese DOL and tests all 80 archive routes, including failure paths.
The optional-archive check verifies all 15 original GBA/editor/photo payloads
byte-for-byte through production disc extraction. These are resource and ABI
checks; they do not establish gameplay, physical GBA/SD connectivity, audio,
graphics, or saving in a running Vita game. Native startup bypasses the
GameCube progressive-scan selection screen while preserving the genuine
Japanese trademark artwork.

The separate `pc_gcgba.c` adapter represents an unplugged physical controller-
port GBA link. Connection polling follows `GBA2_CONNECTED_TRIES` before
returning `GBA2_GBA_STATE_ERROR`; boot, editor/game checks and data transfers
return that terminal error without changing caller buffers. The eAppli send
API uses its separate `GBA2_EAPPLI_FAILURE_NO_GBA` status. No native GBA game,
e-Reader card or design/tune transfer is claimed by these disconnected APIs.
