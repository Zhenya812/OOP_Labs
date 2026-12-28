#include "framework.h"
#include "module1.h"

static wchar_t* g_pOutText = NULL;
static int g_maxLen = 0;

static INT_PTR CALLBACK DlgProc_MOD1(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            if (g_pOutText && g_maxLen > 0)
            {
                GetDlgItemText(hDlg, IDC_EDIT_TEXT1, g_pOutText, g_maxLen);
            }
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

extern int Func_MOD1(HWND hWnd, wchar_t* outText, int maxLen)
{
    g_pOutText = outText;
    g_maxLen = maxLen;

    HINSTANCE hInst = GetModuleHandle(NULL);
    INT_PTR result = DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_MOD1), hWnd, DlgProc_MOD1);

    return (result == IDOK) ? 1 : 0;
}