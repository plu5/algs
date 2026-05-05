// digclock -- digital clock
// displays the current time using aa simulated LED-like 7-segment display.
// petzold chapter 8 p295
#include <Windows.h>

#define ID_TIMER 1

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("DigClock");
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

    hwnd = CreateWindow(szAppName, TEXT("Beeper2 Timer Demo"),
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

void DisplayDigit(HDC hdc, int iNumber) {
    // defines two arrays. The fSevenSegment array has 7 BOOL values for each
    // of the 10 decimal digits from 0 through 9. These values indicate which
    // of the segments are illuminated (a 1 value) and which are not (a 0
    // value). In this array, the 7 segments are ordered from top to bottom and
    // from left to right. Each of the 7 segments is a 6-sided polygon. The
    // ptSegment array is an array of POINT structures indicating the graphical
    // coordinates of each point in each of the 7 segments.

    static BOOL fSevenSegment[10][7] = {
        1, 1, 1, 0, 1, 1, 1, // 0
        0, 0, 1, 0, 0, 1, 0, // 1
        1, 0, 1, 1, 1, 0, 1, // 2
        1, 0, 1, 1, 0, 1, 1, // 3
        0, 1, 1, 1, 0, 1, 0, // 4
        1, 1, 0, 1, 0, 1, 1, // 5
        1, 1, 0, 1, 1, 1, 1, // 6
        1, 0, 1, 0, 0, 1, 0, // 7
        1, 1, 1, 1, 1, 1, 1, // 8
        1, 1, 1, 1, 0, 1, 1}; // 9
    static POINT ptSegment[7][6] = {
        7, 6, 11, 2, 31, 2, 35, 6, 31, 10, 11, 10,
        6, 7, 10, 11, 10, 31, 6, 35, 2, 31, 2, 11,
        36, 7, 40, 11, 40, 31, 36, 35, 32, 31, 32, 11,
        7, 36, 11, 32, 31, 32, 35, 36, 31, 40, 11, 40,
        6, 37, 10, 41, 10, 61, 6, 65, 2, 61, 2, 41,
        36, 37, 40, 41, 40, 61, 36, 65, 32, 61, 32, 41,
        7, 66, 11, 62, 31, 62, 35, 66, 31, 70, 11, 70};
    int iSeg;

    for (iSeg = 0; iSeg < 7; iSeg++)
        if (fSevenSegment[iNumber][iSeg])
            Polygon(hdc, ptSegment[iSeg], 6);
}

void DisplayTwoDigits (HDC hdc, int iNumber, BOOL fSuppress) {
    // calls DisplayDigit twice, and after each time calls OffsetWindowOrgEx to
    // move the window origin 42 units to the right. Similarly, the
    // DisplayColon function moves the window origin 12 units to the right
    // after drawing the colon. In this way, the functions can use the same
    // coordinates for the digits and colons, regardless of where the object is
    // to appear within the window.
    if (!fSuppress || (iNumber / 10 != 0))
        DisplayDigit(hdc, iNumber / 10);
    OffsetWindowOrgEx(hdc, -42, 0, NULL);
    DisplayDigit(hdc, iNumber % 10);
    OffsetWindowOrgEx(hdc, -42, 0, NULL);
}

void DisplayColon (HDC hdc) {
    // draws the colons that separate the hour and minutes, and the minutes and
    // seconds. The digits are 42 units wide and the colons are 12 units wide,
    // so with 6 digits and 2 colons, the total width is 276 units, which is
    // the size used in the SetWindowExtEx call.

    POINT ptColon[2][4] = {
        2, 21, 6, 17, 10, 21, 6, 25,
        2, 51, 6, 47, 10, 51, 6, 55};

    Polygon(hdc, ptColon[0], 4);
    Polygon(hdc, ptColon[1], 4);

    OffsetWindowOrgEx(hdc, -12, 0, NULL);
}

void DisplayTime (HDC hdc, BOOL f24Hour, BOOL fSuppress) {
    SYSTEMTIME st;

    GetLocalTime(&st);

    if (f24Hour)
        DisplayTwoDigits(hdc, st.wHour, fSuppress);
    else
        DisplayTwoDigits(hdc, (st.wHour %= 12) ? st.wHour : 12, fSuppress);

    DisplayColon(hdc);
    DisplayTwoDigits(hdc, st.wMinute, FALSE);
    DisplayColon(hdc);
    DisplayTwoDigits(hdc, st.wSecond, FALSE);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message,
                         WPARAM wParam, LPARAM lParam) {
    static BOOL f24Hour, fSuppress;
    static HBRUSH hBrushRed;
    static int cxClient, cyClient;
    HDC hdc;
    PAINTSTRUCT ps;
    TCHAR szBuffer[2];

    switch (message) {
    case WM_CREATE:
        hBrushRed = CreateSolidBrush(RGB(255, 0, 0));
        SetTimer(hwnd, ID_TIMER, 1000, NULL); // 1-second timer

        // fall through

    case WM_SETTINGCHANGE:
        // If the user changes any system setting, the WM_SETTINGCHANGE message
        // is broadcast to all applications

        // time in a 12-hour or 24-hour format
        GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_ITIME, szBuffer, 2);
        f24Hour = (szBuffer[0] == '1');

        // suppressing the leftmost hours digit if it's 0
        GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_ITLZERO, szBuffer, 2);
        fSuppress = (szBuffer[0] == '0');

        InvalidateRect(hwnd, NULL, TRUE);
        return 0;

    case WM_SIZE:
        cxClient = LOWORD(lParam);
        cyClient = HIWORD(lParam);
        return 0;

    case WM_TIMER:
        // Invalidates the entire window. Aesthetically, this is not the best
        // approach because it means that the entire window will be erased and
        // redrawn every second, sometimes causing flickering in the display. A
        // better solution is to invalidate only those parts of the window that
        // need updating based on the current time. The logic to do this is
        // rather messy, however.
        InvalidateRect(hwnd, NULL, TRUE);

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        // Invalidating the window during the WM_TIMER message forces all the
        // program's real activity into WM_PAINT. DIGCLOCK begins the WM_PAINT
        // message by setting the mapping mode to MM_ISOTROPIC. Thus, DIGCLOCK
        // will use arbitrarily scaled axes that are equal in the horizontal
        // and vertical directions. These axes (set by a call to
        // SetWindowExtEx) are 276 units horizontally by 72 units
        // vertically. Of course, these axes seem quite arbitrary, but they are
        // based on the size and spacing of the clock numbers.

        SetMapMode(hdc, MM_ISOTROPIC);
        SetWindowExtEx(hdc, 276, 72, NULL);
        SetViewportExtEx(hdc, cxClient, cyClient, NULL);

        // DIGCLOCK sets the window origin to the point (138, 36), which is the
        // center of the window extents, and the viewport origin to (cxClient /
        // 2, cyClient / 2). This means that the clock display will be centred
        // in DIGCLOCK's client area but that DIGCLOCK can use axes with an
        // origin of (0, 0) at the upper-left corner of the display.

        SetWindowOrgEx(hdc, 138, 36, NULL);
        SetViewportOrgEx(hdc, cxClient / 2, cyClient / 2, NULL);

        // The WM_PAINT processing then sets the current brush to the red brush
        // created earlier and the current pen to the NULL_PEN and calls the
        // function in DIGCLOCK named DisplayTime.

        SelectObject(hdc, GetStockObject(NULL_PEN));
        SelectObject(hdc, hBrushRed);

        DisplayTime(hdc, f24Hour, fSuppress);

        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, ID_TIMER);
        DeleteObject(hBrushRed);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
