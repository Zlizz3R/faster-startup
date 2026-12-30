// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: skip_camera_flight
//
// The camera flight before you may move. The scene is told that it lasts no time at all, so the loading picture fades
// straight to your character. Only while a save is loading; after you died, in missions and in the story nothing
// changes.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kScenes = 0x03C19150;    // MISC::_GET_ALL_RESPAWN_ANIM_SCENES_FOR_TYPE
constexpr std::uint8_t kScenesStart[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x83, 0x79, 0x10, 0x00};
constexpr std::uint64_t kCreate = 0x04BF3120;    // ANIMSCENE::CREATE_ANIM_SCENE
constexpr std::uint8_t kCreateStart[] = {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x40, 0x83, 0x79, 0x10, 0x00};
constexpr std::uint64_t kLoading = 0x01F6A7C0;   // is the loading screen up?
constexpr std::uint8_t kLoadingStart[] = {0xE9, 0x0B, 0xBB, 0x01, 0x03};
constexpr std::uint64_t kManager = 0x0A9ECAC8;   // all scenes: a table of { id, scene }
constexpr std::uint64_t kCurrent = 0x08002EDC;   // the id of the cutscene that is playing
constexpr int kSceneName = 0x5C, kSceneTime = 0x460, kSceneLength = 0x480;

struct Call { std::uint64_t* args; std::uint64_t* result; std::int32_t count, spare; }; // a command of the game's scripts
using Command = void(Call*);
using Yes = bool();
Command *g_scenes = nullptr, *g_create = nullptr;
Yes* g_ask_loading = nullptr;            // nullptr: it is not where it was, and the parts that ask it stay out
bool g_loading() { return g_ask_loading && g_ask_loading(); }
vise_handle_t g_scenes_hook{}, g_create_hook{};
bool g_opening = false;                 // the script is choosing how you come back into the world
std::uint32_t g_names[8]{};             // the scenes it made for that
int g_count = 0;
std::uint32_t g_short = 0;              // the one that was made short
bool g_by_them = false;                 // by the launcher itself

void on_scenes(Call* c) // "which opening scenes are there for this place?"
{
    if (!g_opening && g_loading()) { g_opening = true; g_count = 0; }
    g_scenes(c);
}
void on_create(Call* c)
{
    if (g_opening && g_count < 8 && c && c->args && c->count >= 1 && g_loading()) {
        const auto name = static_cast<std::uint32_t>(c->args[0]);
        bool known = name == 0; // the same one again takes no second place
        for (int i = 0; i < g_count; ++i) known = known || g_names[i] == name;
        if (!known) g_names[g_count++] = name;
    }
    g_create(c);
}
std::uint8_t* scene_of(std::uint32_t id)
{
    const auto m = at<std::uint64_t>(kManager);
    if (!m) return nullptr;
    const auto groups = *reinterpret_cast<const std::uint32_t*>(m + 8);
    const auto* g = *reinterpret_cast<const std::uint8_t* const*>(m + 16);
    for (std::uint32_t i = 0; g && i < groups && i < 4096; ++i, g += 0x110)
        for (int k = 0; k < 16; ++k)
            if (g[k] < 0x80 && *reinterpret_cast<const std::uint32_t*>(g + 16 + k * 16) == id) return *reinterpret_cast<std::uint8_t* const*>(g + 24 + k * 16);
    return nullptr;
}
bool shorten() // true once it is done
{
    __try {
        const auto id = at<std::uint32_t>(kCurrent);
        std::uint8_t* const s = id ? scene_of(id) : nullptr;
        if (!s) return false;
        std::uint32_t name = 0; float length = 0;
        std::memcpy(&name, s + kSceneName, 4); std::memcpy(&length, s + kSceneLength, 4);
        bool ours = false;
        for (int i = 0; i < g_count; ++i) ours = ours || g_names[i] == name;
        const float none = 0.001f;
        if (ours && id != g_short && length > 0 && length <= none) { g_short = id; g_by_them = true; return true; } // the launcher has done the same just before us: its pauses are left to us
        if (!ours || !(length > 0.5f && length < 60.0f)) return false;
        std::memcpy(s + kSceneLength, &none, 4);
        g_short = id;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { g_opening = false; return false; }
}
