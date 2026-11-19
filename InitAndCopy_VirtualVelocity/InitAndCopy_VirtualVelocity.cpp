#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    BYTE* a, * b;
    const int size = 1000;
    a = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    b = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);

    if (!a) {
        cout << "Virtual allocation failed" << endl;
        return GetLastError();
    }
    if (!b) {
        cout << "Virtual allocation failed" << endl;
        return GetLastError();
    }

    FillMemory(a, size, 'T');
    CopyMemory(b, a, size);
    cout << "b[100] = " << b[100] << endl;
    if (!VirtualFree(a, 0, MEM_RELEASE)) {
        cout << "Memory release failed" << endl;
        return GetLastError();
    }
    return 0;
}