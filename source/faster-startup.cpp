// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Faster Startup: from "Play" to playing without waiting for things nobody needs. Nine parts, each on its own, and almost each with
// its own switch in faster-startup.ini, beside the plugin (7 only keeps the game from stopping, so it has none):
//  1. The account screen. The game waits there for a button. This goes on for you, once per start, the way the button
//     does it: as soon as the player is signed in, the screen gets the signal the button would give. Before that the game
//     idles for almost two seconds until some device has said a word; it is told so at once. And it wants to have heard
//     from the keyboard, or it stops later with "controller disconnected"; so it is sent F24, a key no keyboard has and
//     nothing uses, and only while the game's window is in front. Where the launcher does not pass the keyboard on (another
//     mod does that then) this is not enough: until the world is there, that message gets the answer it waits for. And in the
//     world it would still stand there, until something is pressed; so it is left out until the first press. After that
//     it comes as always, when a controller really is gone.
//     A controller also belongs to nobody at first: the game gives it to the player when a button is pressed on it, and until
//     then even its sticks do nothing. Whoever has passed the account screen with a button is playing with it already; here
//     nobody has. So the first stick or trigger that is moved counts like a button, once.
//  2. The camera flight before you may move. The scene is told that it lasts no time at all, so the loading picture fades
//     straight to your character. Only while a save is loading; after you died, in missions and in the story nothing changes.
//  3. The two pauses behind the loading picture. Once the surroundings are there the game still waits two seconds, first for
//     the flight that is left out and then again for you. Both only look at one of the game's clocks, so it is put forward.
//  4. The game reads shaders.rpf in 105,000 pieces of about 5 KB, one after the other, and waits for the disk every time.
//     While the game starts, those pieces come from memory. Every other file, and that one later on, is read as always.
//  5. While it loads, the game's main thread checks about 1,400 times whether some small thing is ready, and sleeps for a
//     millisecond before each look, which is one and a half in truth: two seconds and more in bed. Here it only blinks.
//  6. For its list of 20,000 or so default settings the game looks through the whole list from the end for each new entry, half
//     a second of one core. Here eight entries are looked at in one go; the answer is the same.
//  7. The loading picture is drawn by a thread of its own, and once in a while that wants to hand over some values before the
//     game has made the memory for them, at which the game stops itself. The quicker the start, the likelier. As long as there
//     is no such memory, there is nothing to hand over.
//  8. VODKA has NVIDIA's shader cache opened once before the first picture, and the game waits 0.8 seconds for it. Here that is
//     done on the side, while the world is loading (the early part switches VODKA's own off).
//  9. The film with the logos, 15 seconds. The game has a command for leaving it out, -skipToIIS, which most launchers give it. Where
//     one does not (Darner), the mark that this command leaves in the game is set here.
// The first seconds, before the game itself begins, are the matter of faster-startup-early.dll.
// Nothing is written to disk and none of the game's files is changed. For GTA VI 1.0.2.1 only; it does nothing on any other.
#include <vise.hpp>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <intrin.h>
#include <immintrin.h>
#include <d3d12.h>
#include <d3dcompiler.h>
#include <dxgi1_6.h>
#include <psapi.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>

#include "their-own.h"

