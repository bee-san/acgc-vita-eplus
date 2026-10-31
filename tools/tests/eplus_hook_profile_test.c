/* Links the exact installed Rubi release sources; no replacement parser/selector. */
#include "hook_profile.h"
#include "hook_select.h"
#include "vjo_game_ocr.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { unsigned char* data; unsigned size; } Input;
static Input input(const char* path) {
    Input result;
    FILE* stream = fopen(path, "rb"); assert(stream);
    assert(!fseek(stream, 0, SEEK_END)); long size = ftell(stream);
    assert(size > 0 && size <= 64 * 1024 * 1024);
    result.size = (unsigned)size; result.data = malloc(result.size); assert(result.data);
    rewind(stream); assert(fread(result.data, 1, result.size, stream) == result.size);
    assert(!fclose(stream)); return result;
}
static int read_at(void* opaque, void* destination, unsigned bytes, uint32_t offset) {
    const Input* file = opaque;
    if (offset > file->size || bytes > file->size - offset) return 0;
    memcpy(destination, file->data + offset, bytes); return (int)bytes;
}

int main(int argc, char** argv) {
    assert(argc == 4);
    Input archive = input(argv[1]), code = input(argv[2]);
    const uint32_t nid = (uint32_t)strtoul(argv[3], NULL, 16);
    VjoHookProfile profile;
    int n = vjo_hook_profile_read(read_at, &archive, archive.size, "AFEJ00001", profile.raw, sizeof(profile.raw));
    assert(n == 109 && vjo_hook_profile_parse(&profile, "AFEJ00001", (unsigned)n));
    assert(profile.nv == 1 && !profile.nl && !profile.nf && !profile.no);
    const VjoPlaceVerified* site;
    assert(vjo_place_verified("AFEJ00001", &site) == 1);
    assert(site->module_nid == nid && site->off == 0x20F0 && site->thumb == 1 && site->reg == 0);
    assert(site->encoding == VJO_HOOK_ENC_UTF8 && !site->padding && !site->read && !site->filter && site->app_ver == 1);
    assert(vjo_place_verified_version(site, 1) && !vjo_place_verified_version(site, 2));
    assert(vjo_place_check_verified(site, code.data, code.size, 0x81000000u, nid) == VJO_PLACE_OK);
    assert(vjo_place_check_verified(site, code.data, code.size, 0x81800000u, nid) == VJO_PLACE_OK);
    assert(vjo_place_check_verified(site, code.data, code.size, 0x81000000u, nid ^ 1u) == VJO_PLACE_SIGNATURE);
    code.data[site->off] ^= 1;
    assert(vjo_place_check_verified(site, code.data, code.size, 0x81000000u, nid) == VJO_PLACE_SIGNATURE);
    code.data[site->off] ^= 1;
    assert(vjo_place_check_verified(site, code.data, site->off + 15, 0x81000000u, nid) == VJO_PLACE_RANGE);

    VjoHookSelect state = {0}, unchanged = {0};
    const char* text = "今日はいい天気ですね。";
    VjoHookCand candidate = {1, 1, VJO_HOOK_CAND_SITE, text, strlen(text), site->off, site->encoding, 1};
    uint32_t flags = 0;
    assert(vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags) == 1);
    assert(flags == (VJO_HOOK_R_TRUSTED | VJO_HOOK_R_SITE | VJO_HOOK_R_NO_OCR) && flags == 0x118);
    assert(!memcmp(&state, &unchanged, sizeof(state)));
    candidate.text = "あ"; candidate.n = strlen(candidate.text);
    assert(vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags) == 1);
    assert(vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags) == 1); /* same/short line */
    assert(!memcmp(&state, &unchanged, sizeof(state)));
    assert(!vjo_hook_select_trusted(&state, VJO_HOOK_PICK_OCR, &candidate, 1, &flags));
    candidate.site = 0; candidate.id = 9;
    assert(!vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags)); /* CALL stays untrusted */
    candidate.site = VJO_HOOK_CAND_SITE; candidate.verified = 0;
    assert(!vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags));
    candidate.site = 0; candidate.text = text; candidate.n = strlen(text);
    assert(!vjo_hook_select_before(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags));
    unsigned score = 0;
    (void)vjo_hook_select_after(&state, VJO_HOOK_PICK_AUTO, text, strlen(text), &candidate, 1, &score, &flags, 0);
    assert(!state.interval && !vjo_hook_select_trusted(&state, VJO_HOOK_PICK_AUTO, &candidate, 1, &flags));

    unsigned char valid[VJO_PROFILE_BYTES]; memcpy(valid, profile.raw, (unsigned)n);
    profile.raw[20] ^= 1; /* a different worker definition, despite unchanged payload checksum */
    assert(!vjo_hook_profile_parse(&profile, "AFEJ00001", (unsigned)n));
    assert(!vjo_hook_profile_current());
    memcpy(profile.raw, valid, (unsigned)n);
    assert(!vjo_hook_profile_parse(&profile, "OTHER0001", (unsigned)n));
    assert(vjo_hook_profile_parse(&profile, "AFEJ00001", (unsigned)n));
    profile.raw[88] ^= 1;
    assert(!vjo_hook_profile_parse(&profile, "AFEJ00001", (unsigned)n)); /* checksum */
    memcpy(profile.raw, valid, (unsigned)n);
    for (unsigned cut = 0; cut < (unsigned)n; cut++)
        assert(!vjo_hook_profile_parse(&profile, "AFEJ00001", cut));
    free(archive.data); free(code.data);
    puts("Exact Rubi API57 parser + actual r4 placement + trusted selector: PASS flags0x118; wrong revision/NID/signature/title/checksum/truncation refused; generic CALL remains untrusted.");
    return 0;
}
