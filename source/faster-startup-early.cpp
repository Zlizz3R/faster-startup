// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Faster Startup, the early part. It lies in the launcher's folder "mods", because those are loaded before anything else, and it does six
// things, each with its own switch in plugins\faster-startup.ini:
//  1. parts/nvidia-profiles.h
//  2. parts/thread-list.h
//  3. parts/memory-questions.h
//  4. keep_shaders_in_memory: once the pipelines are made, VODKA reads almost 10,000 shader files once more to be sure that it
//     may let them go and win back 340 MB. With 24 GB of memory and more this sets VODKA's own switch LARP_SHED_DXIL=0, unless you have set it yourself.
//  5. driver_cache_on_the_side: VODKA has the driver open its shader cache before the first picture and waits for it. This sets
//     VODKA's own switch LARP_DRIVER_CACHE_WARM=0, and the other part has it opened while the world is loading.
//  6. parts/cores-for-the-game.h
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

#include "parts/nvidia-profiles.h"
#include "parts/thread-list.h"
#include "parts/memory-questions.h"
#include "parts/cores-for-the-game.h"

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
