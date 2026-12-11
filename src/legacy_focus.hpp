#pragma once

#include <windows.h>

struct LegacyFocus
{
    bool active()
    {
        HWND window = GetForegroundWindow();
        DWORD pid = 0;
        if (window) {
            GetWindowThreadProcessId(window, &pid);
        }
        if (window != cached_window || pid != cached_pid) {
            cached_window = window;
            cached_pid = pid;
            cached_active = pid != 0 && is_csgo(pid);
        }
        return cached_active;
    }

private:
    static bool is_csgo(DWORD pid)
    {
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) {
            return false;
        }

        wchar_t path[32768];
        DWORD length = sizeof(path) / sizeof(path[0]);
        BOOL ok = QueryFullProcessImageNameW(process, 0, path, &length);
        CloseHandle(process);
        if (!ok) {
            return false;
        }

        DWORD start = length;
        while (start && path[start - 1] != L'\\' && path[start - 1] != L'/') {
            --start;
        }
        return CompareStringOrdinal(path + start, static_cast<int>(length - start),
                                    L"csgo.exe", -1, TRUE) == CSTR_EQUAL;
    }

    HWND cached_window = nullptr;
    DWORD cached_pid = 0;
    bool cached_active = false;
};
