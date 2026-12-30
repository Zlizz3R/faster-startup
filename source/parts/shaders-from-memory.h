// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup.cpp includes this. Switch: shaders_from_memory
//
// The game reads shaders.rpf in 105,000 pieces of about 5 KB, one after the other, and waits for the disk every time.
// While the game starts, those pieces come from memory. Every other file, and that one later on, is read as always.

// where things are in GTA VI 1.0.2.1, and how they begin
constexpr std::uint64_t kReadFile = 0x06793970;  // the game's way to ReadFile
constexpr std::uint64_t kReads = 0x00F4368A;     // where it goes that way: call [kReadFile]
constexpr std::uint8_t kReadsStart[] = {0xFF, 0x15, 0xE0, 0x02, 0x85, 0x05};

using Read = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
using Same = BOOL(WINAPI*)(HANDLE, HANDLE);
Read g_read = nullptr;
Same g_same = nullptr;
SRWLOCK g_lock = SRWLOCK_INIT;          // shared: reading from the copy; exclusive: taking it away
const std::uint8_t* g_copy = nullptr;
std::uint64_t g_size = 0;
std::atomic<HANDLE> g_file{nullptr};    // the game's handle, and the same one kept by us, to know it again
HANDLE g_keep = nullptr;
std::atomic<HANDLE> g_others[64]{};     // looked at, some other file
std::atomic<std::uint32_t> g_served{0}, g_wrong{0};
bool g_check = false;                   // verify=1: read as always and compare
std::atomic<bool> g_over{false};        // the start is over

bool copy_out(void* to, std::uint64_t from, std::uint32_t n)
{
    __try { std::memcpy(to, g_copy + from, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; } // the disk failed: the game asks for itself then
}
bool equal(const void* a, std::uint64_t from, std::uint32_t n)
{
    __try { return std::memcmp(a, g_copy + from, n) == 0; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
DWORD WINAPI fetch(void*) // has Windows bring all of it into memory in one go
{
    const ULONGLONG t = GetTickCount64();
    WIN32_MEMORY_RANGE_ENTRY r{const_cast<std::uint8_t*>(g_copy), static_cast<SIZE_T>(g_size)};
    if (g_copy) PrefetchVirtualMemory(GetCurrentProcess(), 1, &r, 0);
    char s[96]; std::snprintf(s, sizeof s, "shaders.rpf is in memory, %llu MB in %llu ms", static_cast<unsigned long long>(g_size >> 20), static_cast<unsigned long long>(GetTickCount64() - t)); say(s);
    return 0;
}
bool map(const wchar_t* path)
{
    const HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    LARGE_INTEGER size{};
    if (f == INVALID_HANDLE_VALUE || !GetFileSizeEx(f, &size)) { say("shaders.rpf is read as always"); return false; }
    const HANDLE m = CreateFileMappingW(f, nullptr, PAGE_READONLY, 0, 0, nullptr);
    auto* const p = m ? static_cast<const std::uint8_t*>(MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0)) : nullptr;
    if (m) CloseHandle(m);
    CloseHandle(f);
    if (!p) { say("shaders.rpf is read as always"); return false; }
    AcquireSRWLockExclusive(&g_lock); g_size = static_cast<std::uint64_t>(size.QuadPart); g_copy = p; ReleaseSRWLockExclusive(&g_lock);
    if (HANDLE t = CreateThread(nullptr, 0, &fetch, nullptr, 0, nullptr)) CloseHandle(t);
    return true;
}
bool is_shaders(HANDLE h) // the first time it is seen it is mapped; the lock must not be held
{
    const HANDLE known = g_file.load(std::memory_order_acquire);
    if (known) return h == known && g_same(h, g_keep);
    const auto slot = (reinterpret_cast<std::uintptr_t>(h) >> 2) & 63;
    if (g_others[slot].load(std::memory_order_relaxed) == h) return false;
    wchar_t p[600]{};
    const DWORD l = GetFinalPathNameByHandleW(h, p, 599, 0);
    if (l < 12 || l >= 599 || _wcsicmp(p + l - 12, L"\\shaders.rpf") != 0) { g_others[slot].store(h, std::memory_order_relaxed); return false; }
    static std::atomic<bool> once{false};
    if (once.exchange(true) || !DuplicateHandle(GetCurrentProcess(), h, GetCurrentProcess(), &g_keep, 0, FALSE, DUPLICATE_SAME_ACCESS) || !map(p)) {
        g_others[slot].store(h, std::memory_order_relaxed); // it is read as always, and not looked at again each time
        return false;
    }
    g_file.store(h, std::memory_order_release);
    return true;
}
BOOL WINAPI on_read(HANDLE h, LPVOID b, DWORD n, LPDWORD got, LPOVERLAPPED o)
{
    if (o && !o->hEvent && got && n && n <= 0x100000 && !g_over && is_shaders(h) && TryAcquireSRWLockShared(&g_lock)) {
        const std::uint64_t from = static_cast<std::uint64_t>(o->OffsetHigh) << 32 | o->Offset;
        const bool ours = g_copy && from + n <= g_size;
        const bool done = ours && !g_check && copy_out(b, from, n);
        ReleaseSRWLockShared(&g_lock);
        if (done) { ++g_served; *got = n; o->Internal = 0; o->InternalHigh = n; return TRUE; }
        if (ours && g_check) { // verify=1: read as always and compare
            const BOOL r = g_read(h, b, n, got, o);
            AcquireSRWLockShared(&g_lock);
            if (r && g_copy) { ++g_served; if (!equal(b, from, *got)) ++g_wrong; }
            ReleaseSRWLockShared(&g_lock);
            return r;
        }
    }
    return g_read(h, b, n, got, o);
}
void let_go() // the start is over: give the memory back
{
    g_over = true;
    AcquireSRWLockExclusive(&g_lock); const auto* p = g_copy; g_copy = nullptr; ReleaseSRWLockExclusive(&g_lock);
    if (!p) return;
    UnmapViewOfFile(p);
    char s[120]; std::snprintf(s, sizeof s, "%u pieces of shaders.rpf came from memory%s", g_served.load(), g_check ? (g_wrong ? ", SOME DIFFERENT" : ", all the same") : ""); say(s);
}
