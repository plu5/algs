// not petzold
#include <Windows.h>
#include <string>
#include <uxtheme.h> // SetWindowTheme
#pragma comment(lib, "uxtheme.lib")
#include <wingdi.h> // GradientFill
#pragma comment(lib, "msimg32.lib")

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("GradientBtnDemo");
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

    hwnd = CreateWindow(szAppName, TEXT("Gradient Button Demo"),
                        WS_OVERLAPPEDWINDOW,
                        CW_USEDEFAULT, CW_USEDEFAULT,
                        400, 145,
                        NULL, NULL, hInstance, NULL);
    //SetWindowTheme(hwnd, L"", L"");

    ShowWindow(hwnd, iCmdShow);
    UpdateWindow(hwnd);

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}

// https://www.catch22.net/tuts/tips/tips-and-tricks/
inline void paint_rect(HDC hdc, COLORREF foreground, RECT *rect) {
    auto prev_cl = SetBkColor(hdc, foreground);
    ExtTextOut(hdc, 0, 0, ETO_OPAQUE, rect, L"", 0, 0);
    SetBkColor(hdc, prev_cl);
}

inline void paint_text
(HDC hdc, const std::wstring& text, COLORREF foreground, RECT* rect, int flags=0) {
    auto prev_bk = SetBkMode(hdc, TRANSPARENT);
    auto prev_cl = SetTextColor(hdc, foreground);
    DrawTextW(hdc, text.data(), static_cast<int>(text.size()), rect, flags);
    SetBkMode(hdc, prev_bk);
    SetTextColor(hdc, prev_cl);
}

inline std::wstring get_window_wtext(HWND hwnd) {
    auto length_with_terminator = GetWindowTextLength(hwnd) + 1;
    std::wstring text(length_with_terminator, '\0');
    auto length_copied = GetWindowText(hwnd, (LPWSTR)text.data(), length_with_terminator);
    text.resize(length_copied); // get rid of excess \0
    return text;
}

// https://learn.microsoft.com/en-us/windows/win32/gdi/drawing-a-shaded-rectangle
void paint_gradient_rect(HDC hdc, POINT p1, POINT p2, COLORREF c1, COLORREF c2) {
    // Create an array of TRIVERTEX structures that describe 
    // positional and color values for each vertex. For a rectangle, 
    // only two vertices need to be defined: upper-left and lower-right. 
    TRIVERTEX vertex[2] ;
    vertex[0].x     = p1.x;
    vertex[0].y     = p1.y;
    vertex[0].Red   = MAKEWORD(0, GetRValue(c1));
    vertex[0].Green = MAKEWORD(0, GetGValue(c1));
    vertex[0].Blue  = MAKEWORD(0, GetBValue(c1));
    vertex[0].Alpha = 0x0000;

    vertex[1].x     = p2.x;
    vertex[1].y     = p2.y;
    vertex[1].Red   = MAKEWORD(0, GetRValue(c2));
    vertex[1].Green = MAKEWORD(0, GetGValue(c2));
    vertex[1].Blue  = MAKEWORD(0, GetBValue(c2));
    vertex[1].Alpha = 0x0000;

    // Create a GRADIENT_RECT structure that 
    // references the TRIVERTEX vertices. 
    GRADIENT_RECT gRect;
    gRect.UpperLeft  = 0;
    gRect.LowerRight = 1;

    // Draw a shaded rectangle. 
    GradientFill(hdc, vertex, 2, &gRect, 1, GRADIENT_FILL_RECT_H);
}

inline RECT get_text_rect
(HDC hdc, const std::wstring& text, HFONT font=NULL) {
    HFONT prev_fn = NULL;
    if (font) prev_fn = static_cast<HFONT>(SelectObject(hdc, font));
    RECT rect {};
    DrawTextW(hdc, text.data(), static_cast<int>(text.size()), &rect,
              DT_CALCRECT | DT_NOPREFIX | DT_SINGLELINE);
    if (font) SelectObject(hdc, prev_fn);
    return rect;
}

inline RECT get_centred_text_rect
(HDC hdc, const std::wstring& text, RECT* container, HFONT font=NULL,
 bool horizontally=true, bool vertically=true, bool bottom=false,
 bool right=false) {
    auto rect = get_text_rect(hdc, text, font);
    OffsetRect(&rect, container->left, container->top);
    auto w = rect.right - rect.left;
    auto h = rect.bottom - rect.top;
    auto cw = container->right - container->left;
    auto ch = container->bottom - container->top;
    if (horizontally) OffsetRect(&rect, cw/2 - w/2, 0);
    else if (right) OffsetRect(&rect, cw - w, 0);
    if (vertically) OffsetRect(&rect, 0, ch/2 - h/2);
    else if (bottom) OffsetRect(&rect, 0, ch - h);
    return rect;
}

