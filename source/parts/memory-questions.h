// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup-early.cpp includes this. Switch: remember_memory_checks
//
// ExtendedShops, if you have it, asks Windows before every single look into the game's memory whether the address is
// good, hundreds of thousands of times. For the same stretch of memory the answer is remembered for a hundredth of a
// second. (It also reads the game's memory through ReadProcessMemory. Simply looking there is not the same: VODKA
// watches some pages and fetches them from the graphics card first when somebody does, and the start took four
// seconds longer.) larp-more-better asks the same twice about each of the 24,000 pages of the game's code while it
// starts, which takes six seconds. There Windows is asked once for a whole stretch (see on_vq_code).

decltype(&VirtualQuery) g_vq = nullptr;
struct Stretch { std::uint64_t from = 0, to = 0, when = 0; MEMORY_BASIC_INFORMATION i{}; };
thread_local Stretch t_known[8];
thread_local unsigned t_turn = 0;
std::uint64_t g_hundredth = 0;
SIZE_T WINAPI on_vq(LPCVOID a, PMEMORY_BASIC_INFORMATION out, SIZE_T n)
{
    if (!out || n < sizeof *out || !starting()) return g_vq(a, out, n);
    const auto x = reinterpret_cast<std::uint64_t>(a);
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    const auto now = static_cast<std::uint64_t>(t.QuadPart);
    for (auto& s : t_known) {
        if (x < s.from || x >= s.to || now - s.when > g_hundredth) continue;
        *out = s.i; // Windows counts from the page that was asked for to the end of the stretch
        out->BaseAddress = reinterpret_cast<void*>(x & ~0xFFFull);
        out->RegionSize = s.to - (x & ~0xFFFull);
        return sizeof *out;
    }
    const SIZE_T r = g_vq(a, out, n);
    if (r >= sizeof *out) {
        auto& s = t_known[t_turn++ & 7];
        s.from = reinterpret_cast<std::uint64_t>(out->BaseAddress); s.to = s.from + out->RegionSize; s.when = now; s.i = *out;
    }
    return r;
}

// larp-more-better asks twice while it starts, for each of the game's 24,000 pages of code one after the other, whether it can be written to, and
// Windows counts from there to the end of the stretch every time: six seconds. Here Windows is asked once for a stretch, and the pages
// that follow in it get that answer, for a hundredth of a second at most and only until the launcher itself changes a protection.
decltype(&VirtualProtect) g_vp = nullptr;
std::uint64_t g_code = 0, g_code_end = 0;  // the game's program in memory
std::atomic<unsigned> g_changes{0};
struct Walk { std::uint64_t next = 0, to = 0, when = 0; unsigned changes = 0; MEMORY_BASIC_INFORMATION i{}; };
thread_local Walk t_walk;
BOOL WINAPI on_vp(LPVOID a, SIZE_T n, DWORD how, PDWORD old)
{
    ++g_changes;
    const BOOL r = g_vp(a, n, how, old);
    const DWORD e = GetLastError();
    ++g_changes;
    SetLastError(e);
    return r;
}
SIZE_T WINAPI on_vq_code(LPCVOID a, PMEMORY_BASIC_INFORMATION out, SIZE_T n)
{
    const auto x = reinterpret_cast<std::uint64_t>(a);
    if (x < g_code || x >= g_code_end || !out || n < sizeof *out || !starting()) return g_vq(a, out, n);
    auto& w = t_walk;
    const auto page = x & ~0xFFFull;
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    const auto now = static_cast<std::uint64_t>(t.QuadPart);
    if (page == w.next && page < w.to && now - w.when <= g_hundredth && w.changes == g_changes) {
        *out = w.i;
        out->BaseAddress = reinterpret_cast<void*>(page);
        out->RegionSize = w.to - page;
        w.next = page + 0x1000;
        return sizeof *out;
    }
    const unsigned before = g_changes;
    const SIZE_T r = g_vq(a, out, n);
    if (r >= sizeof *out) { w.i = *out; w.next = page + 0x1000; w.to = reinterpret_cast<std::uint64_t>(out->BaseAddress) + out->RegionSize; w.when = now; w.changes = before; }
    else w.next = 0;
    return r;
}
