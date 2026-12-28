#pragma once
#include <windows.h>
#include <cstdio>
#include "shape.h"
#include "my_table.h"

#define MAX_SHAPES 116

class MyEditor {
private:
    static MyEditor* p_instance;

    Shape* pshapes[MAX_SHAPES];
    int shapeCount;
    Shape* pCurrentShape;
    bool isDrawing;

    long xstart, ystart, xend, yend;

    MyEditor();
    void DrawRubber(HWND hWnd);
    void SaveShapeToFile(const wchar_t* name, long x1, long y1, long x2, long y2);

public:
    static MyEditor* getInstance();
    ~MyEditor();

    void Start(Shape* pNewShape);
    void OnLBdown(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnLBup(HWND hWnd, MyTable* pTable);
    void OnPaint(HWND hWnd, HDC hdc);
};