namespace {
// where things are in 1.0.2.1, and how they begin
constexpr std::uint64_t kUpdate = 0x027ED280;    // the account screen, called every frame while it is shown
constexpr std::uint8_t kUpdateStart[] = {0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x80, 0xB9, 0x80, 0x00, 0x00, 0x00, 0x01};
constexpr std::uint64_t kPlayer = 0x027ED730;    // the signed-in player of the main controller, or 0
constexpr std::uint8_t kPlayerStart[] = {0x48, 0x83, 0xEC, 0x28, 0xE8};
constexpr std::uint32_t kGoOn = 0x3CCAF19B;      // what the button sets
constexpr int kSignal = 0x18, kShown = 0x48, kPicker = 0x80; // the screen's own fields
constexpr std::uint64_t kReady = 0x0041E8C0;     // has the player's device said a word? (devices, which)
constexpr std::uint8_t kReadyStart[] = {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xCE};
constexpr std::uint64_t kLost = 0x02642FEA;      // where "controller disconnected" asks that, once a picture, and stays until the answer is yes
constexpr std::uint8_t kLostStart[] = {0x89, 0xC1, 0xB0, 0x02, 0x84, 0xC9, 0x75};
constexpr std::uint64_t kWhichMessage = 0x02234800; // is there a message that stops everything? writes which one, or 0
constexpr std::uint8_t kWhichMessageStart[] = {0x56, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x89, 0xCE, 0x8B, 0x0D};
constexpr std::uint32_t kNoController = 0xF12FFBE6; // "controller disconnected"
constexpr std::uint64_t kTouched = 0x00329920;   // is there a device you play with? No until the first press, and no again when it is gone
constexpr std::uint8_t kTouchedStart[] = {0x48, 0x83, 0xEC, 0x28, 0x8A, 0x0D, 0xEA, 0x17, 0x85};
constexpr std::uint64_t kSomeone = 0x006AEC10;   // is a controller on which a button was pressed in this answer? (answer)
constexpr std::uint8_t kSomeoneStart[] = {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8D, 0x79, 0x28};
constexpr std::uint64_t kSearching = 0x006AEBBE; // where the game asks that while it looks for the player's controller
constexpr std::uint64_t kControllers = 0x09AB3020; // all about controllers: how many are without a player, and them
constexpr int kHowMany = 0x564, kThem = 0x568;
constexpr std::uint64_t kReading = 0x02211B40;   // what a controller says now (which one, where to)
constexpr std::uint64_t kInput = 0x059258A0;     // the game's GameInput; 0x20 gives a reading (kind, device or none for any, where to)
constexpr std::uint8_t kReadingStart[] = {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8D, 0x71, 0x28};
constexpr std::uint8_t kInputStart[] = {0x56, 0x48, 0x83, 0xEC, 0x30, 0x48, 0x8B, 0x05, 0x3C, 0xBD, 0x18, 0x04, 0x48, 0x85};
constexpr std::uint64_t kCopy = 0x02211310;      // puts one into an answer (answer, which one)
constexpr std::uint8_t kCopyStart[] = {0x56, 0x48, 0x83, 0xEC, 0x20, 0xC5, 0xFC, 0x10, 0x02, 0x48, 0x89, 0xCE, 0xC5};
constexpr int kFree = 0x48, kItsDevice = 0x20;   // so big is one of them
constexpr std::uint64_t kActive = 0x0AB7B114;    // the device that was used last: a key or button << 8 | which of the devices below
constexpr std::uint64_t kNext = 0x0223301B;      // where that is taken over, once a picture
constexpr std::uint8_t kNextStart[] = {0x8B, 0x05, 0xF3, 0x80, 0x94, 0x08, 0x8B, 0x0D, 0x99, 0xE4, 0x87, 0x07};
constexpr std::uint64_t kPads = 0x09AB14C8;      // the devices: 0 the keyboard, 1 to 4 the controllers
constexpr std::uint64_t kPadClass = 0x065F1CC0;  // what a controller is known by
constexpr int kPadSticks = 0x38;                 // four numbers from -1 to 1
constexpr std::uint32_t kPadUsed = 0x300000;     // what the game itself puts there for "a controller"
constexpr std::uint64_t kNoFilm = 0x074FC238;    // set by -skipToIIS
constexpr std::uint64_t kSetNoFilm = 0x0221627C; // where the game does that
constexpr std::uint8_t kSetNoFilmStart[] = {0xC6, 0x05, 0xB5, 0x5F, 0x2E, 0x05, 0x01};
constexpr int kDevice = 0x50, kDevices = 5, kWord = 0x18, kWhich = 0x190; // a device: { asked at, ..., last word at }
constexpr std::uint64_t kScenes = 0x03C19150;    // MISC::_GET_ALL_RESPAWN_ANIM_SCENES_FOR_TYPE
constexpr std::uint8_t kScenesStart[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x83, 0x79, 0x10, 0x00};
constexpr std::uint64_t kCreate = 0x04BF3120;    // ANIMSCENE::CREATE_ANIM_SCENE
constexpr std::uint8_t kCreateStart[] = {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x40, 0x83, 0x79, 0x10, 0x00};
constexpr std::uint64_t kLoading = 0x01F6A7C0;   // is the loading screen up?
constexpr std::uint8_t kLoadingStart[] = {0xE9, 0x0B, 0xBB, 0x01, 0x03};
constexpr std::uint64_t kManager = 0x0A9ECAC8;   // all scenes: a table of { id, scene }
constexpr std::uint64_t kCurrent = 0x08002EDC;   // the id of the cutscene that is playing
constexpr int kSceneName = 0x5C, kSceneTime = 0x460, kSceneLength = 0x480;
constexpr std::uint64_t kLoadScene = 0x09DD7D40; // the surroundings being loaded: +0xD busy
constexpr std::uint64_t kClock = 0x0A943768;     // the clock the game's scripts wait by, in ms
constexpr std::uint64_t kReadFile = 0x06793970;  // the game's way to ReadFile
constexpr std::uint64_t kReads = 0x00F4368A;     // where it goes that way: call [kReadFile]
constexpr std::uint8_t kReadsStart[] = {0xFF, 0x15, 0xE0, 0x02, 0x85, 0x05};

constexpr std::uint64_t kSleep = 0x06793B98;     // the game's way to Sleep
constexpr std::uint64_t kSleeps = 0x0092ECA0;    // where it goes that way: jmp [kSleep], so whoever called this is the one who sleeps
constexpr std::uint8_t kSleepsStart[] = {0x48, 0xFF, 0x25, 0xF1, 0x4E, 0xE6, 0x05};
// Where the main thread only waits for files while it loads: the places right behind those calls. Not among them, and that is
// on purpose: 23CA9F9, 23CEF51, 23CF729, 21B70A5, 21B7220 and 21B7606. Those loops send a list of drawing work to the render
// thread each time round, and at a few thousand rounds the memory for it runs dry and the game stops (seen once in five starts).
constexpr std::uint32_t kLooks[] = {0x1E1011F, 0x1E1018F, 0x1E101D7, 0x1E10287, 0x1C82BA3, 0x1C82C00, 0x1DEF27D, 0x5761A6B};

constexpr std::uint64_t kSearch = 0x055B8B50;    // goes through a list from its end until a function says stop (list, function)
constexpr std::uint8_t kSearchStart[] = {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xCF};
constexpr std::uint64_t kSameName = 0x02EBF810;  // the function "is it the one of this name?"
constexpr std::uint64_t kHandOver = 0x04E310F0;  // hands the drawing thread's changed values to the graphics card
constexpr std::uint8_t kHandOverStart[] = {0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x70, 0x8B, 0x05};
constexpr std::uint64_t kRoom = 0x077AE264;      // how much memory there is for them in a picture, 0 until it is made
constexpr std::uint64_t kChanged = 0x08FCF880;   // bit 3: there is something to hand over

vise::Host g_host(nullptr);
std::uint64_t g_base = 0;
std::atomic<bool> g_stop{false};
void say(const char* t) { g_host.log(VISE_LOG_INFO, (std::string("[faster-startup] ") + t).c_str()); }
template <class T> T at(std::uint64_t rva) { return *reinterpret_cast<const T*>(g_base + rva); }
template <std::size_t N> bool is(std::uint64_t rva, const std::uint8_t (&bytes)[N]) { return std::memcmp(reinterpret_cast<const void*>(g_base + rva), bytes, N) == 0; }

// ---- 1. the account screen ------------------------------------------------------------------------------------------------

using Update = void(void*);
using Player = std::uint64_t();
Update* g_update = nullptr;
Player* g_player = nullptr;
vise_handle_t g_update_hook{};
std::atomic<bool> g_passed{false};
std::atomic<bool> g_playing{false};     // the world is there
bool g_no_lost = false;                 // no "controller disconnected" before that

void on_update(void* self)
{
    g_update(self);
    if (g_passed || !self) return;
    auto* const screen = static_cast<std::uint8_t*>(self);
    std::uint32_t signal = 0;
    std::memcpy(&signal, screen + kSignal, sizeof signal);
    if (!(screen[kShown] & 1) || signal != 0 || (screen[kPicker] & 1)) return; // not there yet, busy, or you are choosing an account
    if (g_player() == 0) return;
    g_passed = true; // only once: whoever comes back here later wants to choose
    std::memcpy(screen + kSignal, &kGoOn, sizeof kGoOn);
    say("account screen passed");
}
using Ready = bool(std::uint8_t*, std::int32_t);
Ready* g_ready = nullptr;
vise_handle_t g_ready_hook{};
bool on_ready(std::uint8_t* devices, std::int32_t who)
{
    if (g_ready(devices, who)) return true;
    if (g_no_lost && g_passed && !g_playing && reinterpret_cast<std::uint64_t>(_ReturnAddress()) == g_base + kLost) {
        static bool said = false;
        if (!said) { said = true; say("nobody has touched anything yet, and nobody is asked to connect a controller"); }
        return true;
    }
    if (g_passed || !devices || who < 0 || who >= kDevices) return false; // later on it is a real question
    std::int32_t* which = nullptr;
    std::memcpy(&which, devices + kWhich, sizeof which);
    if (!which || *which < 0 || *which >= kDevices) return false;
    std::memcpy(devices + *which * kDevice + kWord, devices + who * kDevice, 4); // "just now"
    return g_ready(devices, who);
}
using WhichMessage = void(std::uint32_t*);
using Touched = bool();
WhichMessage* g_which_message = nullptr;
vise_handle_t g_which_message_hook{};
void on_which_message(std::uint32_t* out)
{
    g_which_message(out);
    static std::atomic<bool> touched{false};
    if (touched) return; // from now on it is a real one
    if (reinterpret_cast<Touched*>(g_base + kTouched)()) { touched = true; return; } // asked every frame, so the first press is not missed
    if (!out || *out != kNoController) return;
    *out = 0;
    static std::atomic<bool> said{false};
    if (!said.exchange(true)) say("no \"controller disconnected\" as long as nothing has been pressed");
}
bool g_sticks = false;                  // the first stick counts
struct Said { std::uint32_t buttons; float left, right, x, y, rx, ry; }; // what a controller says
struct Rest { float v[6]; bool known; };  // how a controller's sticks and triggers were when it was first looked at
bool moved(const float* v, int n, Rest& at_rest) // more than a worn stick does by itself, and different from the first look: some always stand askew
{
    for (int i = 0; i < n; ++i) if (!(v[i] >= -1.01f && v[i] <= 1.01f)) return false;
    if (!at_rest.known) { std::memcpy(at_rest.v, v, n * sizeof *v); at_rest.known = true; return false; }
    for (int i = 0; i < n; ++i) if (v[i] - at_rest.v[i] > 0.35f || at_rest.v[i] - v[i] > 0.35f) return true;
    return false;
}
using Someone = bool(std::uint8_t*);
Someone* g_someone = nullptr;
vise_handle_t g_someone_hook{};
bool g_free_sticks = false;
// A controller belongs to nobody until a button is pressed on it, and until then its sticks do nothing. Here a stick or trigger
// counts as well, once. This is asked after the search itself, because Darner puts a search of its own there.
bool free_and_moved(std::uint8_t* answer)
{
    static Rest rest[16]{};
    static std::uint32_t many = 0;
    const auto n = at<std::uint32_t>(kControllers + kHowMany);
    auto* const them = at<std::uint8_t*>(kControllers + kThem);
    if (!them || n > 16) return false;
    if (n != many) { std::memset(rest, 0, sizeof rest); many = n; } // one came or went: look anew
    for (std::uint32_t i = 0; i < n; ++i) {
        void** says = nullptr; // a GameInput reading: 0x10 lets go of it, 0xB0 gives the state of a gamepad
        reinterpret_cast<void* (*)(void*, void***)>(g_base + kReading)(them + i * kFree, &says);
        if (!says && !*reinterpret_cast<void**>(them + i * kFree + kItsDevice)) // Darner's controller names no device
            if (void*** const input = reinterpret_cast<void*** (*)()>(g_base + kInput)())
                if (reinterpret_cast<std::int32_t (*)(void*, std::uint32_t, void*, void***)>((*input)[0x20 / 8])(input, 0x40000, nullptr, &says) < 0) says = nullptr;
        if (!says) continue;
        auto* const f = reinterpret_cast<void**>(*says);
        Said s{};
        const bool pad = reinterpret_cast<bool (*)(void*, Said*)>(f[0xB0 / 8])(says, &s);
        reinterpret_cast<std::uint32_t (*)(void*)>(f[0x10 / 8])(says);
        if (!pad || !moved(&s.left, 6, rest[i])) continue;
        reinterpret_cast<void* (*)(void*, void*)>(g_base + kCopy)(answer, them + i * kFree);
        g_free_sticks = false;
        say("a stick was moved, the controller is yours");
        return true;
    }
    return false;
}
bool on_someone(std::uint8_t* answer)
{
    const bool found = g_someone(answer);
    if (!g_free_sticks || !g_passed || !answer || reinterpret_cast<std::uint64_t>(_ReturnAddress()) != g_base + kSearching) return found;
    if (found) { g_free_sticks = false; return true; } // a button was quicker
    __try { return free_and_moved(answer); }
    __except (EXCEPTION_EXECUTE_HANDLER) { g_free_sticks = false; return false; } // it went away just now: with a button, as always
}
void first_stick()
{
    if (!g_sticks) return;
    __try {
        auto* const active = reinterpret_cast<std::uint32_t*>(g_base + kActive);
        if (const auto i = *active & 0xFF; i >= 1 && i <= 4) { g_sticks = false; return; } // a button was quicker
        for (std::uint32_t i = 1; i <= 4; ++i) {
            const auto pad = at<std::uint64_t>(kPads + 8 * i);
            if (!pad || *reinterpret_cast<const std::uint64_t*>(pad) != g_base + kPadClass) continue;
            float s[4]; std::memcpy(s, reinterpret_cast<const void*>(pad + kPadSticks), sizeof s);
            static Rest rest[5]{};
            if (!moved(s, 4, rest[i])) continue;
            *active = kPadUsed | i;
            g_sticks = false;
            say("the first stick counts, you play with the controller");
            return;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) { g_sticks = false; }
}
bool in_front()
{
    DWORD owner = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &owner);
    return owner == GetCurrentProcessId();
}
void press(bool up)
{
    INPUT i{};
    i.type = INPUT_KEYBOARD; i.ki.wVk = VK_F24; i.ki.wScan = 0x76; i.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    SendInput(1, &i, sizeof i);
}
// Waits until the screen has been passed and the window is in front, then says hello twice.
DWORD WINAPI hello(void*)
{
    for (int left = 2; left > 0 && !g_stop;) {
        Sleep(g_passed ? 60 : 200);
        if (!g_passed || !in_front()) continue;
        press(false); Sleep(50); press(true);
        if (--left) Sleep(1500);
    }
    if (!g_stop) say("the keyboard has said hello");
    return 0;
}

// ---- 2. the camera flight -------------------------------------------------------------------------------------------------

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

// ---- 4. shaders.rpf from memory -------------------------------------------------------------------------------------------

using Read = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
using Same = BOOL(WINAPI*)(HANDLE, HANDLE);
Read g_read = nullptr;
Same g_same = nullptr;
SRWLOCK g_lock = SRWLOCK_INIT;          // shared: reading from the copy; exclusive: taking it away
const std::uint8_t* g_copy = nullptr;
std::uint64_t g_size = 0;
std::atomic<HANDLE> g_file{nullptr};    // the game's handle, and the same one kept by us, to know it again
HANDLE g_keep = nullptr;
std::atomic<HANDLE> g_others[64]{};     // looked at, some other file
std::atomic<std::uint32_t> g_served{0}, g_wrong{0};
bool g_check = false;                   // verify=1: read as always and compare
std::atomic<bool> g_over{false};        // the start is over

bool copy_out(void* to, std::uint64_t from, std::uint32_t n)
{
    __try { std::memcpy(to, g_copy + from, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; } // the disk failed: the game asks for itself then
}
bool equal(const void* a, std::uint64_t from, std::uint32_t n)
{
    __try { return std::memcmp(a, g_copy + from, n) == 0; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
DWORD WINAPI fetch(void*) // has Windows bring all of it into memory in one go
{
    const ULONGLONG t = GetTickCount64();
    WIN32_MEMORY_RANGE_ENTRY r{const_cast<std::uint8_t*>(g_copy), static_cast<SIZE_T>(g_size)};
    if (g_copy) PrefetchVirtualMemory(GetCurrentProcess(), 1, &r, 0);
    char s[96]; std::snprintf(s, sizeof s, "shaders.rpf is in memory, %llu MB in %llu ms", static_cast<unsigned long long>(g_size >> 20), static_cast<unsigned long long>(GetTickCount64() - t)); say(s);
    return 0;
}
bool map(const wchar_t* path)
{
    const HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    LARGE_INTEGER size{};
    if (f == INVALID_HANDLE_VALUE || !GetFileSizeEx(f, &size)) { say("shaders.rpf is read as always"); return false; }
    const HANDLE m = CreateFileMappingW(f, nullptr, PAGE_READONLY, 0, 0, nullptr);
    auto* const p = m ? static_cast<const std::uint8_t*>(MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0)) : nullptr;
    if (m) CloseHandle(m);
    CloseHandle(f);
    if (!p) { say("shaders.rpf is read as always"); return false; }
    AcquireSRWLockExclusive(&g_lock); g_size = static_cast<std::uint64_t>(size.QuadPart); g_copy = p; ReleaseSRWLockExclusive(&g_lock);
    if (HANDLE t = CreateThread(nullptr, 0, &fetch, nullptr, 0, nullptr)) CloseHandle(t);
    return true;
}
bool is_shaders(HANDLE h) // the first time it is seen it is mapped; the lock must not be held
{
    const HANDLE known = g_file.load(std::memory_order_acquire);
    if (known) return h == known && g_same(h, g_keep);
    const auto slot = (reinterpret_cast<std::uintptr_t>(h) >> 2) & 63;
    if (g_others[slot].load(std::memory_order_relaxed) == h) return false;
    wchar_t p[600]{};
    const DWORD l = GetFinalPathNameByHandleW(h, p, 599, 0);
    if (l < 12 || l >= 599 || _wcsicmp(p + l - 12, L"\\shaders.rpf") != 0) { g_others[slot].store(h, std::memory_order_relaxed); return false; }
    static std::atomic<bool> once{false};
    if (once.exchange(true) || !DuplicateHandle(GetCurrentProcess(), h, GetCurrentProcess(), &g_keep, 0, FALSE, DUPLICATE_SAME_ACCESS) || !map(p)) {
        g_others[slot].store(h, std::memory_order_relaxed); // it is read as always, and not looked at again each time
        return false;
    }
    g_file.store(h, std::memory_order_release);
    return true;
}
BOOL WINAPI on_read(HANDLE h, LPVOID b, DWORD n, LPDWORD got, LPOVERLAPPED o)
{
    if (o && !o->hEvent && got && n && n <= 0x100000 && !g_over && is_shaders(h) && TryAcquireSRWLockShared(&g_lock)) {
        const std::uint64_t from = static_cast<std::uint64_t>(o->OffsetHigh) << 32 | o->Offset;
        const bool ours = g_copy && from + n <= g_size;
        const bool done = ours && !g_check && copy_out(b, from, n);
        ReleaseSRWLockShared(&g_lock);
        if (done) { ++g_served; *got = n; o->Internal = 0; o->InternalHigh = n; return TRUE; }
        if (ours && g_check) { // verify=1: read as always and compare
            const BOOL r = g_read(h, b, n, got, o);
            AcquireSRWLockShared(&g_lock);
            if (r && g_copy) { ++g_served; if (!equal(b, from, *got)) ++g_wrong; }
            ReleaseSRWLockShared(&g_lock);
            return r;
        }
    }
    return g_read(h, b, n, got, o);
}
void let_go() // the start is over: give the memory back
{
    g_over = true;
    AcquireSRWLockExclusive(&g_lock); const auto* p = g_copy; g_copy = nullptr; ReleaseSRWLockExclusive(&g_lock);
    if (!p) return;
    UnmapViewOfFile(p);
    char s[120]; std::snprintf(s, sizeof s, "%u pieces of shaders.rpf came from memory%s", g_served.load(), g_check ? (g_wrong ? ", SOME DIFFERENT" : ", all the same") : ""); say(s);
}

// ---- 3. the two pauses ----------------------------------------------------------------------------------------------------

bool g_waits = true;                    // skip_waits
bool g_hurry = false;                   // the flight is left out, the loading picture still up
int g_steps = 0;                        // how often the clock was put forward

void hurry()
{
    static bool busy = false;
    static int since = 0;
    if (const auto id = at<std::uint32_t>(kCurrent); id && id != g_short) { g_hurry = false; busy = false; say("another scene has begun, its pauses stay"); return; }
    if (at<std::uint8_t>(kLoadScene + 0xD) & 1) { busy = true; since = 0; return; }
    if (!busy || ++since < 4) return;   // the game starts its pause a frame or two after the surroundings are there
    busy = false;
    auto* const clock = reinterpret_cast<std::uint32_t*>(g_base + kClock);
    clock[0] += 2100; clock[2] += 2100; // now and one frame ago; between them it counts frames
    ++g_steps;
}

// ---- 5. naps --------------------------------------------------------------------------------------------------------------

using Nap = void(WINAPI*)(DWORD);
Nap g_nap = nullptr;
std::uint64_t g_blink = 0;              // 25 microseconds
std::atomic<std::uint32_t> g_blinks{0};
void WINAPI on_nap(DWORD ms)
{
    const auto from = static_cast<std::uint32_t>(reinterpret_cast<std::uint64_t>(_ReturnAddress()) - g_base);
    bool look = false;
    if (!g_over && ms) for (const auto k : kLooks) look = look || k == from;
    if (!look) { g_nap(ms); return; }
    ++g_blinks;
    LARGE_INTEGER a, b;
    QueryPerformanceCounter(&a);
    do { for (int i = 0; i < 40; ++i) _mm_pause(); QueryPerformanceCounter(&b); } while (static_cast<std::uint64_t>(b.QuadPart - a.QuadPart) < g_blink);
    SwitchToThread();
}
// ---- 6. the long list ----------------------------------------------------------------------------------------------------

using Search = std::uint32_t(std::uint8_t*, std::uint8_t*);
Search* g_search = nullptr;
vise_handle_t g_search_hook{};
bool g_search_on = false, g_hand_over_on = false; // these two are taken out again after the start
std::atomic<std::uint32_t> g_searches{0}, g_search_wrong{0};
struct Entry { std::uint32_t name, a, b; };
// The last entry of this name, or -1. Three registers hold eight entries; every third number is a name.
std::int32_t last_of(const Entry* e, std::int32_t n, std::uint32_t name)
{
    const __m256i want = _mm256_set1_epi32(static_cast<int>(name));
    while (n >= 8) {
        n -= 8;
        const auto* p = reinterpret_cast<const __m256i*>(e + n);
        const auto m = [&](int i) { return static_cast<std::uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpeq_epi32(_mm256_loadu_si256(p + i), want)))); };
        const std::uint32_t hit = (m(0) | m(1) << 8 | m(2) << 16) & 0x249249;
        if (hit) { unsigned long bit = 0; _BitScanReverse(&bit, hit); _mm256_zeroupper(); return n + static_cast<std::int32_t>(bit / 3); }
    }
    _mm256_zeroupper();
    while (--n >= 0) if (e[n].name == name) return n;
    return -1;
}
std::uint32_t on_search(std::uint8_t* list, std::uint8_t* f)
{
    if (g_over || !list || !f || *reinterpret_cast<const std::uint64_t*>(f + 0x50) != g_base + kSameName) return g_search(list, f);
    auto** const about = reinterpret_cast<std::uint64_t**>((reinterpret_cast<std::uint64_t>(f) + 15) & ~15ull); // { where the answer goes, the name }
    const auto n = *reinterpret_cast<const std::int32_t*>(list + 0x2C);
    const auto* const e = *reinterpret_cast<const Entry* const*>(list + 0x30);
    const std::uint32_t name = *reinterpret_cast<const std::uint32_t*>(about[1]);
    ++g_searches;
    const std::int32_t i = name && n > 0 && e ? last_of(e, n, name) : -1; // an entry without a name is never meant
    if (g_check) {
        const std::uint64_t before = *about[0];
        const std::uint32_t r = g_search(list, f);
        if (r != (i < 0 ? 1u : 0u) || (i >= 0 && *about[0] != reinterpret_cast<std::uint64_t>(e + i)) || (i < 0 && *about[0] != before)) ++g_search_wrong;
        return r;
    }
    if (i < 0) return 1;
    *about[0] = reinterpret_cast<std::uint64_t>(e + i);
    return 0;
}

