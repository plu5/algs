// petzold chapter 7 p259
// checker3 -- mouse hit-test demo program no. 3

// This version of the program creates 25 child windows to process mouse clicks. It does not have a keyboard interface, but one could be added as I'll demonstrate in CHECKER4 later in this chapter.

#include <Windows.h>

#define DIVISIONS 5

// WndProc is still the window procedure for the main (or parent)
// window. ChildWndProc is the window procedure for the 25 child windows. Both
// window procedures must be defined as CALLBACK functions.
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK ChildWndProc(HWND, UINT, WPARAM, LPARAM);

// Because a window procedure is associated with a particular window class
// structure that you register with Windows by calling the RegisterClass
// function, CHECKER3 requires two window classes. The first window class is
// for the main window and has the name "Checker3". The second window class is
// given the name "Checker3_Child".
TCHAR szChildClass[] = TEXT("Checker3_Child");

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("Checker3");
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

    // CHECKER3 registers both window classes in the WinMain function. After
    // registering the normal window class, CHECKER3 simply reuses most of the
    // fields in the wndclass structure for registering the Checker3_Child
    // class. Four fields, however, are set to different values for the child
    // window class:
    // 1. The lpfnWndProc field is set to ChildWndProc, the window procedure
    //    for the child window class.
    wndclass.lpfnWndProc = ChildWndProc;
    // 2. The cbWndExtra field is set to 4 bytes or, more precisely,
    //    sizeof(long). This field tells Windows to reserve 4 bytes of extra
    //    space in an internal structure that Windows maintains for each window
    //    based on this window class. You can use this space to store
    //    information that might be different for each window.
    wndclass.cbWndExtra = sizeof(long);
    // 3. The hIcon field is set to NULL because child windows such as the ones
    //    in CHECKER3 do not require icons.
    wndclass.hIcon = NULL;
    // 4. The pszClassName field is set to "Checker3_Child", the name of the
    //    class.
    wndclass.lpszClassName = szChildClass;

    RegisterClass(&wndclass);

    // The CreateWindow call in WinMain creates the main window based on the
    // Checker3 class. This is normal. However, when WndProc receives a
    // WM_CREATE message, it calls CreateWindow 25 times to create 25 child
    // windows based on the Checker3_Child class.
    hwnd = CreateWindow(szAppName, TEXT("Checker3 Mouse Hit-Test Demo"),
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
    static HWND hwndChild[DIVISIONS][DIVISIONS];
    int cxBlock, cyBlock, x, y;

    switch (message) {
    case WM_CREATE:
        for (x = 0; x < DIVISIONS; x++)
            for (y = 0; y < DIVISIONS; y++)
                // Each child window has a different window handle that is
                // stored in the hwndChild array.
                hwndChild[x][y] = CreateWindow
                    (szChildClass, NULL,
                     WS_CHILDWINDOW | WS_VISIBLE,
                     // Normally, the position and size parameters are required
                     // for child window, but in CHECKER3 the child windows are
                     // positioned and sized later in WndProc.
                     0, 0, 0, 0,
                     // The parent window handle is NULL for the main window
                     // because it is the parent. The parent window handle is
                     // required when using the CreateWindow call to create a
                     // child window.
                     hwnd,
                     // The main window doesn't have a menu, so that parameter
                     // is NULL. For child windows, the same parameter is
                     // called a "child ID" or a "child windows ID." This is a
                     // number that uniquely identifies the child window. The
                     // child ID becomes much more important when working with
                     // child window controls in dialog boxes, as we'll see in
                     // Chapter 11. For CHECKER3, I've simply set the child ID
                     // to a number that is a composite of the x and y
                     // positions that each child window occupies in the 5-by-5
                     // array within the main window.
                     (HMENU)(y << 8 | x),
                     // The CreateWindow function requires an instance
                     // handle. Within WinMain, the instance handle is easily
                     // available because it is a parameter to WinMain. When
                     // the child window is created, CHECKER3 must use
                     // GetWindowLong to extract the hInstance value from the
                     // structure that Windows maintains for the
                     // window. (Rather than use GetWindowLong, I could have
                     // saved the value of hInstance in a global variable and
                     // used it directly.)
                     // PNote: in the book he uses GWL_HINSTANCE, but it's
                     // undefined in x64
                     (HINSTANCE)GetWindowLong(hwnd, GWLP_HINSTANCE),
                     NULL);
        return 0;

    case WM_SIZE:
        // All 25 rectangles drawn by the program have the same width and the
        // same height. These width and height values are stored in cxBlock and
        // cyBlock, which are recalculated whenever the size of the client area
        // changes.
        cxBlock = LOWORD(lParam) / DIVISIONS;
        cyBlock = HIWORD(lParam) / DIVISIONS;
        // When WndProc receives a WM_SIZE message, it calls MoveWindow for
        // each of the 25 child windows. The parameters to MoveWindow indicate
        // the upper left corner of the child window relative to the parent
        // window client-area coordinates, the width and height of the child
        // window, and whether the child window needs repainting.
        for (x = 0; x < DIVISIONS; x++)
            for (y = 0; y < DIVISIONS; y++)
                MoveWindow(hwndChild[x][y],
                           x * cxBlock, y * cyBlock,
                           cxBlock, cyBlock, TRUE);
        return 0;

    case WM_LBUTTONDOWN:
        MessageBeep(0);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}

LRESULT CALLBACK ChildWndProc(HWND hwnd, UINT message,
                              WPARAM wParam, LPARAM lParam) {
    HDC hdc;
    PAINTSTRUCT ps;
    RECT rect;

    // This window procedure processes messages for all 25 child windows. The
    // hwnd parameter to ChildWndProc is the handle to the child window
    // receiving the message. When ChildWndProc processes a WM_CREATE message
    // (which will happen 25 times because there are 25 child windows), it uses
    // SetWindowWord to store a 0 in the extra area reserved within the window
    // structure. (Recall that we reserved this space by using the cbWndExtra
    // field when defining the window class.) ChildWndProc uses this value to
    // store the current state (X or no X) of the rectangle. When the child
    // window is clicked, the WM_LBUTTONDOWN logic simply flips the value of
    // this integer (from 0 to 1 or from 1 to 0) and invalidates the entire
    // child window. This area is the rectangle being clicked. The WM_PAINT
    // processing is trivial because the size of the rectangle it draws is the
    // same size as its client area.

    switch (message) {
    case WM_CREATE:
        SetWindowLong(hwnd, 0, 0); // on/off flag
        return 0;

    case WM_LBUTTONDOWN:
        SetWindowLong(hwnd, 0, 1 ^ GetWindowLong(hwnd, 0));
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        GetClientRect(hwnd, &rect);
        Rectangle(hdc, 0, 0, rect.right, rect.bottom);

        if (GetWindowLong(hwnd, 0)) {
            MoveToEx(hdc, 0, 0, NULL);
            LineTo(hdc, rect.right, rect.bottom);
            MoveToEx(hdc, 0, rect.bottom, NULL);
            LineTo(hdc, rect.right, 0);
        }

        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
