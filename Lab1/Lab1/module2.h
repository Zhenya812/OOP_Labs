#pragma once

#define IDD_DIALOG_MOD2     2001
#define IDC_SCROLLBAR1      2002
#define IDC_STATIC_VAL      2003

#ifndef RC_INVOKED
#include <windows.h>

extern int Func_MOD2(HWND hWnd, int* outValue);
#endif
