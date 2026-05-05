// petzold chapter 7 p255
// checker2 -- mouse hit-test demo program no. 2

#include <Windows.h>

#define DIVISIONS 5

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("Checker2");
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

    hwnd = CreateWindow(szAppName, TEXT("Checker2 Mouse Hit-Test Demo"),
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
    static BOOL fState[DIVISIONS][DIVISIONS];
    static int cxBlock, cyBlock;
    HDC hdc;
    int x, y;
    PAINTSTRUCT ps;
    POINT point;
    RECT rect;

    switch (message) {
    case WM_SIZE:
        // All 25 rectangles drawn by the program have the same width and the
        // same height. These width and height values are stored in cxBlock and
        // cyBlock, which are recalculated whenever the size of the client area
        // changes.
        cxBlock = LOWORD(lParam) / DIVISIONS;
        cyBlock = HIWORD(lParam) / DIVISIONS;
        return 0;

    case WM_SETFOCUS:
        ShowCursor(TRUE);
        return 0;

    case WM_KILLFOCUS:
        ShowCursor(FALSE);
        return 0;

    case WM_KEYDOWN:
        // The WM_KEYDOWN logic in CHECKER2 determines the position of the
        // cursor using GetCursorPos, converts the screen coordinates to
        // client-area coordinates using ScreenToClient, and divides the
        // coordinates by the width and height of the rectangular block. This
        // produces x and y values that indicate the position of the rectangle
        // in the 5-by-5 array. The mouse cursor might or might not be in the
        // client area when a key is pressed, so x and y must be passed through
        // the min and max macros to ensure that they range from 0 through 4.
        GetCursorPos(&point);
        ScreenToClient(hwnd, &point);
        x = max(0, min(DIVISIONS - 1, point.x / cxBlock));
        y = max(0, min(DIVISIONS - 1, point.y / cyBlock));

        // For arrow keys, CHECKER2 increments or decrements x and y
        // appropriately. If the key is the Enter key or the Spacebar, CHECKER2
        // uses SendMessage to send a WM_LBUTTONDOWN message to itself.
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
        case VK_RETURN:
        case VK_SPACE:
            SendMessage(hwnd, WM_LBUTTONDOWN, MK_LBUTTON,
                        MAKELONG(x * cxBlock, y * cyBlock));
            break;
        }

        // The WM_KEYDOWN logic finishes by calculating client-area coordinates
        // that point to the center of the rectangle, converting to screen
        // coordinates using ClientToScreen, and setting the cursor position
        // using SetCursorPos.

        x = (x + DIVISIONS) % DIVISIONS;
        y = (y + DIVISIONS) % DIVISIONS;

        point.x = x * cxBlock + cxBlock / 2;
        point.y = y * cyBlock + cyBlock / 2;

        ClientToScreen(hwnd, &point);
        SetCursorPos(point.x, point.y);
        return 0;

    case WM_LBUTTONDOWN:
        // The WM_LBUTTONDOWN logic uses the mouse coordinates to determine
        // which rectangle has been clicked. It flags the current state of the
        // rectangle in the array fState and invalidates the rectangle to
        // generate a WM_PAINT message.
        x = LOWORD(lParam) / cxBlock;
        y = HIWORD(lParam) / cyBlock;

        if (x < DIVISIONS && y < DIVISIONS) {
            fState[x][y] ^= 1;

            rect.left = x * cxBlock;
            rect.top = y * cyBlock;
            rect.right = (x + 1) * cxBlock;
            rect.bottom = (y + 1) * cyBlock;

            InvalidateRect(hwnd, &rect, FALSE);
        } else
            MessageBeep(0);
        // ^ If the width or height of the client area is not evenly divisible
        // by five, a small strip of client area at the left or bottom will not
        // be covered by a rectangle. For error processing, CHECKER1 responds
        // to a mouse click in this area by calling MessageBeep.
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        // When CHECKER1 receives a WM_PAINT message, it repaints the entire
        // client area by drawing rectangles using the GDI Rectangle
        // function. If the fState value is set, CHECKER1 draws two lines using
        // the MoveToEx and LineTo functions. During WM_PAINT processing,
        // CHECKER1 does not check whether each rectangular area lies within
        // the invalid rectangle, but it could. One method for checking
        // validity involves building a RECT structure for each rectangular
        // block within the loop (using the same formulas as in the
        // WM_LBUTTONDOWN logic) and checking whether that rectangle intersects
        // the invalid rectangle (available as ps.rcPaint) by using the
        // function IntersectRect.

        for (x = 0; x < DIVISIONS; x++)
            for (y = 0; y < DIVISIONS; y++) {
                Rectangle(hdc, x * cxBlock, y * cyBlock,
                          (x + 1) * cxBlock, (y + 1) * cyBlock);

                if (fState[x][y]) {
                    MoveToEx(hdc, x * cxBlock, y * cyBlock, NULL);
                    LineTo(hdc, (x+1) * cxBlock, (y+1) * cyBlock);
                    MoveToEx(hdc, x * cxBlock, (y+1) * cyBlock, NULL);
                    LineTo(hdc, (x+1) * cxBlock, y * cyBlock);
                }
            }

        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
