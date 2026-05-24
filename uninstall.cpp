#include <windows.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <iostream>
#include <string>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")

void KillProcess(const char* processName) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return;

    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(hSnap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, processName) == 0) {
                HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
                if (hProcess) {
                    TerminateProcess(hProcess, 0);
                    CloseHandle(hProcess);
                }
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
}

int main() {
    // 1. Remove Registry Key
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        RegDeleteValueA(hKey, "WinUpdateAgent");
        RegCloseKey(hKey);
    }

    // 2. Kill the process
    KillProcess("winupdate.exe");
    Sleep(1000); // Wait for process to exit

    // 3. Delete files and folder
    char appDataPath[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, appDataPath) == S_OK) {
        std::string targetDir = std::string(appDataPath) + "\\WinUpdateAgent";
        std::string targetExe = targetDir + "\\winupdate.exe";

        DeleteFileA(targetExe.c_str());
        RemoveDirectoryA(targetDir.c_str());
    }

    MessageBoxA(NULL, "Uninstallation completed successfully.", "Uninstaller", MB_OK | MB_ICONINFORMATION);

    return 0;
}
