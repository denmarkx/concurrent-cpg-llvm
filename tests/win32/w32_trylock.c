#include "win32.h"

CRITICAL_SECTION m;
int x = 0;

DWORD worker(void*) {
    if (TryEnterCriticalSection(&m)) {
        x++;
        LeaveCriticalSection(&m);
    }
    return 0;
}

int main() {
    InitializeCriticalSection(&m);
    HANDLE t1 = CreateThread(0, 0, worker, 0, 0, 0);
    HANDLE t2 = CreateThread(0, 0, worker, 0, 0, 0);
    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);
    return x;
}
