#include <windows.h>
#include <commdlg.h>
#include <cwctype>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

using namespace std;

// 1.a: Select a text file
wstring selectFile()
{
    wchar_t filename[MAX_PATH] = L"";

    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = L"Text files (*.txt)\0*.txt\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = L"Select a file to compress";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY;

    if (GetOpenFileNameW(&ofn))
        return wstring(filename);

    return L"";
}