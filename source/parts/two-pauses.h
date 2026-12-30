// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: skip_waits
//
// The two pauses behind the loading picture. Once the surroundings are there the game still waits two seconds, first
// for the flight that is left out and then again for you. Both only look at one of the game's clocks, so it is put
// forward.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kLoadScene = 0x09DD7D40; // the surroundings being loaded: +0xD busy
constexpr std::uint64_t kClock = 0x0A943768;     // the clock the game's scripts wait by, in ms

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
