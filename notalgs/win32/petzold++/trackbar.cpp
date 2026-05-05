// not petzold
#include <Windows.h>
#include <commctrl.h> // TRACKBAR_CLASS
#include <uxtheme.h> // SetWindowTheme
#pragma comment(lib, "uxtheme.lib")

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("TrackbarDemo");
    HWND hwnd;
    MSG msg;
    WNDCLASS wndclass;

    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.lpfnWndProc = WndProc;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.hInstance = hInstance;
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.lpszMenuName = NULL;
    wndclass.lpszClassName = szAppName;

    if (!RegisterClass(&wndclass)) {
        MessageBox(NULL, TEXT("This program requires Windows NT!"),
                   szAppName, MB_ICONERROR);
        return 0;
    }

    hwnd = CreateWindow(szAppName, TEXT("Trackbar Demo"),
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
    HDC hdc;
    PAINTSTRUCT ps;
    RECT rc;

    switch (message) {
    case WM_CREATE:
        hwnd = CreateWindow
        (TRACKBAR_CLASS, L"",
         WS_CHILD | WS_VISIBLE | TBS_BOTH | TBS_FIXEDLENGTH,
         10, 10, 400, 50,
         hwnd, (HMENU)-1, ((LPCREATESTRUCT)lParam)->hInstance, nullptr);

        SetWindowTheme(hwnd, L" ", L" ");

        // set_trackbar_size(hwnd, 15);
        SendMessage(hwnd, TBM_SETTHUMBLENGTH,
                static_cast<WPARAM>(15),
                static_cast<LPARAM>(0));

        // set_trackbar_range(hwnd, 0, 2);
        SendMessage(hwnd, TBM_SETRANGE,
                    static_cast<WPARAM>(true),
                    static_cast<LPARAM>(MAKELONG(0, 2)));

        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
