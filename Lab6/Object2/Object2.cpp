#include <windows.h>
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

#define WM_OBJ2_FINISHED (WM_USER + 1)

WCHAR szWindowClass[] = L"OBJECT2_CLASS";
WCHAR szTitle[] = L"Object2 - Генератор даних";

struct Point2D { int x; int y; };
std::vector<Point2D> g_points;

void PutTextToClipboard(HWND hWnd, const char* src) {
    if (!src || strlen(src) == 0) return;
    size_t len = strlen(src) + 1;

    HGLOBAL hglbCopy = GlobalAlloc(GHND, len);
    if (!hglbCopy) return;

    BYTE* pTmp = (BYTE*)GlobalLock(hglbCopy);
    if (pTmp) {
        memcpy(pTmp, src, len);
        GlobalUnlock(hglbCopy);

        if (OpenClipboard(hWnd)) {
            EmptyClipboard();
            SetClipboardData(CF_TEXT, hglbCopy);
            CloseClipboard();
        }
        else {
            GlobalFree(hglbCopy);
        }
    }
    else {
        GlobalFree(hglbCopy);
    }
}

void GenerateDataAndSend(HWND hWnd, HWND hManager, long* params) {
    long nPoint = params[0];
    long xMin = params[1]; long xMax = params[2];
    long yMin = params[3]; long yMax = params[4];

    g_points.clear();
    srand((unsigned)time(NULL));

    std::string clipText = "";
    char buf[64];

    for (int i = 0; i < nPoint; i++) {
        Point2D pt;
        pt.x = xMin + rand() % (xMax - xMin + 1);
        pt.y = yMin + rand() % (yMax - yMin + 1);
        g_points.push_back(pt);

        sprintf_s(buf, "%d\t%d\r\n", pt.x, pt.y);
        clipText += buf;
    }

    PutTextToClipboard(hWnd, clipText.c_str());
    InvalidateRect(hWnd, NULL, TRUE);

    if (hManager) {
        PostMessage(hManager, WM_OBJ2_FINISHED, 0, 0);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    static HWND hManager = NULL;

    switch (message) {
    case WM_COPYDATA:
    {
        PCOPYDATASTRUCT pcds = (PCOPYDATASTRUCT)lParam;
        hManager = (HWND)wParam;
        if (pcds && pcds->cbData == sizeof(long) * 5) {
            GenerateDataAndSend(hWnd, hManager, (long*)pcds->lpData);
        }
        return TRUE;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        wchar_t str[128];
        swprintf_s(str, L"Згенеровано точок: %d", (int)g_points.size());
        TextOutW(hdc, 10, 10, str, lstrlenW(str));

        int y = 35;
        for (size_t i = 0; i < g_points.size() && i < 15; i++) {
            swprintf_s(str, L"Точка %d: (%d, %d)", (int)i + 1, g_points[i].x, g_points[i].y);
            TextOutW(hdc, 10, y, str, lstrlenW(str));
            y += 20;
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
        520, 100, 350, 450, NULL, NULL, hInstance, NULL);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}