#include <windows.h>
#include <cstdio>
#include <vector>
#include <algorithm>

WCHAR szWindowClass[] = L"OBJECT3_CLASS";
WCHAR szTitle[] = L"Object3 - Візуалізація графіка";

struct Point2D { int x; int y; };
std::vector<Point2D> g_points;

void ReadFromClipboard(HWND hWnd) {
    if (!IsClipboardFormatAvailable(CF_TEXT)) return;
    if (!OpenClipboard(hWnd)) return;

    HGLOBAL hglb = GetClipboardData(CF_TEXT);
    if (hglb != NULL) {
        char* lptstr = (char*)GlobalLock(hglb);
        if (lptstr != NULL) {
            g_points.clear();
            char* next_token = NULL;
            char* line = strtok_s(lptstr, "\r\n", &next_token);
            while (line != NULL) {
                int x, y;
                if (sscanf_s(line, "%d\t%d", &x, &y) == 2) {
                    g_points.push_back({ x, y });
                }
                line = strtok_s(NULL, "\r\n", &next_token);
            }
            GlobalUnlock(hglb);
        }
    }
    CloseClipboard();

    std::sort(g_points.begin(), g_points.end(), [](const Point2D& a, const Point2D& b) {
        return a.x < b.x;
        });

    InvalidateRect(hWnd, NULL, TRUE);
}

void DrawGraph(HDC hdc, RECT rc) {
    if (g_points.empty()) return;

    int margin = 50;
    int width = rc.right - rc.left - 2 * margin;
    int height = rc.bottom - rc.top - 2 * margin;

    int minX = g_points[0].x, maxX = g_points[0].x;
    int minY = g_points[0].y, maxY = g_points[0].y;

    for (const auto& pt : g_points) {
        if (pt.x < minX) minX = pt.x;
        if (pt.x > maxX) maxX = pt.x;
        if (pt.y < minY) minY = pt.y;
        if (pt.y > maxY) maxY = pt.y;
    }

    if (maxX == minX) maxX++;
    if (maxY == minY) maxY++;

    HPEN hAxisPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hAxisPen);

    MoveToEx(hdc, margin, rc.bottom - margin, NULL);
    LineTo(hdc, rc.right - margin, rc.bottom - margin);

    MoveToEx(hdc, margin, rc.bottom - margin, NULL);
    LineTo(hdc, margin, margin);

    wchar_t str[32];
    swprintf_s(str, L"%d", minX); TextOutW(hdc, margin, rc.bottom - margin + 5, str, lstrlenW(str));
    swprintf_s(str, L"%d", maxX); TextOutW(hdc, rc.right - margin - 20, rc.bottom - margin + 5, str, lstrlenW(str));
    swprintf_s(str, L"%d", minY); TextOutW(hdc, margin - 35, rc.bottom - margin - 10, str, lstrlenW(str));
    swprintf_s(str, L"%d", maxY); TextOutW(hdc, margin - 35, margin, str, lstrlenW(str));

    HPEN hGraphPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
    SelectObject(hdc, hGraphPen);

    for (size_t i = 0; i < g_points.size(); i++) {
        int px = margin + (int)((double)(g_points[i].x - minX) / (maxX - minX) * width);
        int py = rc.bottom - margin - (int)((double)(g_points[i].y - minY) / (maxY - minY) * height);

        if (i == 0) MoveToEx(hdc, px, py, NULL);
        else LineTo(hdc, px, py);

        Ellipse(hdc, px - 3, py - 3, px + 3, py + 3);
    }

    SelectObject(hdc, hOldPen);
    DeleteObject(hGraphPen);
    DeleteObject(hAxisPen);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_COMMAND:
        if (LOWORD(wParam) == 1001) {
            ReadFromClipboard(hWnd);
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);

        DrawGraph(hdc, rc);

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
        880, 100, 500, 450, NULL, NULL, hInstance, NULL);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}