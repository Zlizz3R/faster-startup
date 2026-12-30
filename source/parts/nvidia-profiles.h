// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup-early.cpp includes this. Switch: nvidia_profiles_once
//
// While DLSS, frame generation and Reflex are set up, NVIDIA's files read the driver's whole profile database,
// thousands of games, 21 times one after the other, 0.1 to 0.3 seconds each, only to look up a few settings. Here it
// is read once and shared: whoever of them opens it gets the one that is open already. They still ask the driver
// itself, and get its answers. VODKA's own access is left alone, and after the start everybody opens it for himself
// again.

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
