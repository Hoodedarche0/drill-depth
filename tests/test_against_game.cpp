// Runs the built drill-depth.dll against a real dirttown.exe on 64-bit Linux. The game is mapped
// as data and never started. The game's own call is then made on a made-up site.
// Usage: test_against_game <dirttown.exe> <drill-depth.dll>
#include "pe_map.h"
static Image game; static PatchLedger ledger; static std::string log_text; static uint8_t* stub;
// The same places in each version of the game.
struct Build { const char* id; uint32_t call, caption, tool, deepest, record, phase, done; std::vector<uint32_t> lists; };
static const Build kBuilds[] = {
    { "8bc760ee0dcf", 0x128b5e8, 0xd36710, 0xa88, 0x116e0, 0, 0x1b50, 0xb60, {} },
    { "d92831bb5c11", 0x11610c5, 0xdb7010, 0x820, 0xe0e8, 0xae0, 0x20, 0x2c4, { 0xad8 } },
};
static const Build* B;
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
    const uint8_t* c = game.base + B->call; CHECK(c[0] == 0xe8);
    Str s; memset(&s, 0xcc, sizeof s);
    Str* r = ((CaptionFn)(c + 5 + *(int32_t*)(c + 1)))(&s, site);
    CHECK(r == &s && s.guard == 0xccccccccccccccccull && strlen(s.p) == s.n);
    return std::string(s.p, s.n);
}
int main(int c, char** v) {
    CHECK(c == 3);
    game = Map(v[1], true); for (auto& k : kBuilds) if (!strcmp(k.id, game.build)) B = &k;
    CHECK(B); printf("game %s\n", game.build); Image mod = Map(v[2], false);
    stub = (uint8_t*)mmap((void*)0x13ff00000, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHECK(stub != MAP_FAILED);
    auto init = (MS int (*)(const ModLoaderApi*))Export(mod, "ModLoaderInit"); CHECK(init);
    ModLoaderApi api = {}; api.abi = 1; api.build_id = game.build; api.game = game.base;
    api.Log = (decltype(api.Log))Log; api.HookCall = (decltype(api.HookCall))HookCall;
    CHECK(!init(&api)); api.abi = 2; api.build_id = "000000000000"; CHECK(!init(&api)); api.build_id = game.build;

    static uint8_t site[0x30000], record[0x1000], list[0x1000]; uint8_t* drill = B->record ? record : site;
    auto Point = [&](uint32_t o, uint8_t* to) { memcpy(site + o, &to, 8); };
    if (B->record) Point(B->record, record);
    for (uint32_t o : B->lists) Point(o, list);
    auto D = [&](float f) { memcpy(drill + B->done, &f, 4); };
    auto F = [&](uint32_t o, float f) { memcpy(site + o, &f, 4); };
    *(int32_t*)(site + B->tool) = 4; F(B->deepest, 1.5f); drill[B->phase] = 3; D(0.5f);
    CHECK(Ask(site) == ""); puts("unmodified game: blank while drilling");
    CHECK(init(&api));

    const struct { float done; const char* want; } steps[] = { { 0, "drilling 0.00 m" }, { 0.12f, "drilling 0.18 m" },
        { 0.5533f, "drilling 0.83 m" }, { 0.9999f, "drilling 1.50 m" }, { 1, "drilling 1.50 m" } };
    for (auto& s : steps) { D(s.done); const std::string got = Ask(site); printf("  %.4f -> %s\n", s.done, got.c_str()); CHECK(got == s.want); }
    F(B->deepest, 10); D(0.9994f); CHECK(Ask(site) == "drilling 9.99 m");
    D(0.9996f); CHECK(Ask(site) == "drilling 10.0 m"); F(B->deepest, 98.9f); D(1); CHECK(Ask(site) == "drilling 98.9 m");
    F(B->deepest, 1.5f); D(0.5f);
    for (int phase = 0; phase < 8; ++phase) { drill[B->phase] = (uint8_t)phase; CHECK(Ask(site) == (phase == 2 || phase == 3 ? "drilling 0.75 m" : "")); }
    drill[B->phase] = 3;
    for (int tool = -1; tool < 9; ++tool) { *(int32_t*)(site + B->tool) = tool; CHECK((Ask(site) != "") == (tool == 4)); }
    *(int32_t*)(site + B->tool) = 4;
    const float odd[] = { -0.1f, 1.1f, __builtin_nanf(""), __builtin_inff() };
    for (float f : odd) { D(f); CHECK(Ask(site) == ""); }
    D(0.5f); for (float f : { 0.0f, -1.0f, 1e9f, __builtin_nanf("") }) { F(B->deepest, f); CHECK(Ask(site) == ""); }
    F(B->deepest, 1.5f);
    puts("  right for every phase and tool, and blank for impossible numbers");

    // When the game writes its own caption, it must come through unchanged. A stand-in for that function:
    static char words[] = "drill in hand, no place to set it up here"; static const uint64_t n = sizeof(words) - 1;
    uint8_t code[] = { 0x48,0xb8,0,0,0,0,0,0,0,0, 0x48,0x89,0x01, 0x48,0xc7,0x41,0x08,(uint8_t)n,0,0,0, 0x48,0x89,0xc8, 0xc3 };
    const char* w = words; memcpy(code + 2, &w, 8); memcpy(game.base + B->caption, code, sizeof code);
    CHECK(Ask(site) == words); puts("  the game's own captions are left alone\nall passed");
}