// ---- 7. values without memory ---------------------------------------------------------------------------------------------

using HandOver = void(void*, void*, void*, void*);
HandOver* g_hand_over = nullptr;
vise_handle_t g_hand_over_hook{};
std::atomic<std::uint32_t> g_left{0};
void on_hand_over(void* a, void* b, void* c, void* d)
{
    if (b && !c && at<std::uint32_t>(kRoom) == 0) { // it would stop the game, or do nothing
        if ((at<std::uint32_t>(kChanged) & 8) && g_left++ == 0) say("no memory for the loading picture's values yet, left out");
        return;
    }
    g_hand_over(a, b, c, d);
}

// ---- 8. NVIDIA's shader cache ---------------------------------------------------------------------------------------------

// Has the driver make a tiny shader it cannot know yet, for which it opens its cache.
DWORD WINAPI open_cache(void*)
{
    const ULONGLONG t = GetTickCount64();
    const HMODULE dx = LoadLibraryW(L"d3d12.dll"), gi = LoadLibraryW(L"dxgi.dll"), co = LoadLibraryW(L"d3dcompiler_47.dll");
    if (!dx || !gi || !co) return 0;
    const auto make = reinterpret_cast<PFN_D3D12_CREATE_DEVICE>(GetProcAddress(dx, "D3D12CreateDevice"));
    const auto factory = reinterpret_cast<HRESULT(WINAPI*)(REFIID, void**)>(GetProcAddress(gi, "CreateDXGIFactory1"));
    const auto compile = reinterpret_cast<pD3DCompile>(GetProcAddress(co, "D3DCompile"));
    IDXGIFactory1* f = nullptr; IDXGIAdapter1* a = nullptr; ID3D12Device* d = nullptr; ID3DBlob* code = nullptr; ID3DBlob* why = nullptr; ID3D12RootSignature* r = nullptr; ID3D12PipelineState* p = nullptr;
    bool done = false;
    if (make && factory && compile && SUCCEEDED(factory(IID_PPV_ARGS(&f)))) {
        for (UINT i = 0; f->EnumAdapters1(i, &a) == S_OK; ++i) {
            DXGI_ADAPTER_DESC1 x{};
            if (SUCCEEDED(a->GetDesc1(&x)) && x.VendorId == 0x10DE) break;
            a->Release(); a = nullptr;
        }
        char text[240];
        std::snprintf(text, sizeof text, "RWByteAddressBuffer u : register(u0); [RootSignature(\"UAV(u0)\")] [numthreads(1,1,1)] void main() { u.Store(0, %uu); }", static_cast<unsigned>(t ^ GetCurrentProcessId() << 8));
        if (a && SUCCEEDED(make(a, D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&d))) // the one the game has already
            && SUCCEEDED(compile(text, std::strlen(text), nullptr, nullptr, nullptr, "main", "cs_5_0", 0, 0, &code, &why))
            && SUCCEEDED(d->CreateRootSignature(0, code->GetBufferPointer(), code->GetBufferSize(), IID_PPV_ARGS(&r)))) {
            D3D12_COMPUTE_PIPELINE_STATE_DESC q{};
            q.pRootSignature = r; q.CS = {code->GetBufferPointer(), code->GetBufferSize()};
            done = SUCCEEDED(d->CreateComputePipelineState(&q, IID_PPV_ARGS(&p)));
        }
    }
    for (IUnknown* u : {static_cast<IUnknown*>(p), static_cast<IUnknown*>(r), static_cast<IUnknown*>(why), static_cast<IUnknown*>(code), static_cast<IUnknown*>(d), static_cast<IUnknown*>(a), static_cast<IUnknown*>(f)}) if (u) u->Release();
    char s[96]; std::snprintf(s, sizeof s, done ? "NVIDIA's shader cache opened on the side, %llu ms" : "NVIDIA's shader cache is left to the driver (%llu ms)", static_cast<unsigned long long>(GetTickCount64() - t)); say(s);
    return 0;
}
// The early part shares and remembers things only while the game starts.
void tell_early_part()
{
    bool there = false;
    static HMODULE m[1024]; // by what they offer, not by name: Windows has an xinput1_1.dll of its own, and it was winmm.dll in 1.2.0
    DWORD need = 0;
    if (K32EnumProcessModules(GetCurrentProcess(), m, sizeof m, &need))
        for (DWORD i = 0; i < need / sizeof(HMODULE) && i < 1024; ++i) {
            const auto over = reinterpret_cast<void (*)()>(GetProcAddress(m[i], "faster_startup_over"));
            if (!over) continue;
            over();
            const auto works = reinterpret_cast<int (*)()>(GetProcAddress(m[i], "faster_startup_working")); // since 1.2.3
            there = there || !works || works();
        }
    else there = true; // nobody can say
    if (!there) say("the early part has not been loaded, so you save less time: xinput1_1.dll and faster-startup-early.dll belong into the folder \"mods\" of your launcher"); // 6Mods can be told a wrong one
}

