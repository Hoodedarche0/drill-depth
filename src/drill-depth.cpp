// Drill Depth: shows how deep the hole is while you drill, as the game did before December 10 2026.
//
// The game still makes a caption for the drill, but leaves it empty while drilling. This mod
// takes over the one call that asks for that caption and fills in the empty one. It reads two
// numbers and changes nothing else, so other players do not need it.
// See docs/HOW_IT_WORKS.md.
#include "../sdk/mod_loader.h"

static const char kMod[] = "drill-depth";

// Where things are in each version of the game this mod knows. Offsets are in the site, or in the
// drill's own record if the site keeps a pointer to one.
struct Build {
    const char* id;
    uint32_t call, caption;             // the call that asks for the caption, and the function it calls
    uint32_t tool, deepest, record;     // record: 0 if the next two are in the site itself
    uint32_t phase, done;
};
static const Build kBuilds[] = {
    // public, December 20 2026 (Steam 27535554)
    { "8bc760ee0dcf", 0x128b5e8, 0xd36710, 0xa88, 0x116e0, 0, 0x1b50, 0xb60 },
    // staging5, December 26 2026 (Steam 27700264)
    { "d92831bb5c11", 0x11610c5, 0xdb7010, 0x820, 0xe0e8, 0xae0, 0x20, 0x2c4 },
};
static const Build* g_build;

// The game's std::string. Up to 15 characters live inside it, so no memory is ever allocated here.
struct GameString {
    char* text;
    uint64_t length;
    char inside[16];
};

typedef GameString* (*CaptionFn)(GameString* out, const uint8_t* site);
static CaptionFn g_original;

template <class T> static T Read(const uint8_t* site, uint32_t offset) { return *(const T*)(site + offset); }

// "drilling 0.84 m". At most 15 characters. Returns the length.
static uint32_t Write(char* out, float metres) {
    static const char kWord[] = "drilling ";
    uint32_t n = 0;
    while (kWord[n]) { out[n] = kWord[n]; ++n; }
    // Other mods can allow holes of 10 m and more: then one decimal, to stay within 15.
    const bool big = metres >= 9.995f;
    const int v = (int)(metres * (big ? 10.0f : 100.0f) + 0.5f), one = big ? 10 : 100;
    if (v / one >= 10) out[n++] = (char)('0' + v / one / 10);
    out[n++] = (char)('0' + v / one % 10);
    out[n++] = '.';
    if (!big) out[n++] = (char)('0' + v % 100 / 10);
    out[n++] = (char)('0' + v % 10);
    out[n++] = ' ';
    out[n++] = 'm';
    out[n] = 0;
    return n;
}

static GameString* Caption(GameString* out, const uint8_t* site) {
    GameString* s = g_original(out, site);
    if (!s || s->length || s->text != s->inside) return s;    // the game has something to say itself
    enum { kDrillTool = 4, kStood = 2, kDrilling = 3 };
    const Build& b = *g_build;
    const uint8_t* drill = b.record ? Read<const uint8_t*>(site, b.record) : site;
    if (!drill) return s;
    const uint8_t phase = Read<uint8_t>(drill, b.phase);
    if (Read<int32_t>(site, b.tool) != kDrillTool || (phase != kStood && phase != kDrilling)) return s;
    const float done = Read<float>(drill, b.done);             // 0 to 1
    const float deepest = Read<float>(site, b.deepest);     // 1.5 m unless a mod changed it
    if (!(done >= 0.0f && done <= 1.0f && deepest > 0.0f && deepest < 99.0f)) return s;
    s->length = Write(s->inside, done * deepest);
    return s;
}

MOD_LOADER_EXPORT int ModLoaderInit(const ModLoaderApi* api) {
    if (api->abi < 2) {
        api->Log(kMod, "This mod needs a newer Backhoe. Run the newest BackhoeSetup.exe.");
        return 0;
    }
    for (const Build& k : kBuilds) if (ModLoaderSame(api->build_id, k.id)) g_build = &k;
    if (!g_build) {
        api->Log(kMod, "This game build is not supported yet, so no depth is shown. Look for a mod update.");
        return 0;
    }
    return api->HookCall(kMod, g_build->call, g_build->caption, (void*)&Caption, (void**)&g_original);
}
