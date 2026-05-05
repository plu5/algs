/*----------------------------------------
  POPPAD1.C -- Popup Editor using child window edit box
  (c) Charles Petzold, 1998
  Modified by plu5, 2024
  Chapter 9: Child Window Controls > The Edit Class

  POPPAD1 is a multiline editor (without any file I/O just yet) in less than
  100 lines of C. (One drawback, however, is that the predefined multiline edit
  control is limited to 30,000 characters of text.) As you can see, POPPAD1
  itself doesn't do very much. The predefined edit control is doing quite a
  lot. In this form, the program lets you explore what edit controls can do
  without any help from a program.
  ----------------------------------------*/
#include <windows.h>

#define ID_EDIT 1

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

TCHAR szAppName[] = TEXT("PopPad1");

int WINAPI WinMain
(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow) {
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

    hwnd = CreateWindow(szAppName, szAppName,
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

LRESULT CALLBACK WndProc
(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    static HWND hwndEdit;

    switch (message) {
    case WM_CREATE:
        // You create an edit control using "edit" as the window class in the
        // CreateWindow call. The window style is WS_CHILD, plus several
        // options: display horizontal and vertical scrollbars, border around
        // control, left justify, automatically scroll horizontally with no
        // word wrap, automatically scroll vertically.
        hwndEdit = CreateWindow
            (TEXT("edit"), NULL,
             WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL | WS_BORDER |
             ES_LEFT | ES_MULTILINE | ES_AUTOHSCROLL | ES_AUTOVSCROLL,
             0, 0, 0, 0, hwnd, (HMENU)ID_EDIT,
             ((LPCREATESTRUCT)lParam)->hInstance, NULL);
        return 0;

    case WM_SETFOCUS:
        SetFocus(hwndEdit);
        return 0;

    case WM_SIZE:
        // The size of the edit control is simply set to the size of the main
        // window:
        MoveWindow(hwndEdit, 0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
        return 0;

    case WM_COMMAND:
        // Edit controls send WM_COMMAND messages to the parent window
        // procedure.
        if (LOWORD(wParam) == ID_EDIT)
            // POPPAD1 traps only EN_ERRSPACE and EN_MAXTEXT notification codes
            // and displays a message box in response.
            if (HIWORD(wParam) == EN_ERRSPACE || HIWORD(wParam) == EN_MAXTEXT)
                MessageBox(hwnd, TEXT("Edit control out of space."),
                           szAppName, MB_OK | MB_ICONSTOP);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc (hwnd, message, wParam, lParam);
}
