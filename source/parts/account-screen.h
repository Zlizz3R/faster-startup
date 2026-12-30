// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: skip_account_screen, send_f24, skip_controller_message, first_stick_counts
//
// The account screen. The game waits there for a button. This goes on for you, once per start, the way the button
// does it: as soon as the player is signed in, the screen gets the signal the button would give. Before that the game
// idles for almost two seconds until some device has said a word; it is told so at once. And it wants to have heard
// from the keyboard, or it stops later with "controller disconnected"; so it is sent F24, a key no keyboard has and
// nothing uses, and only while the game's window is in front. Where the launcher does not pass the keyboard on
// (another mod does that then) this is not enough: until the world is there, that message gets the answer it waits
// for. And in the world it would still stand there, until something is pressed; so it is left out until the first
// press. After that it comes as always, when a controller really is gone. A controller also belongs to nobody at
// first: the game gives it to the player when a button is pressed on it, and until then even its sticks do nothing.
// Whoever has passed the account screen with a button is playing with it already; here nobody has. So the first stick
// or trigger that is moved counts like a button, once.

// where things are in GTA VI 1.0.2.1, and how they begin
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
constexpr int kDevice = 0x50, kDevices = 5, kWord = 0x18, kWhich = 0x190; // a device: { asked at, ..., last word at }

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
