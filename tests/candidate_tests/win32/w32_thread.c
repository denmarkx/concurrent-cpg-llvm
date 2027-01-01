#include "win32.h"
int x = 0;

DWORD worker(void*) {
    x = 1;
    return 0;
}

int main() {
    HANDLE t = CreateThread(0, 0, worker, 0, 0, 0);
    x = 2;
    WaitForSingleObject(t, INFINITE);
    x = 3;
    return 0;
}
