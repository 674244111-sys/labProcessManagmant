#include <windows.h>
#include <stdio.h>
#include <process.h>  // for _getpid()

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    // Initialize structures
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Get Parent Process ID
    DWORD parentPID = _getpid();

    // Application to run (Notepad)
    LPCSTR appName = "C:\\Windows\\System32\\notepad.exe";

    // Create the child process
    if (!CreateProcess(
            appName,      // Application name
            NULL,         // Command line arguments
            NULL,         // Process handle not inheritable
            NULL,         // Thread handle not inheritable
            FALSE,        // Set handle inheritance to FALSE
            0,            // No creation flags
            NULL,         // Use parent's environment block
            NULL,         // Use parent's starting directory 
            &si,          // STARTUPINFO pointer
            &pi))         // PROCESS_INFORMATION pointer
    {
        printf("CreateProcess failed (%lu).\n", GetLastError());
        return 1;
    }

    // Print Parent and Child Process IDs
    printf("Parent Process ID: %lu\n", (unsigned long)parentPID);
    printf("Child Process ID : %lu\n", (unsigned long)pi.dwProcessId);

    // Wait until child process terminates
    printf("Waiting for child process to finish...\n");
    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("Child process has terminated.\n");

    // Close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}

