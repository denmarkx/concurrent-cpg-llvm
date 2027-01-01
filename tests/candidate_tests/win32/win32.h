// https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createthread
// https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-initializecriticalsection
#define INFINITE 0xFFFFFFFF
typedef unsigned long DWORD;
typedef void *HANDLE;
typedef DWORD (*LPTHREAD_START_ROUTINE)(void*);
typedef struct {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    unsigned long SpinCount;
} CRITICAL_SECTION;

HANDLE CreateThread(void*, unsigned long, LPTHREAD_START_ROUTINE, void*, DWORD, DWORD);
DWORD WaitForSingleObject(HANDLE, DWORD);
void InitializeCriticalSection(CRITICAL_SECTION*);
void EnterCriticalSection(CRITICAL_SECTION*);
int TryEnterCriticalSection(CRITICAL_SECTION*);
void LeaveCriticalSection(CRITICAL_SECTION*);
