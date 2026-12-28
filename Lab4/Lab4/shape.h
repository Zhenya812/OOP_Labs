#pragma once
#include <windows.h>
#include <cmath>

class Shape {
protected:
    long xs1, ys1, xs2, ys2;
public:
    virtual ~Shape() {}
    void Set(long x1, long y1, long x2, long y2) {
        xs1 = x1; ys1 = y1; xs2 = x2; ys2 = y2;
    }
    virtual void Show(HDC hdc) = 0;
};

class PointShape : public virtual Shape {
public:
    void Show(HDC hdc) override {
        SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
    }
};

class LineShape : public virtual Shape {
public:
    void Show(HDC hdc) override {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

        MoveToEx(hdc, xs1, ys1, NULL);
        LineTo(hdc, xs2, ys2);

        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
};

class RectShape : public virtual Shape {
public:
    void Show(HDC hdc) override {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 128, 0));

        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        long left = (xs1 < xs2) ? xs1 : xs2;
        long top = (ys1 < ys2) ? ys1 : ys2;
        long right = (xs1 > xs2) ? xs1 : xs2;
        long bottom = (ys1 > ys2) ? ys1 : ys2;

        Rectangle(hdc, left, top, right, bottom);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hBrush);
        DeleteObject(hPen);
    }

    void ShowBorderOnly(HDC hdc) {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        long left = (xs1 < xs2) ? xs1 : xs2;
        long top = (ys1 < ys2) ? ys1 : ys2;
        long right = (xs1 > xs2) ? xs1 : xs2;
        long bottom = (ys1 > ys2) ? ys1 : ys2;

        Rectangle(hdc, left, top, right, bottom);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
};

class EllipseShape : public virtual Shape {
public:
    void Show(HDC hdc) override {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));

        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        long rx = std::labs(xs2 - xs1);
        long ry = std::labs(ys2 - ys1);

        Ellipse(hdc, xs1 - rx, ys1 - ry, xs1 + rx, ys1 + ry);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hBrush);
        DeleteObject(hPen);
    }
};

class LineOOShape : public LineShape, public EllipseShape {
public:
    void Show(HDC hdc) override {
        LineShape::Show(hdc);

        long r = 5;
        long orig_xs1 = xs1, orig_ys1 = ys1, orig_xs2 = xs2, orig_ys2 = ys2;

        Set(orig_xs1, orig_ys1, orig_xs1 + r, orig_ys1 + r);
        EllipseShape::Show(hdc);

        Set(orig_xs2, orig_ys2, orig_xs2 + r, orig_ys2 + r);
        EllipseShape::Show(hdc);

        Set(orig_xs1, orig_ys1, orig_xs2, orig_ys2);
    }
};

class CubeShape : public LineShape, public RectShape {
public:
    void Show(HDC hdc) override {
        long dx = (xs2 - xs1) / 3;
        long dy = (ys2 - ys1) / 3;

        long orig_xs1 = xs1, orig_ys1 = ys1, orig_xs2 = xs2, orig_ys2 = ys2;

        Set(orig_xs1 + dx, orig_ys1 - dy, orig_xs2 + dx, orig_ys2 - dy);
        ShowBorderOnly(hdc);

        Set(orig_xs1, orig_ys1, orig_xs2, orig_ys2);
        ShowBorderOnly(hdc);

        Set(orig_xs1, orig_ys1, orig_xs1 + dx, orig_ys1 - dy); LineShape::Show(hdc);
        Set(orig_xs2, orig_ys1, orig_xs2 + dx, orig_ys1 - dy); LineShape::Show(hdc);
        Set(orig_xs1, orig_ys2, orig_xs1 + dx, orig_ys2 - dy); LineShape::Show(hdc);
        Set(orig_xs2, orig_ys2, orig_xs2 + dx, orig_ys2 - dy); LineShape::Show(hdc);

        Set(orig_xs1, orig_ys1, orig_xs2, orig_ys2);
    }
};