// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: none, it only keeps the game from stopping
//
// The loading picture is drawn by a thread of its own, and once in a while that wants to hand over some values before
// the game has made the memory for them, at which the game stops itself. The quicker the start, the likelier. As long
// as there is no such memory, there is nothing to hand over.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kHandOver = 0x04E310F0;  // hands the drawing thread's changed values to the graphics card
constexpr std::uint8_t kHandOverStart[] = {0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x70, 0x8B, 0x05};
constexpr std::uint64_t kRoom = 0x077AE264;      // how much memory there is for them in a picture, 0 until it is made
constexpr std::uint64_t kChanged = 0x08FCF880;   // bit 3: there is something to hand over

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
