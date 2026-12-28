#include "my_table.h"
#include "Resource.h"
#include <commctrl.h>
#include <cwchar>

static WNDPROC g_OldDlgProc = NULL;

static LRESULT CALLBACK TableSubclassProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CLOSE) {
        ShowWindow(hWnd, SW_HIDE);
        return 0;
    }
    if (message == WM_SYSCOMMAND) {
        if ((wParam & 0xFFF0) == SC_CLOSE) {
            ShowWindow(hWnd, SW_HIDE);
            return 0;
        }
    }
    return CallWindowProc(g_OldDlgProc, hWnd, message, wParam, lParam);
}

MyTable::MyTable() : hDlg(NULL), hList(NULL) {}

MyTable::~MyTable() {
    if (hDlg) {
        DestroyWindow(hDlg);
        hDlg = NULL;
    }
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    MyTable* pTable = (MyTable*)GetWindowLongPtr(hDlg, GWLP_USERDATA);

    switch (message) {
    case WM_INITDIALOG:
        SetWindowLongPtr(hDlg, GWLP_USERDATA, lParam);
        return TRUE;

    case WM_CLOSE:
        ShowWindow(hDlg, SW_HIDE);
        return TRUE;

    case WM_SYSCOMMAND:
        if ((wParam & 0xFFF0) == SC_CLOSE) {
            ShowWindow(hDlg, SW_HIDE);
            return TRUE;
        }
        break;

    case WM_SIZE:
        if (pTable && pTable->hList) {
            RECT rc;
            GetClientRect(hDlg, &rc);
            MoveWindow(pTable->hList, 0, 0, rc.right, rc.bottom, TRUE);
        }
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDCANCEL || LOWORD(wParam) == IDOK) {
            ShowWindow(hDlg, SW_HIDE);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void MyTable::Show(HWND hWndParent, HINSTANCE hInst) {
    if (!hDlg) {
        hDlg = CreateDialogParamW(hInst, MAKEINTRESOURCEW(IDD_TABLE_DIALOG), hWndParent, DlgProc, (LPARAM)this);
        if (!hDlg) {
            hDlg = CreateWindowExW(WS_EX_TOOLWINDOW, L"#32770", L"Таблиця об'єктів",
                WS_OVERLAPPEDWINDOW, 100, 100, 480, 320, hWndParent, NULL, hInst, NULL);
            SetWindowLongPtr(hDlg, GWLP_USERDATA, (LONG_PTR)this);
        }
        else {
            SetWindowTextW(hDlg, L"Таблиця об'єктів");
        }

        g_OldDlgProc = (WNDPROC)SetWindowLongPtr(hDlg, GWLP_WNDPROC, (LONG_PTR)TableSubclassProc);

        RECT rc;
        GetClientRect(hDlg, &rc);

        hList = CreateWindowExW(0, WC_LISTVIEWW, L"",
            WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL,
            0, 0, rc.right, rc.bottom, hDlg, (HMENU)IDC_TABLE_LIST, hInst, NULL);

        ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

        LVCOLUMNW lvc;
        lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

        lvc.iSubItem = 0; lvc.cx = 150; lvc.pszText = (LPWSTR)L"Назва"; ListView_InsertColumn(hList, 0, &lvc);
        lvc.iSubItem = 1; lvc.cx = 60;  lvc.pszText = (LPWSTR)L"x1";    ListView_InsertColumn(hList, 1, &lvc);
        lvc.iSubItem = 2; lvc.cx = 60;  lvc.pszText = (LPWSTR)L"y1";    ListView_InsertColumn(hList, 2, &lvc);
        lvc.iSubItem = 3; lvc.cx = 60;  lvc.pszText = (LPWSTR)L"x2";    ListView_InsertColumn(hList, 3, &lvc);
        lvc.iSubItem = 4; lvc.cx = 60;  lvc.pszText = (LPWSTR)L"y2";    ListView_InsertColumn(hList, 4, &lvc);
    }
    ShowWindow(hDlg, SW_SHOW);
}

void MyTable::Hide() {
    if (hDlg) ShowWindow(hDlg, SW_HIDE);
}

bool MyTable::IsVisible() const {
    return (hDlg && IsWindowVisible(hDlg));
}

void MyTable::Toggle(HWND hWndParent, HINSTANCE hInst) {
    if (IsVisible()) Hide();
    else Show(hWndParent, hInst);
}

void MyTable::AddRow(const wchar_t* name, long x1, long y1, long x2, long y2) {
    if (!hList) return;

    LVITEMW lvi = { 0 };
    lvi.mask = LVIF_TEXT;
    lvi.iItem = ListView_GetItemCount(hList);
    lvi.iSubItem = 0;
    lvi.pszText = (LPWSTR)name;

    int index = ListView_InsertItem(hList, &lvi);

    wchar_t buf[32];
    swprintf_s(buf, L"%ld", x1); ListView_SetItemText(hList, index, 1, buf);
    swprintf_s(buf, L"%ld", y1); ListView_SetItemText(hList, index, 2, buf);
    swprintf_s(buf, L"%ld", x2); ListView_SetItemText(hList, index, 3, buf);
    swprintf_s(buf, L"%ld", y2); ListView_SetItemText(hList, index, 4, buf);
}