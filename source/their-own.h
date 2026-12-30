// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Has this launcher a faster startup of its own, and is it on? With step_aside=1 in faster-startup.ini both parts of this mod then do nothing. Tequila's Native engine has one since 0.8.2, made after version 1.2.0 of this mod. It is known by the name of the switch
// that turns it off, LARP_FAST_STARTUP: a program that knows this switch has the text in it, and nobody else has. Other launchers may do
// the same one day, and most have a word of their own before such names.
// step_aside=0, as it comes: this mod works all the same; Tequila's then finds its places taken and stays out. Its own does not leave out the
// camera flight yet (1.0.0), so with it alone a start takes much longer.
#pragma once
#include <windows.h>
#include <psapi.h>
#include <cstdint>
#include <cstring>
#include <cwchar>

namespace their_own {
inline const char* prefix_before(const char* at, const char* begin)
{
    for (const char* w : {"LARP", "TEQUILA", "VODKA", "SUSPECT", "BOGDY", "VICTORY", "DARNER"}) {
        const std::size_t n = std::strlen(w);
        if (static_cast<std::size_t>(at - begin) >= n && std::memcmp(at - n, w, n) == 0) return w;
    }
    return nullptr;
}
// In what a program only reads. Nothing but plain pointers in here, for __try.
inline const char* find(const char* p, std::size_t n)
{
    static constexpr char kName[] = "_FAST_STARTUP";
    constexpr std::size_t len = sizeof kName - 1;
    __try {
        const char *const begin = p, *const end = p + n;
        while (static_cast<std::size_t>(end - p) >= len) {
            p = static_cast<const char*>(std::memchr(p, '_', static_cast<std::size_t>(end - p) - len + 1));
            if (!p) return nullptr;
            if (std::memcmp(p, kName, len) == 0) if (const char* w = prefix_before(p, begin)) return w;
            ++p;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return nullptr;
}
inline bool switched_off(const char* prefix) // the words Tequila takes; not set at all is on
{
    char name[40], v[16]{};
    strcpy_s(name, prefix); strcat_s(name, "_FAST_STARTUP");
    SetLastError(0);
    const DWORD n = GetEnvironmentVariableA(name, v, sizeof v);
    if (n == 0) return GetLastError() != ERROR_ENVVAR_NOT_FOUND; // empty is off, too
    if (n >= sizeof v) return false;
    char* s = v;
    while (*s == ' ' || *s == '\t') ++s;
    for (std::size_t k = std::strlen(s); k && (s[k - 1] == ' ' || s[k - 1] == '\t'); --k) s[k - 1] = 0;
    for (const char* w : {"", "0", "off", "false", "no"}) if (_stricmp(s, w) == 0) return true;
    return false;
}
// In one file of the launcher. It may be taken away while we look, so nothing but plain pointers in here, for __try.
inline const char* look_in(HMODULE m)
{
    __try {
        const auto* const b = reinterpret_cast<const std::uint8_t*>(m);
        const auto* const h = reinterpret_cast<const IMAGE_NT_HEADERS64*>(b + reinterpret_cast<const IMAGE_DOS_HEADER*>(b)->e_lfanew);
        if (h->Signature != IMAGE_NT_SIGNATURE || h->OptionalHeader.SizeOfImage > 200u << 20) return nullptr; // the game itself
        const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(h);
        for (WORD k = 0; k < h->FileHeader.NumberOfSections; ++k, ++s) {
            if (std::memcmp(s->Name, ".rdata", 7) != 0) continue;
            if (const char* w = find(reinterpret_cast<const char*>(b + s->VirtualAddress), s->Misc.VirtualSize); w && !switched_off(w)) return w;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return nullptr;
}
// -> the word before the switch, or nullptr. Looks through the launcher's own files only: those in the folder of its program and below, but no mods.
inline const char* at_work()
{
    wchar_t dir[MAX_PATH]{}, p[MAX_PATH]{};
    GetModuleFileNameW(nullptr, dir, MAX_PATH - 1);
    wchar_t* const cut = wcsrchr(dir, L'\\');
    if (!cut) return nullptr;
    cut[1] = 0;
    const std::size_t n = wcslen(dir);
    static HMODULE m[1024];
    DWORD need = 0;
    if (!K32EnumProcessModules(GetCurrentProcess(), m, sizeof m, &need)) return nullptr;
    for (DWORD i = 0; i < need / sizeof(HMODULE) && i < 1024; ++i) {
        const DWORD l = GetModuleFileNameW(m[i], p, MAX_PATH - 1);
        if (l <= n || l >= MAX_PATH - 1 || _wcsnicmp(p, dir, n) != 0) continue;
        if (_wcsnicmp(p + n, L"mods\\", 5) == 0 || _wcsnicmp(p + n, L"plugins\\", 8) == 0 || _wcsnicmp(p + n, L"scripts\\", 8) == 0) continue; // Tequila has its engine in "native"
        if (const char* w = look_in(m[i])) return w;
    }
    return nullptr;
}
} // namespace their_own
