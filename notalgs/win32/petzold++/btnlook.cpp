// btnlook - button look program
// petzold chapter 9 p311
#include <Windows.h>

// The button window styles all begin with the letters BS, which stand for
// "button style."
struct {
    int iStyle;
    const TCHAR* szText;
} button[] = {
    BS_PUSHBUTTON, TEXT("PUSHBUTTON"),
    BS_DEFPUSHBUTTON, TEXT("DEFPUSHBUTTON"),
    BS_CHECKBOX, TEXT("CHECKBOX"),
    BS_AUTOCHECKBOX, TEXT("AUTOCHECKBOX"),
    BS_RADIOBUTTON, TEXT("RADIOBUTTON"),
    BS_3STATE, TEXT("3STATE"),
    BS_AUTO3STATE, TEXT("AUTO3STATE"),
    BS_GROUPBOX, TEXT("GROUPBOX"),
    BS_AUTORADIOBUTTON, TEXT("AUTORADIO"),
    BS_OWNERDRAW, TEXT("OWNERDRAW")
};

#define NUM (sizeof button / sizeof button[0])

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("BtnLook");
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

    hwnd = CreateWindow(szAppName, TEXT("Button Look"),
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
    static HWND hwndButton[NUM];
    static RECT rect;
    static TCHAR
        szTop[]    = TEXT("message           wParam      lParam"),
        szUnd[]    = TEXT("_______           ______      ______"),
        szFormat[] = TEXT("%-16s%04X-%04X   %04X-%04X"),
        szBuffer[50];
    static int cxChar, cyChar;
    HDC hdc;
    PAINTSTRUCT ps;
    int i;

    switch (message) {
    case WM_CREATE:
        // Notice that I'm using a function named GetDialogBaseUnits to obtain
        // the width and height of the characters in the default font. This is
        // the function that dialog boxes use to obtain text dimensions. The
        // function returns a 32-bit value comprising a width in the low word
        // and a height in the high word. While GetDialogBaseUnits returns
        // roughly the same values as can be obtained from the GetTextMetrics
        // function, it's somewhat easier to use and will ensure more
        // consistency with controls in dialog boxes.
        cxChar = LOWORD(GetDialogBaseUnits());
        cyChar = HIWORD(GetDialogBaseUnits());

        // The 10 button child windows are created in a for loop during
        // WM_CREATE message processing in WndProc.
        for (i = 0; i < NUM; i++)
            hwndButton[i] = CreateWindow
                (
                 // Class name (predefined)
                 TEXT("button"), 
                 // Window text (caption)
                 button[i].szText,
                 // Window style. WS_CHILD, WS_VISIBLE, and one of the 10
                 // button styles (BS_PUSHBUTTON, BS_DEFPUSHBUTTON, and so
                 // forth) that are defined in the button structure.
                 WS_CHILD | WS_VISIBLE | button[i].iStyle,
                 // X position, Y position (relative to
                 // parent top left corner)
                 cxChar, cyChar * (1 + 2 * i),
                 // Width, height. A push button looks best when its height is
                 // 7/4 times the height of a text character.
                 20 * cxChar, 7 * cyChar / 4,
                 // Parent window
                 hwnd,
                 // Child window ID. Should be unique for each window. This ID
                 // helps your window procedure identify the child window when
                 // processing WM_COMMAND messages from it. Notice that the
                 // child window ID is passed in the CreateWindow parameter
                 // normally used to specify the program's menu, so it must be
                 // cast to an HMENU.
                 (HMENU)i,
                 // Instance handle. We're taking advantage of the fact that
                 // during a WM_CREATE message lParam is actually a pointer to
                 // a structure of type CREATESTRUCT ("creation structure")
                 // that has a member hInstance. So we cast lParam into a
                 // pointer to a CREATESTRUCT structure and get hInstance out.
                 ((LPCREATESTRUCT)lParam)->hInstance,
                 // Extra parameters
                 NULL);

        // After the CreateWindow call, we needn't do anything more with these
        // child windows. The button window procedure within Windows maintains
        // the buttons for us and handles all repainting jobs. (The exception
        // is the button with the BS_OWNERDRAW style; as I'll discuss later,
        // this button style requires the program to draw the button.) At the
        // program's termination, Windows destroys these child windows when the
        // parent window is destroyed.

        return 0;

    case WM_SIZE:
        rect.left = 24 * cxChar;
        rect.top = 2 * cyChar;
        rect.right = LOWORD(lParam);
        rect.bottom = HIWORD(lParam);
        return 0;

    case WM_PAINT:
        InvalidateRect(hwnd, &rect, TRUE);

        hdc = BeginPaint(hwnd, &ps);
        SelectObject(hdc, GetStockObject(SYSTEM_FIXED_FONT));
        SetBkMode(hdc, TRANSPARENT);

        TextOut(hdc, 24 * cxChar, cyChar, szTop, lstrlen(szTop));
        TextOut(hdc, 24 * cxChar, cyChar, szUnd, lstrlen(szUnd));

        EndPaint(hwnd, &ps);
        return 0;

    case WM_DRAWITEM:
        // The button with the style BS_OWNERDRAW is displayed only with a
        // background shading because this is a style of button that the
        // program is responsible for drawing. The button indicates it needs
        // drawing by WM_DRAWITEM messages containing an lParam message
        // parameter that is a pointer to a structure of type DRAWITEMSTRUCT.
    case WM_COMMAND: // clicked buttons send this message
        ScrollWindow(hwnd, 0, -cyChar, &rect, &rect);

        hdc = GetDC(hwnd);
        SelectObject(hdc, GetStockObject(SYSTEM_FIXED_FONT));

        // TNLOOK traps the WM_COMMAND message and displays the values of
        // wParam and lParam.
        TextOut(hdc, 24 * cxChar, cyChar * (rect.bottom / cyChar - 1),
                szBuffer,
                wsprintf(szBuffer, szFormat,
                         message == WM_DRAWITEM ? TEXT("WM_DRAWITEM") :
                                                  TEXT("WM_COMMAND"),
                         HIWORD(wParam), LOWORD(wParam),
                         HIWORD(lParam), LOWORD(lParam)));

        ReleaseDC(hwnd, hdc);
        ValidateRect(hwnd, &rect);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
