// petzold chapter 6 p224
// keyview2 -- displays keyboard and character messages
// 2024-08-08 23:51 issue: "Run-Time Check Failure #2 - Stack around the
// variable 'szKeyName' was corrupted." when i enter altgr+e.
// 2024-08-10 01:00 same thing happens when i copy the one in petzold-pw5e
// repo, i.e. it is not an issue introduced by me typing it wrong
#include <Windows.h>

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("KeyView2");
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

    hwnd = CreateWindow(szAppName, TEXT("Keyboard Message Viewer #2"),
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
    static DWORD dwCharSet = DEFAULT_CHARSET;
    static int cxClientMax, cyClientMax, cxClient, cyClient, cxChar, cyChar;
    static int cLinesMax, cLines;
    static PMSG pmsg;
    static RECT rectScroll;
    static TCHAR szTop[] = TEXT("Message        Key       Char     ")
                           TEXT("Repeat Scan Ext ALT Prev Tran");
    static TCHAR szUnd[] = TEXT("_______        ___       ____     ")
                           TEXT("______ ____ ___ ___ ____ ____");
    static const TCHAR* szFormat[2] = {
        TEXT("%-13s %3x %-15s%c%6u %4d %3s %3s %4s %4s"),
        TEXT("%-13s            0x%04X%1s%c %6u %4d %3s %3s %4s %4s")
    };
    static const TCHAR* szYes = TEXT("Yes");
    static const TCHAR* szNo = TEXT("No");
    static const TCHAR* szDown = TEXT("Down");
    static const TCHAR* szUp = TEXT("Up");
    static const TCHAR* szMessage[] = {
        TEXT("WM_KEYDOWN"), TEXT("WM_KEYUP"),
        TEXT("WM_CHAR"), TEXT("WM_DEADCHAR"),
        TEXT("WM_SYSKEYUP"), TEXT("WM_SYSKEYUP"),
        TEXT("WM_SYSCHAR"), TEXT("WM_SYSDEADCHAR")
    };
    HDC hdc;
    int i, iType;
    PAINTSTRUCT ps;
    TCHAR szBuffer[128], szKeyName[32];
    TEXTMETRIC tm;

    switch (message) {
    case WM_INPUTLANGCHANGE:
        dwCharSet = wParam;
        // fall through

    case WM_CREATE:
    case WM_DISPLAYCHANGE:
        // Get maximum size of client area
        cxClientMax = GetSystemMetrics(SM_CXMAXIMIZED);
        cyClientMax = GetSystemMetrics(SM_CYMAXIMIZED);

        // Get character size for fixed-pitch font
        hdc = GetDC(hwnd);
        SelectObject(hdc, GetStockObject(SYSTEM_FIXED_FONT));
        GetTextMetrics(hdc, &tm);
        cxChar = tm.tmAveCharWidth;
        cyChar = tm.tmHeight;
        DeleteObject(SelectObject(hdc, GetStockObject(SYSTEM_FONT)));
        ReleaseDC(hwnd, hdc);

        // Allocate memory for display lines
        // PNote: may want to switch to c++ style allocation and decallocation
        // delete[] pmsg and new MSG[cLinesMax]
        // https://stackoverflow.com/a/42438617
        if (pmsg)
            free(pmsg);
        cLinesMax = cyClientMax / cyChar;
        pmsg = (PMSG)malloc(cLinesMax * sizeof(MSG));
        cLines = 0;

        // fall through

    case WM_SIZE:
        if (message == WM_SIZE) { // i.e. if got here directly,
                                  // not fallen through
            cxClient = LOWORD(lParam);
            cyClient = HIWORD(lParam);
        }

        // Calculate scrolling rectangle
        rectScroll.left = 0;
        rectScroll.right = cxClient;
        rectScroll.top = cyChar;
        rectScroll.bottom = cyChar * (cyClient / cyChar);

        InvalidateRect(hwnd, NULL, TRUE);

        // Notice that KEYVIEW2 clears the screen and reallocates its storage
        // space whenever the keyboard input language changes. There are two
        // reasons for this: First, because KEYVIEW2 isn't being specific about
        // the font it wants, the size of the font characters can change when
        // the input langauge changes. The program needs to recalculate some
        // variables based on the new character size. Second, KEYVIEW2 doesn't
        // retain the character set ID in effect at the time it receives each
        // character message. Thus, if the keyboard input language changed and
        // KEYVIEW2 needed to redraw its client area, all the characters would
        // be displayed with the new font.
        if (message == WM_INPUTLANGCHANGE)
            return TRUE;
        
        return 0;

    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR:
    case WM_DEADCHAR:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_SYSCHAR:
    case WM_SYSDEADCHAR:
        // Rectangle storage array
        for (i = cLinesMax - 1; i > 0; i--) {
            pmsg[i] = pmsg[i-1];
        }

        // Store new message
        pmsg[0].hwnd = hwnd;
        pmsg[0].message = message;
        pmsg[0].wParam = wParam;
        pmsg[0].lParam = lParam;

        cLines = min(cLines + 1, cLinesMax);

        // Scroll up the display
        ScrollWindow(hwnd, 0, -cyChar, &rectScroll, &rectScroll);

        break; // i.e. call DefWindowProc so Sys messages work

    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        SelectObject(hdc, CreateFont(0, 0, 0, 0, 0, 0, 0, 0,
                                     dwCharSet, 0, 0, 0, FIXED_PITCH, NULL));
        // The column headers are underlined with the underscores in
        // szUnd. Normally, Windows displays text in an "opaque" mode, meaning
        // that Windows erases the character background area while displaying a
        // character. This would cause the second character string (szUnd) to
        // erase the first (szTop). To prevent this, switch the device context
        // into the "transparent" mode.
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, 0, 0, szTop, lstrlen(szTop));
        TextOut(hdc, 0, 0, szUnd, lstrlen(szUnd));

        for (i = 0; i < min(cLines, cyClient / cyChar - 1); i++) {
            iType = pmsg[i].message == WM_CHAR ||
                    pmsg[i].message == WM_SYSCHAR ||
                    pmsg[i].message == WM_DEADCHAR ||
                    pmsg[i].message == WM_SYSDEADCHAR;

            GetKeyNameText(pmsg[i].lParam, szKeyName,
                           sizeof(szKeyName) / sizeof(TCHAR));

            TextOut(hdc, 0, (cyClient / cyChar - 1 - i) * cyChar, szBuffer,
                    wsprintf(szBuffer, szFormat[iType],
                             szMessage[pmsg[i].message - WM_KEYFIRST],
                             pmsg[i].wParam,
                             (PTSTR)(iType ? TEXT(" ") : szKeyName),
                             (TCHAR)(iType ? pmsg[i].wParam : ' '),
                             LOWORD(pmsg[i].lParam),
                             HIWORD(pmsg[i].lParam) & 0xFF,
                             0x0100000 & pmsg[i].lParam ? szYes : szNo,
                             0x2000000 & pmsg[i].lParam ? szYes : szNo,
                             0x4000000 & pmsg[i].lParam ? szDown : szUp,
                             0x8000000 & pmsg[i].lParam ? szUp : szDown));
        }
        DeleteObject(SelectObject(hdc, GetStockObject(SYSTEM_FONT)));
        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
