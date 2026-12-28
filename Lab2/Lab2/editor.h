#pragma once
#include <windows.h>
#include <cmath>
#include "shape.h"

#define MY_SHAPE_ARRAY_SIZE 116

class Editor {
public:
    virtual ~Editor() {}
    virtual void OnLBdown(HWND hWnd) = 0;
    virtual void OnLBup(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};

class ShapeEditor : public Editor {
protected:
    long xstart, ystart, xend, yend;
    bool isDrawing;

    static Shape* pcshape[MY_SHAPE_ARRAY_SIZE];
    static int shapeCount;

    void DrawRubberShape(HDC hdc, int shapeType, long x1, long y1, long x2, long y2) {
        if (shapeType == 1) {
            MoveToEx(hdc, x1, y1, NULL);
            LineTo(hdc, x2, y2);
        }
        else if (shapeType == 2) {
            long left = (x1 < x2) ? x1 : x2;
            long top = (y1 < y2) ? y1 : y2;
            long right = (x1 > x2) ? x1 : x2;
            long bottom = (y1 > y2) ? y1 : y2;
            Rectangle(hdc, left, top, right, bottom);
        }
        else if (shapeType == 3) {
            long rx = std::labs(x2 - x1);
            long ry = std::labs(y2 - y1);
            Ellipse(hdc, x1 - rx, y1 - ry, x1 + rx, y1 + ry);
        }
    }


    void ProcessRubberMove(HWND hWnd, int shapeType) {
        if (!isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);
        SetBkMode(hdc, TRANSPARENT);

        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0)); 
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        DrawRubberShape(hdc, shapeType, xstart, ystart, xend, yend);

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xend = pt.x;
        yend = pt.y;


        DrawRubberShape(hdc, shapeType, xstart, ystart, xend, yend);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

    void EraseLastRubber(HWND hWnd, int shapeType) {
        if (!isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);
        SetBkMode(hdc, TRANSPARENT);

        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        DrawRubberShape(hdc, shapeType, xstart, ystart, xend, yend);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

public:
    ShapeEditor() : xstart(0), ystart(0), xend(0), yend(0), isDrawing(false) {}

    void OnPaint(HWND hWnd) override {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        for (int i = 0; i < shapeCount; i++) {
            if (pcshape[i]) {
                pcshape[i]->Show(hdc);
            }
        }
        EndPaint(hWnd, &ps);
    }

    void AddShape(Shape* pShape) {
        if (shapeCount < MY_SHAPE_ARRAY_SIZE) {
            pcshape[shapeCount++] = pShape;
        }
    }
};