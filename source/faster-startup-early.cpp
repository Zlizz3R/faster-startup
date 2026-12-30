// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Faster Startup, the early part. It lies in the launcher's folder "mods", because those are loaded before anything else, and it does six
// things, each with its own switch in plugins\faster-startup.ini:
//  1. nvidia_profiles_once: while DLSS, frame generation and Reflex are set up, NVIDIA's files read the driver's whole profile
//     database, thousands of games, 21 times one after the other, 0.1 to 0.3 seconds each, only to look up a few settings. Here
//     it is read once and shared: whoever of them opens it gets the one that is open already. They still ask the driver itself,
//     and get its answers. VODKA's own access is left alone, and after the start everybody opens it for himself again.
//  2. fast_thread_list: to put in a hook, VISE looks through the threads of every program on the PC, about 80 times, only to
//     find the ones of the game. Windows can list those directly.
//  3. remember_memory_checks: ExtendedShops, if you have it, asks Windows before every single look into the game's memory
//     whether the address is good, hundreds of thousands of times. For the same stretch of memory the answer is remembered for
//     a hundredth of a second.
//     (It also reads the game's memory through ReadProcessMemory. Simply looking there is not the same: VODKA watches some
//     pages and fetches them from the graphics card first when somebody does, and the start took four seconds longer.)
//     larp-more-better asks the same twice about each of the 24,000 pages of the game's code while it starts, which takes six seconds.
//     There Windows is asked once for a whole stretch (see on_vq_code).
//  4. keep_shaders_in_memory: once the pipelines are made, VODKA reads almost 10,000 shader files once more to be sure that it
//     may let them go and win back 340 MB. With 24 GB of memory and more this sets VODKA's own switch LARP_SHED_DXIL=0, unless you have set it yourself.
//  5. driver_cache_on_the_side: VODKA has the driver open its shader cache before the first picture and waits for it. This sets
//     VODKA's own switch LARP_DRIVER_CACHE_WARM=0, and the other part has it opened while the world is loading.
//  6. cores_for_the_game: while 24 threads make pipelines on every core there is, the game itself has to share. Here four cores
//     (of those VODKA has given the game) are kept free of them until the start is over. Only with 12 cores or more.
// Nothing is written to disk. If anything is not as expected, everything stays as it was.
// The same file lies in "mods" twice, as xinput1_1.dll and as faster-startup-early.dll. Many launchers load a mod with a name of its own
// only after NVIDIA's files have read everything, but those with the name of a system file first (no program of today asks for that
// one). Whichever is loaded first does the work.
// 4 and 5 are left out on larp-more-better: it keeps its shaders by itself, from 24 GB of memory on, and opens the cache on the side.
// 1.2.0 had the same file as winmm.dll beside tequila.exe, handing each of its functions on to Windows' own (winmm-functions.asm). It is
// no longer part of the mod; where one still lies, the two leave everything to it.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <intrin.h>
#include <tlhelp32.h>
#include <psapi.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <vector>

#include "their-own.h"

#pragma intrinsic(_ReturnAddress)

