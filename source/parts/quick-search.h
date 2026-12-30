// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: quick_search
//
// For its list of 20,000 or so default settings the game looks through the whole list from the end for each new
// entry, half a second of one core. Here eight entries are looked at in one go; the answer is the same.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kSearch = 0x055B8B50;    // goes through a list from its end until a function says stop (list, function)
constexpr std::uint8_t kSearchStart[] = {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xCF};
constexpr std::uint64_t kSameName = 0x02EBF810;  // the function "is it the one of this name?"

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
