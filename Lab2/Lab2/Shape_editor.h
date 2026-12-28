#pragma once
#include "editor.h"
#include "Resource.h"

class PointEditor : public ShapeEditor {
public:
    void OnLBdown(HWND hWnd) override {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        PointShape* p = new PointShape();
        p->Set(pt.x, pt.y, pt.x, pt.y);
        AddShape(p);

        InvalidateRect(hWnd, NULL, TRUE);
    }
    void OnLBup(HWND hWnd) override {}
    void OnMouseMove(HWND hWnd) override {}
};

class LineEditor : public ShapeEditor {
public:
    void OnLBdown(HWND hWnd) override {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xstart = xend = pt.x;
        ystart = yend = pt.y;
        isDrawing = true;
    }

    void OnMouseMove(HWND hWnd) override {
        ProcessRubberMove(hWnd, 1);
    }

    void OnLBup(HWND hWnd) override {
        if (!isDrawing) return;
        EraseLastRubber(hWnd, 1);
        isDrawing = false;

        LineShape* p = new LineShape();
        p->Set(xstart, ystart, xend, yend);
        AddShape(p);

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class RectEditor : public ShapeEditor {
public:
    void OnLBdown(HWND hWnd) override {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xstart = xend = pt.x;
        ystart = yend = pt.y;
        isDrawing = true;
    }

    void OnMouseMove(HWND hWnd) override {
        ProcessRubberMove(hWnd, 2);
    }

    void OnLBup(HWND hWnd) override {
        if (!isDrawing) return;
        EraseLastRubber(hWnd, 2);
        isDrawing = false;

        RectShape* p = new RectShape();
        p->Set(xstart, ystart, xend, yend);
        AddShape(p);

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class EllipseEditor : public ShapeEditor {
public:
    void OnLBdown(HWND hWnd) override {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xstart = xend = pt.x;
        ystart = yend = pt.y;
        isDrawing = true;
    }

    void OnMouseMove(HWND hWnd) override {
        ProcessRubberMove(hWnd, 3);
    }

    void OnLBup(HWND hWnd) override {
        if (!isDrawing) return;
        EraseLastRubber(hWnd, 3);
        isDrawing = false;

        EllipseShape* p = new EllipseShape();
        p->Set(xstart, ystart, xend, yend);
        AddShape(p);

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class ShapeObjectsEditor {
private:
    ShapeEditor* pse;
    int currentMenuId;

public:
    ShapeObjectsEditor() : pse(nullptr), currentMenuId(IDM_POINT) {
        pse = new PointEditor();
    }

    ~ShapeObjectsEditor() {
        if (pse) delete pse;
    }

    void StartPointEditor() {
        if (pse) delete pse;
        pse = new PointEditor();
        currentMenuId = IDM_POINT;
    }

    void StartLineEditor() {
        if (pse) delete pse;
        pse = new LineEditor();
        currentMenuId = IDM_LINE;
    }

    void StartRectEditor() {
        if (pse) delete pse;
        pse = new RectEditor();
        currentMenuId = IDM_RECT;
    }

    void StartEllipseEditor() {
        if (pse) delete pse;
        pse = new EllipseEditor();
        currentMenuId = IDM_ELLIPSE;
    }

    void OnLBdown(HWND hWnd) { if (pse) pse->OnLBdown(hWnd); }
    void OnLBup(HWND hWnd) { if (pse) pse->OnLBup(hWnd); }
    void OnMouseMove(HWND hWnd) { if (pse) pse->OnMouseMove(hWnd); }
    void OnPaint(HWND hWnd) { if (pse) pse->OnPaint(hWnd); }

    void OnInitMenuPopup(HWND hWnd, WPARAM wParam) {
        HMENU hMenu = GetMenu(hWnd);
        HMENU hSubMenu = GetSubMenu(hMenu, 1);

        if ((HMENU)wParam == hSubMenu) {
            CheckMenuItem(hSubMenu, IDM_POINT, MF_UNCHECKED);
            CheckMenuItem(hSubMenu, IDM_LINE, MF_UNCHECKED);
            CheckMenuItem(hSubMenu, IDM_RECT, MF_UNCHECKED);
            CheckMenuItem(hSubMenu, IDM_ELLIPSE, MF_UNCHECKED);

            CheckMenuItem(hSubMenu, currentMenuId, MF_CHECKED);
        }
    }
};