#include <windows.h>
#include <iostream>
#include <string>

using namespace std;

#define MUTEX_NAME_1 "Global\\MyUniqueMutex1"
#define MUTEX_NAME_2 "Global\\MyUniqueMutex2"

void run_process_logic(int id) {
    HANDLE hM1 = CreateMutexA(NULL, FALSE, MUTEX_NAME_1);
    HANDLE hM2 = CreateMutexA(NULL, FALSE, MUTEX_NAME_2);

    if (id == 1) {
        cout << "Process 1: Waiting for Mutex1..." << endl;
        WaitForSingleObject(hM1, INFINITE);
        cout << "Process 1: Acquired Mutex1" << endl;

        Sleep(2000); 

        cout << "Process 1: Waiting for Mutex2 (DEADLOCK)..." << endl;
        WaitForSingleObject(hM2, INFINITE);
        cout << "Process 1: Acquired Mutex2" << endl;

        ReleaseMutex(hM2);
        ReleaseMutex(hM1);
    }
    else {
        cout << "Process 2: Waiting for Mutex2..." << endl;
        WaitForSingleObject(hM2, INFINITE);
        cout << "Process 2: Acquired Mutex2" << endl;

        Sleep(2000);

        cout << "Process 2: Waiting for Mutex1 (DEADLOCK)..." << endl;
        WaitForSingleObject(hM1, INFINITE);
        cout << "Process 2: Acquired Mutex1" << endl;

        ReleaseMutex(hM1);
        ReleaseMutex(hM2);
    }

    CloseHandle(hM1);
    CloseHandle(hM2);
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        cout << "=== Parent Process: Starting Child Process ===" << endl;

        STARTUPINFOA si = { sizeof(si) };
        PROCESS_INFORMATION pi;

        string cmd = string(argv[0]) + " child";

        if (!CreateProcessA(NULL, (LPSTR)cmd.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            cout << "Error creating process!" << endl;
            return 1;
        }
        
        run_process_logic(1);

        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    else {
        run_process_logic(2);
    }

    return 0;
}