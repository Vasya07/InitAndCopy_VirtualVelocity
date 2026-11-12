#include <iostream>
#include <windows.h>

int main()
{
    BYTE* a, * b;
    const int size = 1000;
    a = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    b = (BYTE*)VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);

    if (!a) {
        std::cout << "Virtual allocation failed" << std::endl;
        return GetLastError();
    }
    if (!b) {
        std::cout << "Virtual allocation failed" << std::endl;
        return GetLastError();
    }

    FillMemory(a, size, 'T');
    CopyMemory(b, a, size);
    std::cout << "b[100] = " << b[100] << std::endl;
    if (!VirtualFree(a, 0, MEM_RELEASE)) {
        std::cout << "Memory release failed" << std::endl;
        return GetLastError();
    }
    return 0;
}