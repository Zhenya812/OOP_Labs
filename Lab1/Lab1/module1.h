#pragma once

#define IDD_DIALOG_MOD1     1001
#define IDC_EDIT_TEXT1      1002

#ifndef RC_INVOKED
#include <windows.h>

extern int Func_MOD1(HWND hWnd, wchar_t* outText, int maxLen);
#endif
