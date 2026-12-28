#include "framework.h"
#include <cwchar>
#include "module2.h"

static int g_currentVal = 1;

static void UpdateValueText(HWND hDlg)
{
    wchar_t buf[64];
    swprintf_s(buf, 64, L"Поточне значення: %d", g_currentVal);
    SetDlgItemText(hDlg, IDC_STATIC_VAL, buf);
}

static INT_PTR CALLBACK DlgProc_MOD2(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    HWND hScroll = GetDlgItem(hDlg, IDC_SCROLLBAR1);

    switch (message)
    {
    case WM_INITDIALOG:
        g_currentVal = 1;
        SetScrollRange(hScroll, SB_CTL, 1, 100, TRUE);
        SetScrollPos(hScroll, SB_CTL, g_currentVal, TRUE);
        UpdateValueText(hDlg);
        return (INT_PTR)TRUE;

    case WM_HSCROLL:
    {
        int pos = GetScrollPos(hScroll, SB_CTL);
        switch (LOWORD(wParam))
        {
        case SB_LINELEFT:      pos -= 1; break;
        case SB_LINERIGHT:     pos += 1; break;
        case SB_PAGELEFT:      pos -= 10; break;
        case SB_PAGERIGHT:     pos += 10; break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK:    pos = HIWORD(wParam); break;
        }
        if (pos < 1) pos = 1;
        if (pos > 100) pos = 100;

        g_currentVal = pos;
        SetScrollPos(hScroll, SB_CTL, g_currentVal, TRUE);
        UpdateValueText(hDlg);
        return (INT_PTR)TRUE;
    }

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            EndDialog(hDlg, IDOK);
            return (INT_PTR)TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

extern int Func_MOD2(HWND hWnd, int* outValue)
{
    HINSTANCE hInst = GetModuleHandle(NULL);
    INT_PTR result = DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_MOD2), hWnd, DlgProc_MOD2);

    if (result == IDOK && outValue)
    {
        *outValue = g_currentVal;
        return 1;
    }
    return 0;
}