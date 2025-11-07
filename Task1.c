#include <stdio.h>
#include <windows.h>  // for GetCurrentThreadId()
#include <process.h>  // for _getpid()

int main() {
    DWORD tid = GetCurrentThreadId(); // Native Windows Thread ID
    int pid = _getpid();              // Process ID

    printf("Process ID: %d\n", pid);
    printf("Thread ID: %lu\n", (unsigned long)tid);

    return 0;
}

