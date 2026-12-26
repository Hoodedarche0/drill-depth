// Runs the built drill-depth.dll against a real dirttown.exe on 64-bit Linux. The game is mapped
// as data and never started. The game's own call is then made on a made-up site.
// Usage: test_against_game <dirttown.exe> <drill-depth.dll>
#include "pe_map.h"
static Image game; static PatchLedger ledger; static std::string log_text; static uint8_t* stub;
struct Str { char* p; uint64_t n; char in[16]; uint64_t guard; };
static bool W(void*, uint8_t* at, const uint8_t* b, uint32_t n) { memcpy(at, b, n); return true; }
static MS void Log(const char*, const char* t) { log_text = t; printf("  mod says: %s\n", t); }
static MS int HookCall(const char*, uint32_t call, uint32_t target, void* fn, void** original) {
    ModLoaderPatch p; uint32_t at;
    WriteStub(stub, fn); *original = game.base + target;
    return CallPatch(call, target, game.base, stub, &p) &&
           ApplyPatches(&ledger, game.base, game.code_begin, game.code_end, &p, 1, W, 0, &at) == PATCH_OK;
}
typedef MS Str* (*CaptionFn)(Str*, uint8_t*);
static std::string Ask(uint8_t* site) {
    // Follow the game's call instruction to whatever it now reaches.
    const uint8_t* c = game.base + 0x128b5e8; CHECK(c[0] == 0xe8);
    Str s; memset(&s, 0xcc, sizeof s);
    Str* r = ((CaptionFn)(c + 5 + *(int32_t*)(c + 1)))(&s, site);
    CHECK(r == &s && s.guard == 0xccccccccccccccccull && strlen(s.p) == s.n);
    return std::string(s.p, s.n);
}
int main(int c, char** v) {
    CHECK(c == 3);
    game = Map(v[1], true); Image mod = Map(v[2], false);
    stub = (uint8_t*)mmap((void*)0x13ff00000, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHECK(stub != MAP_FAILED);
    auto init = (MS int (*)(const ModLoaderApi*))Export(mod, "ModLoaderInit"); CHECK(init);
    ModLoaderApi api = {}; api.abi = 1; api.build_id = game.build; api.game = game.base;
    api.Log = (decltype(api.Log))Log; api.HookCall = (decltype(api.HookCall))HookCall;
    CHECK(!init(&api)); api.abi = 2; api.build_id = "000000000000"; CHECK(!init(&api)); api.build_id = game.build;

    static uint8_t site[0x30000]; auto F = [&](uint32_t o, float f) { memcpy(site + o, &f, 4); };
    *(int32_t*)(site + 0xa88) = 4; F(0x116e0, 1.5f); site[0x1b50] = 3; F(0xb60, 0.5f);
    CHECK(Ask(site) == ""); puts("unmodified game: blank while drilling");
    CHECK(init(&api));

    const struct { float done; const char* want; } steps[] = { { 0, "drilling 0.00 m" }, { 0.12f, "drilling 0.18 m" },
        { 0.5533f, "drilling 0.83 m" }, { 0.9999f, "drilling 1.50 m" }, { 1, "drilling 1.50 m" } };
    for (auto& s : steps) { F(0xb60, s.done); const std::string got = Ask(site); printf("  %.4f -> %s\n", s.done, got.c_str()); CHECK(got == s.want); }
    F(0x116e0, 10); F(0xb60, 0.9994f); CHECK(Ask(site) == "drilling 9.99 m");
    F(0xb60, 0.9996f); CHECK(Ask(site) == "drilling 10.0 m"); F(0x116e0, 98.9f); F(0xb60, 1); CHECK(Ask(site) == "drilling 98.9 m");
    F(0x116e0, 1.5f); F(0xb60, 0.5f);
    for (int phase = 0; phase < 8; ++phase) { site[0x1b50] = (uint8_t)phase; CHECK(Ask(site) == (phase == 2 || phase == 3 ? "drilling 0.75 m" : "")); }
    site[0x1b50] = 3;
    for (int tool = -1; tool < 9; ++tool) { *(int32_t*)(site + 0xa88) = tool; CHECK((Ask(site) != "") == (tool == 4)); }
    *(int32_t*)(site + 0xa88) = 4;
    const float odd[] = { -0.1f, 1.1f, __builtin_nanf(""), __builtin_inff() };
    for (float f : odd) { F(0xb60, f); CHECK(Ask(site) == ""); }
    F(0xb60, 0.5f); for (float f : { 0.0f, -1.0f, 1e9f, __builtin_nanf("") }) { F(0x116e0, f); CHECK(Ask(site) == ""); }
    F(0x116e0, 1.5f);
    puts("  right for every phase and tool, and blank for impossible numbers");

    // When the game writes its own caption, it must come through unchanged. A stand-in for that function:
    static char words[] = "drill in hand, no place to set it up here"; static const uint64_t n = sizeof(words) - 1;
    uint8_t code[] = { 0x48,0xb8,0,0,0,0,0,0,0,0, 0x48,0x89,0x01, 0x48,0xc7,0x41,0x08,(uint8_t)n,0,0,0, 0x48,0x89,0xc8, 0xc3 };
    const char* w = words; memcpy(code + 2, &w, 8); memcpy(game.base + 0xd36710, code, sizeof code);
    CHECK(Ask(site) == words); puts("  the game's own captions are left alone\nall passed");
}
