// petzold chapter 7 p263
// checker4 -- mouse hit-test demo program no. 4

#include <Windows.h>

#define DIVISIONS 5

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK ChildWndProc(HWND, UINT, WPARAM, LPARAM);

// In CHECKER4, the global variable idFocus is used to save the child ID number
// of the window that currently has the input focus.
int idFocus = 0;
TCHAR szChildClass[] = TEXT("Checker4_Child");

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("Checker4");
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

    wndclass.lpfnWndProc = ChildWndProc;
    wndclass.cbWndExtra = sizeof(long);
    wndclass.hIcon = NULL;
    wndclass.lpszClassName = szChildClass;

    RegisterClass(&wndclass);

    hwnd = CreateWindow(szAppName, TEXT("Checker4 Mouse Hit-Test Demo"),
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
                hwndChild[x][y] = CreateWindow
                    (szChildClass, NULL,
                     WS_CHILDWINDOW | WS_VISIBLE,
                     0, 0, 0, 0,
                     hwnd,
                     (HMENU)(y << 8 | x),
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

    case WM_SETFOCUS:
        // On set-focus message, set focus to child window
        
        // Child windows don't automatically get the input focus when you click
        // on them with the mouse. Thus, the parent window in CHECKER4
        // processes the WM_SETFOCUS message by calling
        // SetFocus(GetDlgItem(hwnd, idFocus)); thus setting the input focus to
        // one of the child windows.
        SetFocus(GetDlgItem(hwnd, idFocus));
        return 0;

    case WM_KEYDOWN:
        // In a manner similar to CHECKER2, this program obtains the x and y
        // coordinates of the child window with the input focus and changes
        // them based on the particular cursor key being pressed. The input
        // focus is then set to the new child window with a call to SetFocus.

        // On key-down message, possibly change the focus window
        x = idFocus & 0xFF;
        y = idFocus >> 8;

        switch (wParam) {
        case VK_UP:
            y--;
            break;
        case VK_DOWN:
            y++;
            break;
        case VK_LEFT:
            x--;
            break;
        case VK_RIGHT:
            x++;
            break;
        case VK_HOME:
            x = y = 0;
            break;
        case VK_END:
            x = y = DIVISIONS - 1;
            break;
        default:
            return 0;
        }

        x = (x + DIVISIONS) % DIVISIONS;
        y = (y + DIVISIONS) % DIVISIONS;

        idFocus = y << 8 | x;

        SetFocus(GetDlgItem(hwnd, idFocus));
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

    // ChildWndProc also processes WM_KEYDOWN messages. For anything but the
    // Spacebar and Return keys, the WM_KEYDOWN message is sent to the parent
    // window. Otherwise, the window procedure does the same thing as a
    // WM_LBUTTONDOWN message.

    case WM_KEYDOWN:
        // Send most key presses to the parent window
        if (wParam != VK_RETURN && wParam != VK_SPACE) {
            SendMessage(GetParent(hwnd), message, wParam, lParam);
            return 0;
        }
        // For Return and Space, fall through to toggle the square

    case WM_LBUTTONDOWN:
        SetWindowLong(hwnd, 0, 1 ^ GetWindowLong(hwnd, 0));
        SetFocus(hwnd);
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;

    // For focus messages, invalidate the window for repaint

    // ChildWndProc processes both WM_SETFOCUS and WM_KILLFOCUS messages. For
    // WM_SETFOCUS, it saves the child window ID receiving the input focus in
    // the global variable idFocus. For both messages, the window is
    // invalidated, generating a WM_PAINT message.

    case WM_SETFOCUS:
        idFocus = GetWindowLong(hwnd, GWL_ID);
        // Fall through

    case WM_KILLFOCUS:
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        GetClientRect(hwnd, &rect);
        Rectangle(hdc, 0, 0, rect.right, rect.bottom);

        // Draw the "x" mark
        if (GetWindowLong(hwnd, 0)) {
            MoveToEx(hdc, 0, 0, NULL);
            LineTo(hdc, rect.right, rect.bottom);
            MoveToEx(hdc, 0, rect.bottom, NULL);
            LineTo(hdc, rect.right, 0);
        }

        // If the WM_PAINT message is drawing the child window with the input
        // focus, it draws a rectangle with a PS_DASH pen style to indicate
        // that the window has the input focus.

        // Draw the "focus" rectangle
        if (hwnd == GetFocus()) {
            rect.left += rect.right / 10;
            rect.right -= rect.left;
            rect.top += rect.bottom / 10;
            rect.bottom -= rect.top;

            SelectObject(hdc, GetStockObject(NULL_BRUSH));
            SelectObject(hdc, CreatePen(PS_DASH, 0, 0));
            Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
            DeleteObject(SelectObject(hdc, GetStockObject(BLACK_PEN)));
        }

        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
