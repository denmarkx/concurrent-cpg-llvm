#include "win32.h"

CRITICAL_SECTION m;
int x = 0;

DWORD worker(void*) {
    EnterCriticalSection(&m);
    x++;
    LeaveCriticalSection(&m);
    return 0;
}

int main() {
    InitializeCriticalSection(&m);
    HANDLE t = CreateThread(0, 0, worker, 0, 0, 0);
    worker(0);
    WaitForSingleObject(t, INFINITE);
    return x;
}
