// clock -- analog clock program
// petzold chapter 8 p301
#include <Windows.h>
#include <math.h> // for sin and cos

#define ID_TIMER 1
#define TWOPI (2 * 3.14159)

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("Clock");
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

    hwnd = CreateWindow(szAppName, TEXT("Analog Clock"),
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

void SetIsotropic(HDC hdc, int cxClient, int cyClient) {
    // The isotropic mapping mode is once again ideal for such an application,
    // and setting it is the responsibility of this function. After calling
    // SetMapMode, the function sets the window extents to 1000 and the
    // viewport extents to half the width of the client area and the negative
    // of half the height of the client area. The viewport origin is set to the
    // centre of the client area. This creates a Cartesian coordinate system
    // with the point (0,0) in the centre of the client area and extending 1000
    // units in all directions.
    SetMapMode(hdc, MM_ISOTROPIC);
    SetWindowExtEx(hdc, 1000, 1000, NULL);
    SetViewportExtEx(hdc, cxClient / 2, -cyClient / 2, NULL);
    SetViewportOrgEx(hdc, cxClient / 2, cyClient / 2, NULL);
}

void RotatePoint(POINT pt[], int iNum, int iAngle) {
    // The RotatePoint function is where the trigonometry comes into play. The
    // three parameters to the function are an array of one or more points, the
    // number of points in that array, and the angle of rotation in
    // degrees. The function rotates the points clockwise (as is appropriate
    // for a clock) around the origin. For example, if the point passed to the
    // function is (0,100)—that is, the position of 12:00—and the angle is 90
    // degrees, the point is converted to (100,0)—which is 3:00. It does this
    // using these formulas:
    // x' = x * cos(a) + y * sin(a)
    // y' = y * cos(a) - x * sin(a)
    // The RotatePoint function is useful for drawing both the dots of the
    // clock face and the clock hands.
    int i;
    POINT ptTemp;

    for (i = 0; i < iNum; i++) {
        ptTemp.x = (int)(pt[i].x * cos(TWOPI * iAngle / 360) +
                         pt[i].y * sin(TWOPI * iAngle / 360));
        ptTemp.y = (int)(pt[i].y * cos(TWOPI * iAngle / 360) -
                         pt[i].x * sin(TWOPI * iAngle / 360));
        pt[i] = ptTemp;
    }
}

void DrawClock(HDC hdc) {
    // The DrawClock function draws the 60 clock face dots starting with the
    // one at the top (12:00 high). Each of them is 900 units from the origin,
    // so the first is located at the point (0, 900) and each subsequent one is
    // 6 additional clockwise degrees from the vertical. Twelve of the dots are
    // 100 units in diameter; the rest are 33 units. The dots are drawn using
    // the Ellipse function.
    int iAngle;
    POINT pt[3];

    for (iAngle = 0; iAngle < 360; iAngle += 6) {
        pt[0].x = 0;
        pt[0].y = 900;

        RotatePoint(pt, 1, iAngle);

        pt[2].x = pt[2].y = iAngle % 5 ? 33 : 100;

        pt[0].x -= pt[2].x / 2;
        pt[0].y -= pt[2].y / 2;

        pt[1].x = pt[0].x + pt[2].x;
        pt[1].y = pt[0].y + pt[2].y;

        SelectObject(hdc, GetStockObject(BLACK_BRUSH));

        Ellipse(hdc, pt[0].x, pt[0].y, pt[1].x, pt[1].y);
    }
}

void DrawHands(HDC hdc, SYSTEMTIME* pst, BOOL fChange) {
    // The DrawHands function draws the hour, minute, and second hands of the
    // clock. The coordinates defining the outlines of the hands (as they
    // appear when pointing straight up) are stored in an array of POINT
    // structures. Depending upon the time, these coordinates are rotated using
    // the RotatePoint function and are displayed with the Windows Polyline
    // function. Notice that the hour and minute hands are displayed only if
    // the bChange parameter to DrawHands is TRUE. When the program updates the
    // clock hands, in most cases the hour and minute hands will not need to be
    // redrawn.
    static POINT pt[3][5] = {
        0, -150, 100, 0, 0, 600, -100, 0, 0, -150,
        0, -200, 50, 0, 0, 800, -50, 0, 0, -200,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 800};
    int i, iAngle[3];
    POINT ptTemp[3][5];

    iAngle[0] = (pst->wHour * 30) % 360 + pst->wMinute / 2;
    iAngle[1] = pst->wMinute * 6;
    iAngle[2] = pst->wSecond * 6;

    memcpy (ptTemp, pt, sizeof (pt)) ;

    for (i = fChange ? 0 : 2; i < 3; i++) {
        RotatePoint(ptTemp[i], 5, iAngle[i]);
        Polyline(hdc, ptTemp[i], 5);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message,
                         WPARAM wParam, LPARAM lParam) {
    static int cxClient, cyClient;
    static SYSTEMTIME stPrevious;
    BOOL fChange;
    HDC hdc;
    PAINTSTRUCT ps;
    SYSTEMTIME st;

    switch (message) {
    case WM_CREATE:
        SetTimer(hwnd, ID_TIMER, 1000, NULL);
        // obtains the current time and also stores it in the variable named
        // dtPrevious. This variable will later be used to determine whether
        // the hour or minute has changed from the previous update.
        GetLocalTime(&st);
        stPrevious = st;
        return 0;

    case WM_SIZE:
        cxClient = LOWORD(lParam);
        cyClient = HIWORD(lParam);
        return 0;

    case WM_TIMER:
        // first obtains the new time and determines if the hour and minute
        // hands need to be redrawn. If so, all the hands are drawn with a
        // white pen using the previous time, effectively erasing
        // them. Otherwise, only the second hand is erased using the white
        // pen. Then, all the hands are drawn with a black pen.

        GetLocalTime(&st);

        fChange = st.wHour != stPrevious.wHour ||
            st.wMinute != stPrevious.wMinute;

        hdc = GetDC(hwnd);

        SetIsotropic(hdc, cxClient, cyClient);

        SelectObject(hdc, GetStockObject(WHITE_PEN));
        DrawHands(hdc, &stPrevious, fChange);

        SelectObject(hdc, GetStockObject(BLACK_PEN));
        DrawHands(hdc, &st, TRUE);

        ReleaseDC(hwnd, hdc);

        stPrevious = st;
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        SetIsotropic(hdc, cxClient, cyClient);
        DrawClock(hdc);
        DrawHands(hdc, &stPrevious, TRUE);

        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, ID_TIMER);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
