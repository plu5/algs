/*------------------------------------------
  ICONDEMO.C -- Icon Demonstration Program
  (c) Charles Petzold, 1998

  Depends on:
  * icondemo.rc and resource.h, created by creating a resource script
    named 'icondemo' in Visual Studio
  * An icon with filename icondemo.ico and identifier IDI_ICON added to
    icondemo.rc

  icondemo.rc is the resource script, and resource.h is a header file that will
  allow the C source code file and the resource script to refer to the same
  defined identifiers.

  When you run ICONDEMO, the program's icon is displayed in the upper left
  corner of the title bar and in the taskbar. If you add the program to the
  Start Menu, or if you add a shortcut on your desktop, you'll see the icon
  there as well. ICONDEMO also displays the icon in its client area, repeated
  horizontally and vertically.

  plu5 2024 modifications: formatting, extra comments, code changes:
  * GetStockObject(WHITE_BRUSH) -> (HBRUSH)GetStockObject(WHITE_BRUSH)
  ------------------------------------------*/
#include <windows.h>
#include "resource.h"

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   PSTR szCmdLine, int iCmdShow) {
    TCHAR szAppName[] = TEXT("IconDemo");
    HWND hwnd;
    MSG msg;
    WNDCLASS wndclass;

    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.lpfnWndProc = WndProc;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.hInstance = hInstance;
    // Note difference from how icon is loaded in previous programs:
    // wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.lpszMenuName = NULL;
    wndclass.lpszClassName = szAppName;

    if (!RegisterClass(&wndclass)) {
        MessageBox(NULL, TEXT("This program requires Windows NT!"),
                   szAppName, MB_ICONERROR);
        return 0;
    }

    hwnd = CreateWindow(szAppName, TEXT("Icon Demo"),
                        WS_OVERLAPPEDWINDOW,
                        CW_USEDEFAULT, CW_USEDEFAULT,
                        CW_USEDEFAULT, CW_USEDEFAULT,
                        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, iCmdShow);
    UpdateWindow(hwnd);

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message,
                         WPARAM wParam, LPARAM lParam) {
    static HICON hIcon;
    static int cxIcon, cyIcon, cxClient, cyClient;
    HDC hdc;
    HINSTANCE hInstance;
    PAINTSTRUCT ps;
    int x, y;

    switch (message) {
    case WM_CREATE:
        hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
        // Obtain a handle to the icon
        hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON));
        // Obtain size of icon
        cxIcon = GetSystemMetrics(SM_CXICON);
        cyIcon = GetSystemMetrics(SM_CYICON);
        return 0;

    case WM_SIZE:
        cxClient = LOWORD(lParam);
        cyClient = HIWORD(lParam);
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        for (y = 0; y < cyClient; y += cyIcon)
            for (x = 0; x < cxClient; x += cxIcon)
                // Display icon at (x, y)
                DrawIcon(hdc, x, y, hIcon);

        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