LRESULT CALLBACK subclass_proc
(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR uid, DWORD_PTR) {
    switch (msg) {
    case WM_LBUTTONDBLCLK:
        PostMessage(hwnd, WM_LBUTTONDOWN, wp, lp);
        break;

    case WM_NCDESTROY:
        RemoveWindowSubclass(hwnd, subclass_proc, uid);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

#define NUM 3

struct {
    int iStyle;
    const TCHAR* szText;
} button[] = {
    BS_PUSHBUTTON, TEXT("Start Extraction"),
    BS_OWNERDRAW, TEXT("Start Extraction"),
    BS_OWNERDRAW, TEXT("Cancel")
};

LRESULT CALLBACK WndProc(HWND hwnd, UINT message,
                         WPARAM wParam, LPARAM lParam) {
    HDC hdc;
    PAINTSTRUCT ps;
    RECT rc;
    static int cxChar, cyChar, cxButton, cyButton, lfHeight;
    static HWND hwndButton[NUM];
    int i;
    static HFONT font;
    static DRAWITEMSTRUCT* pdis;
    static std::wstring btn_text;

    switch (message) {
    case WM_CREATE:
        cxChar = LOWORD(GetDialogBaseUnits());
        cyChar = HIWORD(GetDialogBaseUnits());

        cxButton = 175;//22 * cxChar; // 20 * cxChar;
        cyButton = 38;//10 * cyChar / 4;    //7 * cyChar / 4;

        for (i = 0; i < NUM; i++)
            hwndButton[i] = CreateWindow
                (L"button", button[i].szText,
                 WS_CHILD | WS_VISIBLE | button[i].iStyle,
                 10, 10 + 10*i + cyButton*i, cxButton, cyButton,
                 hwnd, (HMENU)-1, ((LPCREATESTRUCT)lParam)->hInstance, NULL);

        // http://www.winprog.org/tutorial/fonts.html
        hdc = GetDC(NULL);
        lfHeight = -MulDiv(10, GetDeviceCaps(hdc, LOGPIXELSY), 72);
        ReleaseDC(NULL, hdc);
        font = CreateFont(-15, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, L"Be Vietnam"); // MS Dlg 2
        //SendMessage(hwndButton[1], WM_SETFONT, (WPARAM)font, true);
        // (LPARAM)GetStockObject(DEFAULT_GUI_FONT)
        SendMessage(hwndButton[1], WM_SETFONT, (LPARAM)font, true);
        SendMessage(hwndButton[2], WM_SETFONT, (LPARAM)font, true);
        SetWindowSubclass(hwndButton[1], subclass_proc, static_cast<UINT_PTR>(-1), 0);

        // cleartype https://learn.microsoft.com/en-us/windows/win32/gdi/cleartype-antialiasing
        /* SystemParametersInfo(SPI_SETFONTSMOOTHING,
                     TRUE,
                     0,
                     SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
SystemParametersInfo(SPI_SETFONTSMOOTHINGTYPE,
                     0,
                     (PVOID)FE_FONTSMOOTHINGCLEARTYPE,
                     SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);*/
        return 0;

    case WM_DRAWITEM: {
        pdis = (DRAWITEMSTRUCT*)lParam;
        RECT rc = pdis->rcItem;
        // paint_rect(pdis->hDC, 0x00B02148, &rc);
        auto pressed = pdis->itemState & ODS_SELECTED;
        auto c1 = pressed ? RGB(198, 183, 242) : RGB(72, 33, 176);
        auto c2 = pressed ? RGB(198, 183, 242) : RGB(117, 8, 215);
        paint_gradient_rect(pdis->hDC, {rc.left, rc.top}, {rc.right, rc.bottom}, c1, c2);
        //if (pressed) DrawEdge(pdis->hDC, &rc, EDGE_SUNKEN, BF_RECT);
        //else DrawEdge(pdis->hDC, &rc, EDGE_RAISED, BF_RECT);
        InflateRect(&rc, -1, -1);
        //paint_rect(pdis->hDC, 0x00FF5467, &rc);
        c1 = RGB(108, 88, 253);/*pressed ? RGB(113, 99, 241) :*/ //RGB(107, 89, 253);
        c2 = RGB(174, 72, 254);/*pressed ? RGB(154, 112, 196) :*/ //RGB(175,72,255); //RGB(159, 54, 255);
        paint_gradient_rect(pdis->hDC, {rc.left, rc.top}, {rc.right, rc.bottom}, c1, c2);
        btn_text = get_window_wtext(pdis->hwndItem);
        // DrawTextW(pdis->hDC, btn_text.data(), btn_text.size(), &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        auto trc = get_centred_text_rect(pdis->hDC, btn_text, &rc, font);
        OffsetRect(&trc, 0, -1); // hardcoded tempness
        if (pressed) OffsetRect(&trc, 1, 1);
        //paint_text(pdis->hDC, btn_text, 0x00FFFFFF, &trc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        paint_text(pdis->hDC, btn_text, 0x00FFFFFF, &trc);
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}