// Puts ours into one of the slots through which the game calls Windows; -> what was there.
void* take_slot(std::uint64_t rva, void* ours)
{
    auto** const slot = reinterpret_cast<void**>(g_base + rva);
    DWORD old = 0;
    if (!*slot || !VirtualProtect(slot, 8, PAGE_READWRITE, &old)) return nullptr;
    void* const was = *slot;
    *slot = ours;
    VirtualProtect(slot, 8, old, &old);
    return was;
}

// The other way round, unless somebody else has come after us: he keeps his place, and ours only hands on from then on.
void give_back(std::uint64_t rva, const void* ours, void* was)
{
    if (*reinterpret_cast<void**>(g_base + rva) == ours) take_slot(rva, was);
}

// Every frame, once the game's scripts run.
void VISE_CALL on_tick(void*, double dt)
{
    static double ran = 0;
    static bool told = false;
    if (ran == 0) {
        // Only now: Darner puts something of its own next to it while it starts, and gives up if somebody else has been there before.
        if (g_free_sticks && g_host.register_hook(kSomeone, &on_someone, &g_someone, &g_someone_hook, kSomeoneStart) != VISE_OK) { g_free_sticks = false; say("controllers are given to the player by the launcher or with a button, as always"); }
        wchar_t v[8]{};
        if (GetEnvironmentVariableW(L"FASTER_STARTUP_OPEN_CACHE", v, 8) > 0) if (HANDLE t = CreateThread(nullptr, 0, &open_cache, nullptr, 0, nullptr)) CloseHandle(t);
    }
    ran += dt + 0.000001;
    // On a slow disk the game still loads then. Going on for longer was tried for 1.2.5 and left out: nothing could be shown for it.
    if (!g_over && ran > 20) let_go(); // also when shaders.rpf was read as always
    if (!g_playing && ran > 1 && !g_loading()) g_playing = true;
    if (!told && ran > 1 && !g_loading()) told = (tell_early_part(), true);
    if (g_over && (g_hand_over_on || g_search_on)) { // no longer needed: the game's own functions again
        char s[160]; std::snprintf(s, sizeof s, "%u naps shortened, %u quick searches%s", g_blinks.load(), g_searches.load(), g_check ? (g_search_wrong ? ", SOME DIFFERENT" : ", all the same") : ""); say(s);
        if (g_hand_over_on) g_host.unregister_hook(g_hand_over_hook);
        if (g_search_on) g_host.unregister_hook(g_search_hook);
        g_hand_over_on = g_search_on = false;
    }
    if (g_playing) first_stick();
    if (!g_opening && !g_hurry) return;
    if (!g_loading()) {
        if (g_hurry) {
            char s[120], more[56] = "";
            if (g_left) std::snprintf(more, sizeof more, ", %u times no memory for values", g_left.load());
            std::snprintf(s, sizeof s, "picture gone, %d pauses left out%s", g_steps, more); say(s);
        }
        g_opening = g_hurry = false;
        return;
    }
    if (g_opening && shorten()) { g_opening = false; g_hurry = true; g_steps = 0; say(g_by_them ? "camera flight left out by the launcher" : "camera flight left out"); g_by_them = false; }
    if (g_hurry && g_waits && g_steps < 2) hurry();
}
} // namespace

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info)
{
    const vise::Host api(host);
    if (const auto st = api.check(); st != VISE_OK) return st;
    if (!api.has_hooks()) return VISE_ERR_NOT_SUPPORTED;
    if (const auto st = vise::fill_info(info, "faster-startup", "1.2.5", "Zlizz3R"); st != VISE_OK) return st;
    vise_target_image_info_v1 im{};
    im.size = sizeof im;
    if (const auto st = host->target_image(host->ctx, &im); st != VISE_OK) return st;
    if (std::string_view(im.build.data, static_cast<std::size_t>(im.build.len)) != "1.0.2.1") return VISE_ERR_NOT_SUPPORTED;
    g_base = im.base_address;
    g_host = api;
    wchar_t ini[600]{}; // faster-startup.ini, beside this file
    HMODULE me = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<const wchar_t*>(&say), &me);
    GetModuleFileNameW(me, ini, 599);
    if (wchar_t* dot = wcsrchr(ini, L'.')) wcscpy_s(dot, static_cast<std::size_t>(ini + 600 - dot), L".ini");
    const auto on = [&](const wchar_t* k, int d) { return GetPrivateProfileIntW(L"faster-startup", k, d, ini) != 0; };
    if (on(L"step_aside", 0))
        if (const char* w = their_own::at_work()) {
            char s[220]; std::snprintf(s, sizeof s, "this launcher has a faster startup of its own and it is on, so this mod does nothing (step_aside=1 in faster-startup.ini; %s_FAST_STARTUP=0 turns the other one off)", w); say(s);
            return VISE_OK;
        }
    g_check = on(L"verify", 0);
    // 4 first: the game starts reading soon
    g_same = reinterpret_cast<Same>(GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "CompareObjectHandles"));
    if (on(L"shaders_from_memory", 1) && g_same && !is(kReads, kReadsStart)) say("the game's way to its files is another one, shaders.rpf is read as always");
    else if (on(L"shaders_from_memory", 1) && g_same) {
        g_read = reinterpret_cast<Read>(*reinterpret_cast<void**>(g_base + kReadFile));
        if (g_read) take_slot(kReadFile, reinterpret_cast<void*>(&on_read));
    }
    if (on(L"skip_intro_film", 1) && std::memcmp(reinterpret_cast<const void*>(g_base + kSetNoFilm), kSetNoFilmStart, sizeof kSetNoFilmStart) == 0) {
        auto* const mark = reinterpret_cast<std::uint8_t*>(g_base + kNoFilm);
        if (!*mark) { *mark = 1; say("the film with the logos is left out"); }
    }
    if (on(L"short_naps", 1) && !is(kSleeps, kSleepsStart)) say("the game's way to sleep is another one, its naps stay");
    else if (on(L"short_naps", 1)) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        g_blink = static_cast<std::uint64_t>(f.QuadPart) / 40000;
        g_nap = reinterpret_cast<Nap>(*reinterpret_cast<void**>(g_base + kSleep));
        if (g_nap) take_slot(kSleep, reinterpret_cast<void*>(&on_nap));
    }
    if (on(L"skip_account_screen", 1) && std::memcmp(reinterpret_cast<const void*>(g_base + kPlayer), kPlayerStart, sizeof kPlayerStart) == 0) {
        g_player = reinterpret_cast<Player*>(g_base + kPlayer);
        if (api.register_hook(kUpdate, &on_update, &g_update, &g_update_hook, kUpdateStart) == VISE_OK) { if (on(L"send_f24", 1)) if (HANDLE t = CreateThread(nullptr, 0, &hello, nullptr, 0, nullptr)) CloseHandle(t); }
        else say("the account screen stays");
        g_no_lost = on(L"skip_controller_message", 1) && std::memcmp(reinterpret_cast<const void*>(g_base + kLost), kLostStart, sizeof kLostStart) == 0;
        if (g_no_lost && (std::memcmp(reinterpret_cast<const void*>(g_base + kTouched), kTouchedStart, sizeof kTouchedStart) != 0 || api.register_hook(kWhichMessage, &on_which_message, &g_which_message, &g_which_message_hook, kWhichMessageStart) != VISE_OK)) say("the message about the controller may still come");
        g_sticks = on(L"first_stick_counts", 1) && std::memcmp(reinterpret_cast<const void*>(g_base + kNext), kNextStart, sizeof kNextStart) == 0;
        g_free_sticks = on(L"first_stick_counts", 1) && std::memcmp(reinterpret_cast<const void*>(g_base + kSomeone), kSomeoneStart, sizeof kSomeoneStart) == 0 && std::memcmp(reinterpret_cast<const void*>(g_base + kReading), kReadingStart, sizeof kReadingStart) == 0
            && std::memcmp(reinterpret_cast<const void*>(g_base + kInput), kInputStart, sizeof kInputStart) == 0 && std::memcmp(reinterpret_cast<const void*>(g_base + kCopy), kCopyStart, sizeof kCopyStart) == 0;
        if (api.register_hook(kReady, &on_ready, &g_ready, &g_ready_hook, kReadyStart) != VISE_OK) say("waiting for a device as always");
    }
    g_hand_over_on = api.register_hook(kHandOver, &on_hand_over, &g_hand_over, &g_hand_over_hook, kHandOverStart) == VISE_OK;
    if (!g_hand_over_on) say("the loading picture is drawn as always");
    g_search_on = on(L"quick_search", 1) && api.register_hook(kSearch, &on_search, &g_search, &g_search_hook, kSearchStart) == VISE_OK;
    if (is(kLoading, kLoadingStart)) g_ask_loading = reinterpret_cast<Yes*>(g_base + kLoading);
    g_waits = on(L"skip_waits", 1);
    if (on(L"skip_camera_flight", 1) && (!g_ask_loading || api.register_hook(kScenes, &on_scenes, &g_scenes, &g_scenes_hook, kScenesStart) != VISE_OK || api.register_hook(kCreate, &on_create, &g_create, &g_create_hook, kCreateStart) != VISE_OK)) say("the camera flight stays");
    say("ready");
    vise_handle_t tick{};
    return api.register_tick(&on_tick, nullptr, &tick);
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1*)
{
    g_stop = true; g_free_sticks = false; g_sticks = false; g_passed = true; g_playing = true; g_opening = g_hurry = false;
    if (g_read) give_back(kReadFile, reinterpret_cast<const void*>(&on_read), reinterpret_cast<void*>(g_read)); // the game calls Windows by itself again
    if (g_nap) give_back(kSleep, reinterpret_cast<const void*>(&on_nap), reinterpret_cast<void*>(g_nap));
    let_go();
}
