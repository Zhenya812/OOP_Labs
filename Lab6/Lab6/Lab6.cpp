#include <windows.h>
#include <cstdio>

#define IDM_EXECUTE      1001
#define IDM_EXIT         1002
#define WM_OBJ2_FINISHED (WM_USER + 1)

WCHAR szWindowClass[] = L"LAB6_MANAGER";
WCHAR szTitle[] = L"Lab6 - Менеджер";

long g_nPoint = 10;
long g_xMin = 0;
long g_xMax = 100;
long g_yMin = 0;
long g_yMax = 100;

HWND g_hWndObj2 = NULL;
HWND g_hWndObj3 = NULL;

HWND hEditN = NULL, hEditXMin = NULL, hEditXMax = NULL, hEditYMin = NULL, hEditYMax = NULL;

LRESULT CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
    {
        CreateWindowW(L"STATIC", L"nPoint:", WS_CHILD | WS_VISIBLE, 20, 20, 80, 20, hDlg, NULL, NULL, NULL);
        hEditN = CreateWindowW(L"EDIT", L"10", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER, 110, 18, 100, 22, hDlg, NULL, NULL, NULL);

        CreateWindowW(L"STATIC", L"xMin:", WS_CHILD | WS_VISIBLE, 20, 50, 80, 20, hDlg, NULL, NULL, NULL);
        hEditXMin = CreateWindowW(L"EDIT", L"0", WS_CHILD | WS_VISIBLE | WS_BORDER, 110, 48, 100, 22, hDlg, NULL, NULL, NULL);

        CreateWindowW(L"STATIC", L"xMax:", WS_CHILD | WS_VISIBLE, 20, 80, 80, 20, hDlg, NULL, NULL, NULL);
        hEditXMax = CreateWindowW(L"EDIT", L"100", WS_CHILD | WS_VISIBLE | WS_BORDER, 110, 78, 100, 22, hDlg, NULL, NULL, NULL);

        CreateWindowW(L"STATIC", L"yMin:", WS_CHILD | WS_VISIBLE, 20, 110, 80, 20, hDlg, NULL, NULL, NULL);
        hEditYMin = CreateWindowW(L"EDIT", L"0", WS_CHILD | WS_VISIBLE | WS_BORDER, 110, 108, 100, 22, hDlg, NULL, NULL, NULL);

        CreateWindowW(L"STATIC", L"yMax:", WS_CHILD | WS_VISIBLE, 20, 140, 80, 20, hDlg, NULL, NULL, NULL);
        hEditYMax = CreateWindowW(L"EDIT", L"100", WS_CHILD | WS_VISIBLE | WS_BORDER, 110, 138, 100, 22, hDlg, NULL, NULL, NULL);

        CreateWindowW(L"BUTTON", L"Виконати", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 30, 180, 80, 30, hDlg, (HMENU)IDOK, NULL, NULL);
        CreateWindowW(L"BUTTON", L"Скасувати", WS_CHILD | WS_VISIBLE, 120, 180, 80, 30, hDlg, (HMENU)IDCANCEL, NULL, NULL);
    }
    return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            wchar_t buf[32];
            GetWindowTextW(hEditN, buf, 32); g_nPoint = _wtoi(buf);
            GetWindowTextW(hEditXMin, buf, 32); g_xMin = _wtoi(buf);
            GetWindowTextW(hEditXMax, buf, 32); g_xMax = _wtoi(buf);
            GetWindowTextW(hEditYMin, buf, 32); g_yMin = _wtoi(buf);
            GetWindowTextW(hEditYMax, buf, 32); g_yMax = _wtoi(buf);

            DestroyWindow(hDlg);
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            DestroyWindow(hDlg);
            return 0;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(hDlg);
        return 0;
    }
    return DefWindowProc(hDlg, message, wParam, lParam);
}

void StartWorkflow(HWND hWndMain) {
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWndMain, GWLP_HINSTANCE);

    WNDCLASSEXW wc = { sizeof(WNDCLASSEX) };
    wc.lpfnWndProc = DlgProc;
    wc.hInstance = hInst;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"LAB6_DLG_CLASS";
    RegisterClassExW(&wc);

    HWND hDlg = CreateWindowExW(WS_EX_DLGMODALFRAME, L"LAB6_DLG_CLASS", L"Введення параметрів",
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE, 200, 200, 250, 260, hWndMain, NULL, hInst, NULL);

    EnableWindow(hWndMain, FALSE);

    MSG msg;
    while (IsWindow(hDlg) && GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    EnableWindow(hWndMain, TRUE);
    SetForegroundWindow(hWndMain);


    g_hWndObj2 = FindWindow(L"OBJECT2_CLASS", NULL);
    if (!g_hWndObj2) {
        WinExec("Object2.exe", SW_SHOW);
        Sleep(300);
        g_hWndObj2 = FindWindow(L"OBJECT2_CLASS", NULL);
    }

    if (g_hWndObj2) {
        long params[5] = { g_nPoint, g_xMin, g_xMax, g_yMin, g_yMax };
        COPYDATASTRUCT cds;
        cds.dwData = 1;
        cds.cbData = sizeof(params);
        cds.lpData = params;

        SendMessage(g_hWndObj2, WM_COPYDATA, (WPARAM)hWndMain, (LPARAM)&cds);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
    {
        HMENU hMenu = CreateMenu();
        HMENU hFile = CreatePopupMenu();
        AppendMenuW(hFile, MF_STRING, IDM_EXECUTE, L"Виконати");
        AppendMenuW(hFile, MF_STRING, IDM_EXIT, L"Вихід");
        AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hFile, L"Дії");
        SetMenu(hWnd, hMenu);
    }
    break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case IDM_EXECUTE:
            StartWorkflow(hWnd);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_OBJ2_FINISHED:
    {
        g_hWndObj3 = FindWindow(L"OBJECT3_CLASS", NULL);
        if (!g_hWndObj3) {
            WinExec("Object3.exe", SW_SHOW);
            Sleep(300);
            g_hWndObj3 = FindWindow(L"OBJECT3_CLASS", NULL);
        }
        if (g_hWndObj3) {
            PostMessage(g_hWndObj3, WM_COMMAND, 1001, 0);
        }
    }
    break;

    case WM_DESTROY:
        if (g_hWndObj2) PostMessage(g_hWndObj2, WM_CLOSE, 0, 0);
        if (g_hWndObj3) PostMessage(g_hWndObj3, WM_CLOSE, 0, 0);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = szWindowClass;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        100, 100, 400, 200, NULL, NULL, hInstance, NULL);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}