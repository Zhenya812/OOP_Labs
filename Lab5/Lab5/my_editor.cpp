#include "my_editor.h"

MyEditor* MyEditor::p_instance = nullptr;

MyEditor::MyEditor() : shapeCount(0), pCurrentShape(nullptr), isDrawing(false), xstart(0), ystart(0), xend(0), yend(0) {
    for (int i = 0; i < MAX_SHAPES; i++) pshapes[i] = nullptr;
}

MyEditor* MyEditor::getInstance() {
    if (!p_instance) {
        p_instance = new MyEditor();
    }
    return p_instance;
}

MyEditor::~MyEditor() {
    for (int i = 0; i < shapeCount; i++) {
        if (pshapes[i]) delete pshapes[i];
    }
    if (pCurrentShape) delete pCurrentShape;
}

void MyEditor::Start(Shape* pNewShape) {
    if (pCurrentShape) delete pCurrentShape;
    pCurrentShape = pNewShape;
}

void MyEditor::DrawRubber(HWND hWnd) {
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

void MyEditor::SaveShapeToFile(const wchar_t* name, long x1, long y1, long x2, long y2) {
    FILE* fout = nullptr;
    if (_wfopen_s(&fout, L"objects.txt", L"a, ccs=UTF-8") == 0 && fout) {
        fwprintf(fout, L"%s\t%ld\t%ld\t%ld\t%ld\n", name, x1, y1, x2, y2);
        fclose(fout);
    }
}

void MyEditor::OnLBdown(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    xstart = xend = pt.x;
    ystart = yend = pt.y;
    isDrawing = true;

    DrawRubber(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    DrawRubber(hWnd);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x; yend = pt.y;

    DrawRubber(hWnd);
}

void MyEditor::OnLBup(HWND hWnd, MyTable* pTable) {
    if (!isDrawing) return;

    DrawRubber(hWnd);
    isDrawing = false;

    if (pCurrentShape && shapeCount < MAX_SHAPES) {
        pCurrentShape->Set(xstart, ystart, xend, yend);
        pshapes[shapeCount++] = pCurrentShape;

        const wchar_t* shapeName = L"Невідома";
        Shape* pNextShape = nullptr;

        if (dynamic_cast<PointShape*>(pCurrentShape)) { shapeName = L"Крапка"; pNextShape = new PointShape(); }
        else if (dynamic_cast<LineOOShape*>(pCurrentShape)) { shapeName = L"Лінія з кружечками"; pNextShape = new LineOOShape(); }
        else if (dynamic_cast<CubeShape*>(pCurrentShape)) { shapeName = L"Куб"; pNextShape = new CubeShape(); }
        else if (dynamic_cast<LineShape*>(pCurrentShape)) { shapeName = L"Лінія"; pNextShape = new LineShape(); }
        else if (dynamic_cast<RectShape*>(pCurrentShape)) { shapeName = L"Прямокутник"; pNextShape = new RectShape(); }
        else if (dynamic_cast<EllipseShape*>(pCurrentShape)) { shapeName = L"Еліпс"; pNextShape = new EllipseShape(); }

        if (pTable) pTable->AddRow(shapeName, xstart, ystart, xend, yend);
        SaveShapeToFile(shapeName, xstart, ystart, xend, yend);

        pCurrentShape = pNextShape;
    }

    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd, HDC hdc) {
    for (int i = 0; i < shapeCount; i++) {
        if (pshapes[i]) pshapes[i]->Show(hdc);
    }
}