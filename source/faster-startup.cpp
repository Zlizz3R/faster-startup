// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Faster Startup: from "Play" to playing without waiting for things nobody needs. Nine parts, one file each in
// "parts", with what it is about, where it is in the game and its switch in faster-startup.ini, beside the plugin:
//  1. parts/account-screen.h
//  2. parts/camera-flight.h
//  3. parts/two-pauses.h
//  4. parts/shaders-from-memory.h
//  5. parts/short-naps.h
//  6. parts/quick-search.h
//  7. parts/loading-picture-values.h
//  8. parts/driver-cache.h
//  9. parts/logo-film.h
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

vise::Host g_host(nullptr);
std::uint64_t g_base = 0;
std::atomic<bool> g_stop{false};
void say(const char* t) { g_host.log(VISE_LOG_INFO, (std::string("[faster-startup] ") + t).c_str()); }
template <class T> T at(std::uint64_t rva) { return *reinterpret_cast<const T*>(g_base + rva); }
template <std::size_t N> bool is(std::uint64_t rva, const std::uint8_t (&bytes)[N]) { return std::memcmp(reinterpret_cast<const void*>(g_base + rva), bytes, N) == 0; }

// the order counts: later ones use what earlier ones have
#include "parts/account-screen.h"
#include "parts/logo-film.h"
#include "parts/camera-flight.h"
#include "parts/shaders-from-memory.h"
#include "parts/two-pauses.h"
#include "parts/short-naps.h"
#include "parts/quick-search.h"
#include "parts/loading-picture-values.h"
#include "parts/driver-cache.h"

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
