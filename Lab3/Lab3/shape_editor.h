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
    void OnMouseMove(HWND hWnd) override { ProcessRubberMove(hWnd, 1); }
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
    void OnMouseMove(HWND hWnd) override { ProcessRubberMove(hWnd, 2); }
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
    void OnMouseMove(HWND hWnd) override { ProcessRubberMove(hWnd, 3); }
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

public:
    ShapeObjectsEditor() : pse(nullptr) {
        pse = new PointEditor();
    }

    ~ShapeObjectsEditor() {
        if (pse) delete pse;
    }

    void StartPointEditor(HWND hWnd) {
        if (pse) delete pse;
        pse = new PointEditor();
        SetWindowTextW(hWnd, L"Графічний редактор - [Режим: Крапка]");
    }

    void StartLineEditor(HWND hWnd) {
        if (pse) delete pse;
        pse = new LineEditor();
        SetWindowTextW(hWnd, L"Графічний редактор - [Режим: Лінія]");
    }

    void StartRectEditor(HWND hWnd) {
        if (pse) delete pse;
        pse = new RectEditor();
        SetWindowTextW(hWnd, L"Графічний редактор - [Режим: Прямокутник]");
    }

    void StartEllipseEditor(HWND hWnd) {
        if (pse) delete pse;
        pse = new EllipseEditor();
        SetWindowTextW(hWnd, L"Графічний редактор - [Режим: Еліпс]");
    }

    void OnLBdown(HWND hWnd) { if (pse) pse->OnLBdown(hWnd); }
    void OnLBup(HWND hWnd) { if (pse) pse->OnLBup(hWnd); }
    void OnMouseMove(HWND hWnd) { if (pse) pse->OnMouseMove(hWnd); }
    void OnPaint(HWND hWnd) { if (pse) pse->OnPaint(hWnd); }
};