namespace {
constexpr DWORD kStartMs = 90000; // so long the start may take on a slow PC; the other part ends it as soon as you can play
ULONGLONG g_began = 0;
std::atomic<bool> g_over{false}; // the other part says so once you can play
bool g_working = false;          // the same file lies in "mods" twice; this one does the work
bool g_vodka = false;            // everything but larp-more-better, which has 4 and 5 itself
bool starting() { return !g_over && GetTickCount64() - g_began < kStartMs; }

// ---- where a module's functions are found -----------------------------------------------------------------------------------

std::uint8_t* image(HMODULE m) { return reinterpret_cast<std::uint8_t*>(m); }
IMAGE_NT_HEADERS64* head(HMODULE m) { return reinterpret_cast<IMAGE_NT_HEADERS64*>(image(m) + reinterpret_cast<IMAGE_DOS_HEADER*>(m)->e_lfanew); }
// Whoever asks for this function from now on gets ours; -> the real one. The table holds distances of 32 bits, so a small jump is
// put close behind the module.
void* replace_export(HMODULE m, const char* name, void* ours)
{
    auto* const b = image(m);
    const auto dir = head(m)->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    if (!dir.VirtualAddress) return nullptr;
    auto* const e = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(b + dir.VirtualAddress);
    auto* const names = reinterpret_cast<DWORD*>(b + e->AddressOfNames);
    auto* const order = reinterpret_cast<WORD*>(b + e->AddressOfNameOrdinals);
    auto* const where = reinterpret_cast<DWORD*>(b + e->AddressOfFunctions);
    for (DWORD i = 0; i < e->NumberOfNames; ++i) {
        if (std::strcmp(reinterpret_cast<const char*>(b + names[i]), name) != 0) continue;
        DWORD* const slot = &where[order[i]];
        if (*slot >= dir.VirtualAddress && *slot < dir.VirtualAddress + dir.Size) return nullptr; // it only points to another module
        std::uint8_t* jump = nullptr;
        const auto base = reinterpret_cast<std::uint64_t>(b);
        for (std::uint64_t a = (base + head(m)->OptionalHeader.SizeOfImage + 0xFFFF) & ~0xFFFFull; !jump && a < base + 0xF0000000ull; a += 0x10000)
            jump = static_cast<std::uint8_t*>(VirtualAlloc(reinterpret_cast<void*>(a), 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        if (!jump) return nullptr;
        jump[0] = 0x48; jump[1] = 0xB8; std::memcpy(jump + 2, &ours, 8); jump[10] = 0xFF; jump[11] = 0xE0; // mov rax, ours; jmp rax
        DWORD old = 0;
        if (!VirtualProtect(jump, 0x1000, PAGE_EXECUTE_READ, &old)) return nullptr;
        void* const real = b + *slot;
        if (!VirtualProtect(slot, 4, PAGE_READWRITE, &old)) return nullptr;
        *slot = static_cast<DWORD>(jump - b);
        VirtualProtect(slot, 4, old, &old);
        return real;
    }
    return nullptr;
}
// The same for a module that has looked it up already; -> in how many places.
int replace_import(HMODULE m, const void* real, void* ours)
{
    int done = 0;
    __try {
        auto* const b = image(m);
        const auto dir = head(m)->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        if (!dir.VirtualAddress) return 0;
        for (auto* d = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(b + dir.VirtualAddress); d->Name; ++d)
            for (auto* t = reinterpret_cast<void**>(b + d->FirstThunk); *t; ++t) {
                if (*t != real) continue;
                DWORD old = 0;
                if (!VirtualProtect(t, 8, PAGE_READWRITE, &old)) return done;
                InterlockedExchangePointer(t, ours);
                VirtualProtect(t, 8, old, &old);
                ++done;
            }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return done;
}

// ---- 1. NVIDIA's profiles ---------------------------------------------------------------------------------------------------

using Query = void*(std::uint32_t);
using Create = int(void**);
using Session = int(void*);
constexpr std::uint32_t kCreate = 0x0694D52E, kDestroy = 0xDAD9CFF8, kLoad = 0x375DBD6B; // NvAPI_DRS_...
Query* g_query = nullptr;
std::atomic<Create*> g_create{nullptr};
std::atomic<Session*> g_destroy{nullptr}, g_load{nullptr};
SRWLOCK g_lock = SRWLOCK_INIT;
void* g_shared = nullptr;                 // the one that is open
bool g_loaded = false;
int g_users = 0, g_saved = 0;

// Only NVIDIA's own files, which just read: Streamline (sl.*), NGX (_nvngx, nvngx_*) and its downloaded models (*.bin).
bool shares(void* caller)
{
    HMODULE m = nullptr;
    wchar_t p[MAX_PATH]{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<wchar_t*>(caller), &m) || !GetModuleFileNameW(m, p, MAX_PATH - 1)) return false;
    const wchar_t* n = wcsrchr(p, L'\\');
    n = n ? n + 1 : p;
    const std::size_t l = wcslen(n);
    return _wcsnicmp(n, L"sl.", 3) == 0 || _wcsnicmp(n, L"_nvngx", 6) == 0 || _wcsnicmp(n, L"nvngx_", 6) == 0 || l > 4 && _wcsicmp(n + l - 4, L".bin") == 0;
}
int on_create(void** out)
{
    if (!out || !starting() || !shares(_ReturnAddress())) return g_create.load()(out);
    AcquireSRWLockExclusive(&g_lock);
    int r = 0;
    if (!g_shared) r = g_create.load()(&g_shared);
    if (r == 0) { *out = g_shared; ++g_users; } else g_shared = nullptr;
    ReleaseSRWLockExclusive(&g_lock);
    return r;
}
int on_load(void* s)
{
    AcquireSRWLockExclusive(&g_lock);
    int r = 0;
    if (s && s == g_shared && g_loaded) ++g_saved;
    else {
        r = g_load.load()(s);
        if (s && s == g_shared) g_loaded = r == 0;
    }
    ReleaseSRWLockExclusive(&g_lock);
    return r;
}
int on_destroy(void* s)
{
    AcquireSRWLockExclusive(&g_lock);
    int r = 0;
    if (s && s == g_shared) {
        if (g_users > 0) --g_users;
        if (g_users == 0 && !starting()) { r = g_destroy.load()(s); g_shared = nullptr; g_loaded = false; }
    } else r = g_destroy.load()(s);
    ReleaseSRWLockExclusive(&g_lock);
    return r;
}
void* on_query(std::uint32_t id)
{
    void* const p = g_query(id);
    if (!p) return p;
    if (id == kCreate) { g_create = reinterpret_cast<Create*>(p); return reinterpret_cast<void*>(&on_create); }
    if (id == kLoad) { g_load = reinterpret_cast<Session*>(p); return reinterpret_cast<void*>(&on_load); }
    if (id == kDestroy) { g_destroy = reinterpret_cast<Session*>(p); return reinterpret_cast<void*>(&on_destroy); }
    return p;
}

// ---- 2. the list of threads -------------------------------------------------------------------------------------------------

using NextThread = LONG(NTAPI*)(HANDLE, HANDLE, ACCESS_MASK, ULONG, ULONG, HANDLE*);
NextThread g_next = nullptr;
decltype(&CreateToolhelp32Snapshot) g_snapshot = nullptr;
decltype(&Thread32First) g_first32 = nullptr;
decltype(&Thread32Next) g_next32 = nullptr;
constexpr std::size_t kThreads = 8192;
struct List { std::atomic<DWORD> whose{0}; HANDLE of = nullptr; std::size_t many = 0, at = 0; DWORD ids[kThreads]; };
// VISE stops all other threads while it puts in a hook, and asks for them again then. One of them may hold the lock of the heap, so nothing here
// may ask for memory, not even the first time a thread comes: this can go in between two questions of VISE's (up to 1.2.4 the game froze then,
// before its window was there; seen once, with six cores). So the room is part of this file, and whoever looks through a list does so on one thread.
List g_lists[8];
List* list_of_mine(bool take)
{
    const DWORD me = GetCurrentThreadId();
    for (auto& l : g_lists) if (l.whose == me) return &l;
    if (take) for (auto& l : g_lists) { DWORD nobody = 0; if (l.whose.compare_exchange_strong(nobody, me)) return &l; }
    return nullptr;
}
HANDLE WINAPI on_snapshot(DWORD flags, DWORD pid)
{
    const bool ours = flags == TH32CS_SNAPTHREAD && starting();
    List* const l = list_of_mine(ours);
    if (l) l->of = nullptr; // Windows gives the numbers of closed handles out again: an old list must not be taken for a new one
    if (!ours || !l) return g_snapshot(flags, pid);
    const HANDLE h = CreateEventW(nullptr, TRUE, FALSE, nullptr); // something to hold and to close
    if (!h) return g_snapshot(flags, pid);
    l->many = l->at = 0;
    HANDLE t = nullptr, n = nullptr;
    bool full = false;
    for (; !full && g_next(GetCurrentProcess(), t, THREAD_QUERY_LIMITED_INFORMATION, 0, 0, &n) >= 0; t = n) {
        if (t) CloseHandle(t);
        full = l->many == kThreads;
        if (const DWORD id = full ? 0 : GetThreadId(n)) l->ids[l->many++] = id;
    }
    if (t) CloseHandle(t); // the last one
    if (full) { CloseHandle(h); return g_snapshot(flags, pid); }
    l->of = h;
    return h;
}
BOOL give(List& l, LPTHREADENTRY32 e)
{
    if (!e || e->dwSize < sizeof(THREADENTRY32) || l.at >= l.many) { SetLastError(ERROR_NO_MORE_FILES); return FALSE; }
    e->cntUsage = 0; e->th32ThreadID = l.ids[l.at++]; e->th32OwnerProcessID = GetCurrentProcessId(); e->tpBasePri = 8; e->tpDeltaPri = 0; e->dwFlags = 0;
    return TRUE;
}
BOOL WINAPI on_first(HANDLE h, LPTHREADENTRY32 e) { List* const l = h ? list_of_mine(false) : nullptr; if (l && h == l->of) { l->at = 0; return give(*l, e); } return g_first32(h, e); }
BOOL WINAPI on_next(HANDLE h, LPTHREADENTRY32 e) { List* const l = h ? list_of_mine(false) : nullptr; return l && h == l->of ? give(*l, e) : g_next32(h, e); }

// ---- 3. is this address good? -----------------------------------------------------------------------------------------------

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

// ---- 6. cores for the game --------------------------------------------------------------------------------------------------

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

DWORD WINAPI work(void* self)
{
    wchar_t ini[600]{};
    GetModuleFileNameW(nullptr, ini, 500);
    if (wchar_t* p = wcsrchr(ini, L'\\')) wcscpy_s(p, 90, L"\\plugins\\faster-startup.ini");
    if (GetFileAttributesW(ini) == INVALID_FILE_ATTRIBUTES) { // Tequila's Native engine runs in a folder of its own: then beside "mods", where this file lies
        GetModuleFileNameW(static_cast<HMODULE>(self), ini, 500);
        for (int i = 0; i < 2; ++i) if (wchar_t* p = wcsrchr(ini, L'\\')) *p = 0;
        wcscat_s(ini, L"\\plugins\\faster-startup.ini");
    }
    const auto on = [&](const wchar_t* k) { return GetPrivateProfileIntW(L"faster-startup", k, 1, ini) != 0; };
    if (GetPrivateProfileIntW(L"faster-startup", L"step_aside", 0, ini) && their_own::at_work()) return 0; // the launcher does it itself
    if (on(L"remember_memory_checks")) { // first of all, the asking begins at once
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        g_hundredth = static_cast<std::uint64_t>(f.QuadPart) / 100;
        const HMODULE k = GetModuleHandleW(L"kernel32.dll");
        g_vq = reinterpret_cast<decltype(g_vq)>(GetProcAddress(k, "VirtualQuery"));
        g_vp = reinterpret_cast<decltype(g_vp)>(GetProcAddress(k, "VirtualProtect"));
        if (const HMODULE m = GetModuleHandleW(L"larp_runtime.dll"); m && g_vq && g_vp) {
            const HMODULE game = GetModuleHandleW(nullptr);
            g_code = reinterpret_cast<std::uint64_t>(game); g_code_end = g_code + head(game)->OptionalHeader.SizeOfImage;
            if (replace_import(m, reinterpret_cast<const void*>(g_vp), reinterpret_cast<void*>(&on_vp)) > 0) // only if every change is noticed anything is remembered
                replace_import(m, reinterpret_cast<const void*>(g_vq), reinterpret_cast<void*>(&on_vq_code));
        }
    }
    g_next = reinterpret_cast<NextThread>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtGetNextThread"));
    if (on(L"fast_thread_list") && g_next) {
        const HMODULE k = GetModuleHandleW(L"kernel32.dll");
        g_snapshot = reinterpret_cast<decltype(g_snapshot)>(GetProcAddress(k, "CreateToolhelp32Snapshot"));
        g_first32 = reinterpret_cast<decltype(g_first32)>(GetProcAddress(k, "Thread32First"));
        g_next32 = reinterpret_cast<decltype(g_next32)>(GetProcAddress(k, "Thread32Next"));
        if (g_snapshot && g_first32 && g_next32) {
            replace_export(k, "Thread32First", reinterpret_cast<void*>(&on_first)); // first the readers, then who makes the list
            replace_export(k, "Thread32Next", reinterpret_cast<void*>(&on_next));
            replace_export(k, "CreateToolhelp32Snapshot", reinterpret_cast<void*>(&on_snapshot));
            HMODULE m[1024]; DWORD need = 0;
            HMODULE me = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<const wchar_t*>(&work), &me);
            if (EnumProcessModules(GetCurrentProcess(), m, sizeof m, &need))
                for (DWORD i = 0; i < need / sizeof(HMODULE) && i < 1024; ++i) {
                    if (m[i] == me) continue;
                    replace_import(m[i], reinterpret_cast<const void*>(g_first32), reinterpret_cast<void*>(&on_first));
                    replace_import(m[i], reinterpret_cast<const void*>(g_next32), reinterpret_cast<void*>(&on_next));
                    replace_import(m[i], reinterpret_cast<const void*>(g_snapshot), reinterpret_cast<void*>(&on_snapshot));
                }
        }
    }
    MEMORYSTATUSEX ram{}; // the shaders stay in memory as long as the game runs, 340 MB: only where there is plenty, as larp-more-better does it
    ram.dwLength = sizeof ram;
    const bool plenty = GlobalMemoryStatusEx(&ram) && ram.ullTotalPhys >= 23ull << 30;
    if (g_vodka && plenty && on(L"keep_shaders_in_memory") && GetEnvironmentVariableW(L"LARP_SHED_DXIL", nullptr, 0) == 0) SetEnvironmentVariableW(L"LARP_SHED_DXIL", L"0");
    if (g_vodka && on(L"driver_cache_on_the_side") && GetEnvironmentVariableW(L"LARP_DRIVER_CACHE_WARM", nullptr, 0) == 0 && LoadLibraryW(L"nvapi64.dll")) {
        SetEnvironmentVariableW(L"LARP_DRIVER_CACHE_WARM", L"0");
        SetEnvironmentVariableW(L"FASTER_STARTUP_OPEN_CACHE", L"1"); // for the other part
    }
    if (on(L"cores_for_the_game"))
        if (HANDLE t = CreateThread(nullptr, 0, &cores, nullptr, 0, nullptr)) CloseHandle(t);
    if (on(L"nvidia_profiles_once"))
        if (const HMODULE n = LoadLibraryW(L"nvapi64.dll")) { // no NVIDIA card: nothing to do
            g_query = reinterpret_cast<Query*>(GetProcAddress(n, "nvapi_QueryInterface"));
            if (g_query) replace_export(n, "nvapi_QueryInterface", reinterpret_cast<void*>(&on_query));
        }
    if (g_vq)
        for (int i = 0; i < 800; ++i, Sleep(10)) // it is loaded a second or two later, if at all
            if (const HMODULE m = GetModuleHandleW(L"ExtendedShops.asi")) { 
                replace_import(m, reinterpret_cast<const void*>(g_vq), reinterpret_cast<void*>(&on_vq));
                break;
            }
    return 0;
}
} // namespace

#ifdef FASTER_STARTUP_WINMM
// ---- winmm.dll: each of its functions is Windows' own ------------------------------------------------------------------------
#include "winmm-functions.h"
extern "C" FARPROC winmm_functions[std::size(kWinmm)]{}; // where winmm-functions.asm jumps to
static INT_PTR WINAPI not_there() { return 0; }          // a function an older Windows does not have
static bool hand_on()
{
    wchar_t p[MAX_PATH]{};
    const UINT n = GetSystemDirectoryW(p, MAX_PATH - 12);
    if (n == 0 || n > MAX_PATH - 12) return false;
    wcscpy_s(p + n, MAX_PATH - n, L"\\winmm.dll");
    const HMODULE real = LoadLibraryW(p);
    if (!real) return false;
    for (std::size_t i = 0; i < std::size(kWinmm); ++i) {
        winmm_functions[i] = GetProcAddress(real, kWinmm[i]);
        if (!winmm_functions[i]) winmm_functions[i] = reinterpret_cast<FARPROC>(&not_there);
    }
    return true;
}
#endif

// For the other part, which has a log: how often the database did not have to be read again.
extern "C" __declspec(dllexport) int faster_startup_saved() { return g_saved; }
// It says when the start is over.
extern "C" __declspec(dllexport) void faster_startup_over() { g_over = true; }
// Is this the one of the two files that does the work?
extern "C" __declspec(dllexport) int faster_startup_working() { return g_working; }

BOOL WINAPI DllMain(HINSTANCE me, DWORD why, LPVOID)
{
    if (why != DLL_PROCESS_ATTACH) return TRUE;
#ifdef FASTER_STARTUP_WINMM
    if (!hand_on()) return FALSE;
#endif
    g_began = GetTickCount64();
    wchar_t p[MAX_PATH]{};
    GetModuleFileNameW(nullptr, p, MAX_PATH - 1);
    wchar_t* const n = wcsrchr(p, L'\\');
    if (!n) return TRUE; // only inside the game
    const bool larp = _wcsicmp(n + 1, L"larp.exe") == 0 || _wcsicmp(n + 1, L"larp-znver5.exe") == 0 || GetModuleHandleW(L"larp_runtime.dll");
#ifdef FASTER_STARTUP_WINMM
    if (_wcsicmp(n + 1, L"vodka.exe") == 0 || larp) return TRUE; // they have theirs in "mods"
    _wcslwr_s(n, MAX_PATH - (n - p));
    for (const wchar_t* w : {L"launcher", L"setup", L"install", L"updat", L"helper", L"crash"}) if (wcsstr(n, w)) return TRUE;
    wcscpy_s(n, MAX_PATH - (n - p), L"\\plugins\\faster-startup.asi");
    if (GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES) return TRUE; // not a folder of ours
    g_vodka = true;
#else
    {
        _wcslwr_s(n, MAX_PATH - (n - p));
        for (const wchar_t* w : {L"launcher", L"setup", L"install", L"updat", L"helper", L"crash"}) if (wcsstr(n, w)) return TRUE; // not the game
        wcscpy_s(n, MAX_PATH - (n - p), L"\\winmm.dll");
        if (const HMODULE old = GetModuleHandleW(p); old && GetProcAddress(old, "faster_startup_over")) return TRUE; // the one of 1.2.0 is at work
    }
    wchar_t once[64]; // the first of the two
    swprintf_s(once, L"Local\\faster-startup-early-%lu", GetCurrentProcessId());
    const HANDLE mark = CreateMutexW(nullptr, FALSE, once); // stays open as long as the game runs
    if (!mark || GetLastError() == ERROR_ALREADY_EXISTS) return TRUE;
    g_vodka = !larp;
#endif
    if (HANDLE t = CreateThread(nullptr, 0, &work, me, 0, nullptr)) { CloseHandle(t); g_working = true; }
    return TRUE;
}
