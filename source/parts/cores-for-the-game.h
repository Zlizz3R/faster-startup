// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup-early.cpp includes this. Switch: cores_for_the_game
//
// While 24 threads make pipelines on every core there is, the game itself has to share. Here four cores (of those
// VODKA has given the game) are kept free of them until the start is over. Only with 12 cores or more.

struct Cpu { DWORD id; BYTE number, core, kind; };
std::vector<Cpu> cpus()
{
    std::vector<Cpu> r;
    ULONG need = 0;
    GetSystemCpuSetInformation(nullptr, 0, &need, GetCurrentProcess(), 0);
    std::vector<std::uint8_t> b(need);
    if (!need || !GetSystemCpuSetInformation(reinterpret_cast<SYSTEM_CPU_SET_INFORMATION*>(b.data()), need, &need, GetCurrentProcess(), 0)) return r;
    for (ULONG o = 0; o + sizeof(SYSTEM_CPU_SET_INFORMATION) <= need;) {
        const auto* i = reinterpret_cast<const SYSTEM_CPU_SET_INFORMATION*>(b.data() + o);
        if (i->Type == CpuSetInformation) { if (i->CpuSet.Group != 0) return {}; r.push_back({i->CpuSet.Id, i->CpuSet.LogicalProcessorIndex, i->CpuSet.CoreIndex, i->CpuSet.EfficiencyClass}); }
        o += i->Size;
    }
    return r;
}
// Goes through our own threads; f gets a handle and the name.
template <class F> void each_thread(F f)
{
    if (!g_next) return;
    HANDLE t = nullptr, n = nullptr;
    for (; g_next(GetCurrentProcess(), t, THREAD_QUERY_LIMITED_INFORMATION | THREAD_SET_LIMITED_INFORMATION | THREAD_QUERY_INFORMATION, 0, 0, &n) >= 0; t = n) {
        if (t) CloseHandle(t);
        PWSTR name = nullptr;
        if (SUCCEEDED(GetThreadDescription(n, &name)) && name) { f(n, name); LocalFree(name); }
    }
    if (t) CloseHandle(t); // the last one
}
bool makes_pipelines(const wchar_t* n) { return wcsncmp(n, L"larp-pipelines", 14) == 0 || wcsncmp(n, L"D3D Background Thread", 21) == 0; }
void keep_cores_free()
{
    const auto all = cpus();
    std::vector<BYTE> cores;
    for (const auto& c : all) if (std::find(cores.begin(), cores.end(), c.core) == cores.end()) cores.push_back(c.core);
    if (cores.size() < 12) return; // too few to keep some free, so no thread is looked at either
    std::vector<ULONG> rest;
    std::vector<DWORD> done; // threads that have been told
    while (starting()) {
        if (rest.empty()) { // which are the game's own? VODKA puts its main thread on them
            KAFFINITY mine = 0;
            each_thread([&](HANDLE t, const wchar_t* n) { GROUP_AFFINITY a{}; if (wcscmp(n, L"title-main") == 0 && GetThreadGroupAffinity(t, &a)) mine = a.Mask; });
            if (mine) {
                std::vector<BYTE> own;
                for (const auto& c : all) if ((mine >> c.number & 1) && std::find(own.begin(), own.end(), c.core) == own.end()) own.push_back(c.core);
                if (own.size() < 6) return;
                own.resize(4);
                for (const auto& c : all) if (std::find(own.begin(), own.end(), c.core) == own.end()) rest.push_back(c.id);
            }
        } else
            each_thread([&](HANDLE t, const wchar_t* n) {
                const DWORD id = GetThreadId(t);
                if (makes_pipelines(n) && std::find(done.begin(), done.end(), id) == done.end() && SetThreadSelectedCpuSets(t, rest.data(), static_cast<ULONG>(rest.size()))) done.push_back(id);
            });
        Sleep(done.size() < 24 ? 40 : 200);
    }
    if (!done.empty()) each_thread([&](HANDLE t, const wchar_t* n) { if (makes_pipelines(n)) SetThreadSelectedCpuSets(t, nullptr, 0); }); // as it was
}
DWORD WINAPI cores(void*) { keep_cores_free(); return 0; }
