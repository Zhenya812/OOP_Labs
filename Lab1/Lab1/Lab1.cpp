#include "framework.h"
#include <cwchar>
#include "Resource.h"
#include "module1.h"
#include "module2.h"

#define MAX_LOADSTRING 100

WCHAR szTitle[MAX_LOADSTRING] = L"Лабораторна робота №1 (Варіант 16)";
WCHAR szWindowClass[MAX_LOADSTRING] = L"Lab1WindowClass";

static wchar_t g_inputText[256] = L"";
static int g_selectedNum = -1;
static int g_lastActiveWork = 0;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDR_MAINMENU);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 600, 400, NULL, NULL, hInstance, NULL);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case ID_WORK1:
        {
            wchar_t tempBuf[256] = L"";
            if (Func_MOD1(hWnd, tempBuf, 256))
            {
                wcscpy_s(g_inputText, 256, tempBuf);
                g_lastActiveWork = 1;
                InvalidateRect(hWnd, NULL, TRUE);
            }
            break;
        }
        case ID_WORK2:
        {
            int val = 0;
            if (Func_MOD2(hWnd, &val))
            {
                g_selectedNum = val;
                g_lastActiveWork = 2;
                InvalidateRect(hWnd, NULL, TRUE);
            }
            break;
        }
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        if (g_lastActiveWork == 1)
        {
            wchar_t displayStr[300];
            swprintf_s(displayStr, 300, L"Введений текст: %s", g_inputText);
            TextOutW(hdc, 20, 30, displayStr, (int)wcslen(displayStr));
        }
        else if (g_lastActiveWork == 2)
        {
            wchar_t displayStr[300];
            swprintf_s(displayStr, 300, L"Обране число: %d", g_selectedNum);
            TextOutW(hdc, 20, 30, displayStr, (int)wcslen(displayStr));
        }
        else
        {
            const wchar_t* msg = L"Оберіть пункт меню 'Дії' -> 'Робота1' або 'Робота2'.";
            TextOutW(hdc, 20, 30, msg, (int)wcslen(msg));
        }

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}