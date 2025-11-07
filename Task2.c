#include <windows.h>
#include <stdio.h>
#include <process.h>  // for _getpid()

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    // Clear memory for both structures
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Get the Parent Process ID
    DWORD parentPID = _getpid();

    // Application to run (Notepad)
    LPCSTR appName = "C:\\Windows\\System32\\notepad.exe";

    // Create the child process
    if (!CreateProcess(
            appName,      // Application name
            NULL,         // Command line arguments (none)
            NULL,         // Process handle not inheritable
            NULL,         // Thread handle not inheritable
            FALSE,        // Set handle inheritance to FALSE
            0,            // No creation flags
            NULL,         // Use parent's environment block
            NULL,         // Use parent's starting directory 
            &si,          // Pointer to STARTUPINFO structure
            &pi))         // Pointer to PROCESS_INFORMATION structure
    {
        printf("CreateProcess failed (%lu).\n", GetLastError());
        return 1;
    }

    // Print Parent and Child Process IDs
    printf("Parent Process ID: %lu\n", (unsigned long)parentPID);
    printf("Child Process ID : %lu\n", (unsigned long)pi.dwProcessId);

    // Wait for the child process to finish (optional)
    WaitForSingleObject(pi.hProcess, INFINITE);

    // Close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}

