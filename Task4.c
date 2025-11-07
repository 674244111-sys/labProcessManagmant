#include <windows.h>
#include <stdio.h>
#include <process.h>  // for _getpid()

int main() {
    STARTUPINFO si1, si2;
    PROCESS_INFORMATION pi1, pi2;

    // Initialize structures for first process
    ZeroMemory(&si1, sizeof(si1));
    si1.cb = sizeof(si1);
    ZeroMemory(&pi1, sizeof(pi1));

    // Initialize structures for second process
    ZeroMemory(&si2, sizeof(si2));
    si2.cb = sizeof(si2);
    ZeroMemory(&pi2, sizeof(pi2));

    // Get Parent Process ID
    DWORD parentPID = _getpid();
    printf("Parent Process ID: %lu\n", (unsigned long)parentPID);

    // Application to run (Notepad)
    LPCSTR appName = "C:\\Windows\\System32\\notepad.exe";

    // Create first child process
    if (!CreateProcess(
            appName, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si1, &pi1))
    {
        printf("CreateProcess for child 1 failed (%lu).\n", GetLastError());
        return 1;
    }
    printf("Child Process 1 ID: %lu\n", (unsigned long)pi1.dwProcessId);

    // Create second child process
    if (!CreateProcess(
            appName, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si2, &pi2))
    {
        printf("CreateProcess for child 2 failed (%lu).\n", GetLastError());
        // Close first process handles before exiting
        CloseHandle(pi1.hProcess);
        CloseHandle(pi1.hThread);
        return 1;
    }
    printf("Child Process 2 ID: %lu\n", (unsigned long)pi2.dwProcessId);

    // Optionally wait for both processes to finish
    printf("Waiting for both child processes to finish...\n");
    WaitForSingleObject(pi1.hProcess, INFINITE);
    WaitForSingleObject(pi2.hProcess, INFINITE);
    printf("Both child processes have terminated.\n");

    // Close process and thread handles
    CloseHandle(pi1.hProcess);
    CloseHandle(pi1.hThread);
    CloseHandle(pi2.hProcess);
    CloseHandle(pi2.hThread);

    return 0;
}

