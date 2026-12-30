// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: short_naps
//
// While it loads, the game's main thread checks about 1,400 times whether some small thing is ready, and sleeps for a
// millisecond before each look, which is one and a half in truth: two seconds and more in bed. Here it only blinks.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kSleep = 0x06793B98;     // the game's way to Sleep
constexpr std::uint64_t kSleeps = 0x0092ECA0;    // where it goes that way: jmp [kSleep], so whoever called this is the one who sleeps
constexpr std::uint8_t kSleepsStart[] = {0x48, 0xFF, 0x25, 0xF1, 0x4E, 0xE6, 0x05};
// Where the main thread only waits for files while it loads: the places right behind those calls. Not among them, and that is
// on purpose: 23CA9F9, 23CEF51, 23CF729, 21B70A5, 21B7220 and 21B7606. Those loops send a list of drawing work to the render
// thread each time round, and at a few thousand rounds the memory for it runs dry and the game stops (seen once in five starts).
constexpr std::uint32_t kLooks[] = {0x1E1011F, 0x1E1018F, 0x1E101D7, 0x1E10287, 0x1C82BA3, 0x1C82C00, 0x1DEF27D, 0x5761A6B};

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
