#pragma once
#include <windows.h>

class MyTable {
private:
    HWND hDlg;
    HWND hList;

    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

public:
    MyTable();
    ~MyTable();

    void Show(HWND hWndParent, HINSTANCE hInst);
    void Hide();
    bool IsVisible() const;
    void Toggle(HWND hWndParent, HINSTANCE hInst);

    void AddRow(const wchar_t* name, long x1, long y1, long x2, long y2);
};