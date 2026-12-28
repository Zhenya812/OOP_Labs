#pragma once
#include <windows.h>
#include "shape.h"

#define MAX_SHAPES 116

class MyEditor {
private:
    Shape* pshapes[MAX_SHAPES];
    int shapeCount;
    Shape* pCurrentShape;
    bool isDrawing;

    long xstart, ystart, xend, yend;

    void DrawRubber(HWND hWnd) {
        if (!pCurrentShape || !isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);

        HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        pCurrentShape->Set(xstart, ystart, xend, yend);
        pCurrentShape->Show(hdc);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

public:
    MyEditor() : shapeCount(0), pCurrentShape(nullptr), isDrawing(false), xstart(0), ystart(0), xend(0), yend(0) {
        for (int i = 0; i < MAX_SHAPES; i++) pshapes[i] = nullptr;
    }

    ~MyEditor() {
        for (int i = 0; i < shapeCount; i++) {
            if (pshapes[i]) delete pshapes[i];
        }
        if (pCurrentShape) delete pCurrentShape;
    }

    void Start(Shape* pNewShape) {
        if (pCurrentShape) delete pCurrentShape;
        pCurrentShape = pNewShape;
    }

    void OnLBdown(HWND hWnd) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        xstart = xend = pt.x;
        ystart = yend = pt.y;
        isDrawing = true;

        DrawRubber(hWnd);
    }

    void OnMouseMove(HWND hWnd) {
        if (!isDrawing) return;

        DrawRubber(hWnd);

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xend = pt.x; yend = pt.y;

        DrawRubber(hWnd);
    }

    void OnLBup(HWND hWnd) {
        if (!isDrawing) return;

        DrawRubber(hWnd);
        isDrawing = false;

        if (pCurrentShape && shapeCount < MAX_SHAPES) {
            pCurrentShape->Set(xstart, ystart, xend, yend);
            pshapes[shapeCount++] = pCurrentShape;

            if (dynamic_cast<PointShape*>(pCurrentShape)) pCurrentShape = new PointShape();
            else if (dynamic_cast<LineOOShape*>(pCurrentShape)) pCurrentShape = new LineOOShape();
            else if (dynamic_cast<CubeShape*>(pCurrentShape)) pCurrentShape = new CubeShape();
            else if (dynamic_cast<LineShape*>(pCurrentShape)) pCurrentShape = new LineShape();
            else if (dynamic_cast<RectShape*>(pCurrentShape)) pCurrentShape = new RectShape();
            else if (dynamic_cast<EllipseShape*>(pCurrentShape)) pCurrentShape = new EllipseShape();
        }

        InvalidateRect(hWnd, NULL, TRUE);
    }

    void OnPaint(HWND hWnd, HDC hdc) {
        for (int i = 0; i < shapeCount; i++) {
            if (pshapes[i]) pshapes[i]->Show(hdc);
        }
    }
};