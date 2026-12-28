#include <windows.h>
#include <commctrl.h>
#include "Resource.h"
#include "shape.h"
#include "my_editor.h"
#include "my_table.h"

#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

WCHAR szTitle[MAX_LOADSTRING] = L"Графічний редактор Lab5 - [Крапка]";
WCHAR szWindowClass[MAX_LOADSTRING] = L"Lab5WindowClass";

MyTable g_table;
HWND hwndToolBar = NULL;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);

void OnCreate(HWND hWnd) {
    InitCommonControls();

    MyEditor::getInstance()->Start(new PointShape());

    TBBUTTON tbb[6];
    ZeroMemory(tbb, sizeof(tbb));

    tbb[0].iBitmap = 0; tbb[0].fsState = TBSTATE_ENABLED; tbb[0].fsStyle = TBSTYLE_BUTTON; tbb[0].idCommand = IDM_POINT;
    tbb[1].iBitmap = 1; tbb[1].fsState = TBSTATE_ENABLED; tbb[1].fsStyle = TBSTYLE_BUTTON; tbb[1].idCommand = IDM_LINE;
    tbb[2].iBitmap = 2; tbb[2].fsState = TBSTATE_ENABLED; tbb[2].fsStyle = TBSTYLE_BUTTON; tbb[2].idCommand = IDM_RECT;
    tbb[3].iBitmap = 3; tbb[3].fsState = TBSTATE_ENABLED; tbb[3].fsStyle = TBSTYLE_BUTTON; tbb[3].idCommand = IDM_ELLIPSE;
    tbb[4].iBitmap = 4; tbb[4].fsState = TBSTATE_ENABLED; tbb[4].fsStyle = TBSTYLE_BUTTON; tbb[4].idCommand = IDM_LINEOO;
    tbb[5].iBitmap = 5; tbb[5].fsState = TBSTATE_ENABLED; tbb[5].fsStyle = TBSTYLE_BUTTON; tbb[5].idCommand = IDM_CUBE;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);

    hwndToolBar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR,
        6,
        hInst,
        IDB_TOOLBAR,
        tbb,
        6,
        24, 24, 24, 24,
        sizeof(TBBUTTON)
    );
}

void OnSize(HWND hWnd) {
    if (hwndToolBar) {
        RECT rc, rw;
        GetClientRect(hWnd, &rc);
        GetWindowRect(hwndToolBar, &rw);
        MoveWindow(hwndToolBar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, TRUE);
    }
}

void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code == TTN_NEEDTEXTW) {
        LPTOOLTIPTEXTW lpttt = (LPTOOLTIPTEXTW)lParam;
        switch (lpttt->hdr.idFrom) {
        case IDM_POINT:   lstrcpyW(lpttt->szText, L"Крапка"); break;
        case IDM_LINE:    lstrcpyW(lpttt->szText, L"Лінія"); break;
        case IDM_RECT:    lstrcpyW(lpttt->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: lstrcpyW(lpttt->szText, L"Еліпс"); break;
        case IDM_LINEOO:  lstrcpyW(lpttt->szText, L"Лінія з кружечками"); break;
        case IDM_CUBE:    lstrcpyW(lpttt->szText, L"Куб"); break;
        }
    }
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    MyRegisterClass(hInstance);
    if (!InitInstance(hInstance, nCmdShow)) return FALSE;

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEXW wcex;
    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 800, 600, NULL, NULL, hInstance, NULL);

    if (!hWnd) return FALSE;

    HMENU hMenu = CreateMenu();

    HMENU hFileMenu = CreatePopupMenu();
    AppendMenuW(hFileMenu, MF_STRING, IDM_TOGGLE_TABLE, L"Таблиця об'єктів");
    AppendMenuW(hFileMenu, MF_STRING, IDM_EXIT, L"Вихід");

    HMENU hObjectsMenu = CreatePopupMenu();
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_POINT, L"Крапка");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_LINE, L"Лінія");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_RECT, L"Прямокутник");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_ELLIPSE, L"Еліпс");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_LINEOO, L"Лінія з кружечками");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_CUBE, L"Куб");

    HMENU hHelpMenu = CreatePopupMenu();
    AppendMenuW(hHelpMenu, MF_STRING, IDM_ABOUT, L"Про програму...");

    AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hFileMenu, L"Файл");
    AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hObjectsMenu, L"Об'єкти");
    AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hHelpMenu, L"Довідка");

    SetMenu(hWnd, hMenu);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        OnCreate(hWnd);
        break;

    case WM_SIZE:
        OnSize(hWnd);
        break;

    case WM_NOTIFY:
        OnNotify(hWnd, wParam, lParam);
        break;

    case WM_LBUTTONDOWN:
        MyEditor::getInstance()->OnLBdown(hWnd);
        break;

    case WM_LBUTTONUP:
        MyEditor::getInstance()->OnLBup(hWnd, &g_table);
        break;

    case WM_MOUSEMOVE:
        MyEditor::getInstance()->OnMouseMove(hWnd);
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        MyEditor::getInstance()->OnPaint(hWnd, hdc);
        EndPaint(hWnd, &ps);
    }
    break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);

        switch (wmId) {
        case IDM_TOGGLE_TABLE:
            g_table.Toggle(hWnd, hInst);
            break;
        case IDM_POINT:
            MyEditor::getInstance()->Start(new PointShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Крапка]");
            break;
        case IDM_LINE:
            MyEditor::getInstance()->Start(new LineShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Лінія]");
            break;
        case IDM_RECT:
            MyEditor::getInstance()->Start(new RectShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Прямокутник]");
            break;
        case IDM_ELLIPSE:
            MyEditor::getInstance()->Start(new EllipseShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Еліпс]");
            break;
        case IDM_LINEOO:
            MyEditor::getInstance()->Start(new LineOOShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Лінія з кружечками]");
            break;
        case IDM_CUBE:
            MyEditor::getInstance()->Start(new CubeShape());
            SetWindowTextW(hWnd, L"Графічний редактор Lab5 - [Куб]");
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_DESTROY:
        delete MyEditor::getInstance();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}