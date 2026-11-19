#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    BYTE* a, * b;
    const int size = 4096;
    a = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!a) {
        cout << "Virtual allocation failed" << endl;
        return GetLastError();
    }

    b = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!b) {
        cout << "Virtual allocation failed" << endl;
        return GetLastError();
    }
    FillMemory(a, size, 'T');
    CopyMemory(b, a, size);
    cout << "b[100] = " << char(b[100]) << endl;

    if (!VirtualFree(b, 0, MEM_RELEASE)) cout << "Memory release for b failed" << endl;
    if (!VirtualFree(a, 0, MEM_RELEASE)) cout << "Memory release for a failed" << endl;
    return 0;
}