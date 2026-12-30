// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: skip_intro_film
//
// The film with the logos, 15 seconds. The game has a command for leaving it out, -skipToIIS, which most launchers
// give it. Where one does not (Darner), the mark that this command leaves in the game is set here.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kNoFilm = 0x074FC238;    // set by -skipToIIS
constexpr std::uint64_t kSetNoFilm = 0x0221627C; // where the game does that
constexpr std::uint8_t kSetNoFilmStart[] = {0xC6, 0x05, 0xB5, 0x5F, 0x2E, 0x05, 0x01};
