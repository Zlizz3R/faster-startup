// SPDX-License-Identifier: MIT, Copyright (c) 2026 Zlizz3R
// Part of Faster Startup, in its namespace: faster-startup-early.cpp includes this. Switch: fast_thread_list
//
// To put in a hook, VISE looks through the threads of every program on the PC, about 80 times, only to find the ones
// of the game. Windows can list those directly.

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
