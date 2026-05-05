// http://www.rohitab.com/discuss/topic/37441-how-to-change-color-of-selected-text-in-listbox/
// 
// CustomListBox - by Napalm
// 
// You may use all or any part of the following code as long as you agree 
// to the Creative Commons Attribution 2.0 UK: England & Wales license.
// http://creativecommons.org/licenses/by/2.0/uk/
// 
// 
#pragma comment(lib, "comctl32.lib")

#define _UNICODE
#define UNICODE
#define _WIN32_WINNT            0x0501
#define _WIN32_IE               0x0700

#include <windows.h>
#include <commctrl.h>
#include <assert.h>

// Child Window/Control IDs
#define IDC_LBLINFO             100
#define IDC_LSTCUSTOM           101

// Old CGA Palette 4Bit (16 Colors)
static COLORREF crColors[16] = {
	0x000000, 0x0000AA, 0x00AA00, 0x00AAAA,
	0xAA0000, 0xAA00AA, 0xAA5500, 0xAAAAAA,
	0x555555, 0x5555FF, 0x55FF55, 0x55FFFF,
	0xFF5555, 0xFF55FF, 0xFFFF55, 0xFFFFFF
};

// Globals
HINSTANCE g_hInst;
HFONT g_hfText;

// Prototypes
LRESULT CALLBACK MainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CalcWindowTextSize(HWND hWnd, LPRECT rcFit);
BOOL CenterWindow(HWND hWnd, HWND hWndCenter);



// Program Entry Point
int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, INT nShowCmd)
{
	WNDCLASSEX wcex;
	HDC hdcScreen;
	HWND hWnd;
	MSG msg;
	
	g_hInst = hInst;
	
	// Link in comctl32.dll
	InitCommonControls();
	
	ZeroMemory(&msg,  sizeof(MSG));
	ZeroMemory(&wcex, sizeof(WNDCLASSEX));
	
	// Register our Main Window class.
	wcex.cbSize        = sizeof(WNDCLASSEX);
	wcex.hInstance     = hInst;
	wcex.lpszClassName = TEXT("MainWindow");
	wcex.lpfnWndProc   = MainWindowProc;
	wcex.hCursor       = LoadCursor(NULL, IDC_ARROW);
	wcex.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
	wcex.hIconSm       = wcex.hIcon;
	wcex.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
	if(!RegisterClassEx(&wcex))
		return 1;
	
	// Create a font we can later use on our controls. We use MulDiv and GetDeviceCaps to convert
	// our point size to match the users DPI setting.
	hdcScreen = GetDC(HWND_DESKTOP);
	g_hfText = CreateFont(-MulDiv(11, GetDeviceCaps(hdcScreen, LOGPIXELSY), 72), // 11pt
		0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FF_DONTCARE, TEXT("Tahoma"));
	ReleaseDC(HWND_DESKTOP, hdcScreen);
	
	// Create an instance of the Main Window.
	hWnd = CreateWindowEx(WS_EX_APPWINDOW, wcex.lpszClassName, TEXT("Custom Listbox Example - by Napalm"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, CW_USEDEFAULT, CW_USEDEFAULT, 350, 450,
		HWND_DESKTOP, NULL, hInst, NULL);
	
	if(hWnd){
		// Show the main window and enter the message loop.
		ShowWindow(hWnd, nShowCmd);
		UpdateWindow(hWnd);
		while(GetMessage(&msg, NULL, 0, 0))
		{
			// If the message was not wanted by the Dialog Manager dispatch it like normal.
			if(!IsDialogMessage(hWnd, &msg)){
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	
	// Free up our resources and return.
	DeleteObject(g_hfText);
	return (int)msg.wParam;
}


LRESULT CALLBACK MainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND s_hWndLastFocus;
	switch(uMsg)
	{
		// Initialize our window and create our child controls.
		case WM_CREATE:
			{
				HWND hWndChild;
				
				CenterWindow(hWnd, NULL);
				
				// Create the info text at the the top.
				hWndChild = CreateWindowEx(0, WC_STATIC,
					TEXT("The ListBox below uses LBS_OWNERDRAW flag to custom render ")
					TEXT("each list item. So we can set our own custom colors."), 
					SS_LEFT | WS_CHILD | WS_VISIBLE,
					0, 0, 0, 0, hWnd, (HMENU)(IDC_LBLINFO), g_hInst, NULL);
				if(!hWndChild) return -1;
				SendMessage(hWndChild, WM_SETFONT, (WPARAM)g_hfText, FALSE);
				
				// Create the custom/owner drawn listbox
				hWndChild = CreateWindowEx(WS_EX_CLIENTEDGE, WC_LISTBOX, NULL, 
					LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | 
					WS_VSCROLL | WS_CHILD | WS_TABSTOP | WS_VISIBLE,
					0, 0, 0, 0, hWnd, (HMENU)(IDC_LSTCUSTOM), g_hInst, NULL);
				if(!hWndChild) return -1;
				SendMessage(hWndChild, WM_SETFONT, (WPARAM)g_hfText, FALSE);

				// Add 16 entries (these are free'd on WM_DELETEITEM)
				for(int i = 0; i < 16; i++){
					LPTSTR lpText = new TCHAR[32];
					wsprintf(lpText, TEXT("Testing %d"), i);
					SendMessage(hWndChild, LB_ADDSTRING, 0, (LPARAM)lpText);
				}
				
				// Create the close button.
				hWndChild = CreateWindowEx(0, WC_BUTTON, TEXT("&Close"),
					BS_DEFPUSHBUTTON | BS_TEXT | WS_CHILD | WS_TABSTOP | WS_VISIBLE,
					0, 0, 0, 0, hWnd, (HMENU)IDCANCEL, g_hInst, NULL);
				if(!hWndChild) return -1;
				SendMessage(hWndChild, WM_SETFONT, (WPARAM)g_hfText, FALSE);
			}
			return 0;

		// This message is sent for each owner drawn child and only once for LBS_OWNERDRAWFIXED.
		// If we had used LBS_OWNERDRAWVARIABLE it is sent for each item.
		case WM_MEASUREITEM:
			{
				LPMEASUREITEMSTRUCT lpMeasureItem = (LPMEASUREITEMSTRUCT)lParam;
				// Is this measure request for our control?
				if(lpMeasureItem->CtlID == IDC_LSTCUSTOM){
					TEXTMETRIC tm;
					HWND hWndItem = GetDlgItem(hWnd, IDC_LSTCUSTOM);
					HDC  hdcItem  = GetDC(hWndItem);
					if(GetTextMetrics(hdcItem, &tm))
						// Set the item height to that of the font + 10px padding
						lpMeasureItem->itemHeight = tm.tmInternalLeading + 
							tm.tmHeight + tm.tmExternalLeading + 10;
					ReleaseDC(hWndItem, hdcItem);
					return TRUE;
				}
			}
			break;
		
		// This message is sent for each owner drawn child when it needs to be rendered.
		case WM_DRAWITEM:
			{
				LPDRAWITEMSTRUCT lpDrawItem = (LPDRAWITEMSTRUCT)lParam;
				// Is this draw request for our control?
				if(lpDrawItem->CtlID == IDC_LSTCUSTOM){
					// Get the text pointer
					LPTSTR lpText = (LPTSTR)lpDrawItem->itemData;
					// Set colors based on selected state
					if(lpDrawItem->itemState & ODS_SELECTED){
						SetBkColor(lpDrawItem->hDC,   crColors[lpDrawItem->itemID]);
						SetTextColor(lpDrawItem->hDC, ~crColors[lpDrawItem->itemID] & 0xFFFFFF);
					}else{
						SetBkColor(lpDrawItem->hDC,   GetSysColor(COLOR_WINDOW));
						SetTextColor(lpDrawItem->hDC, GetSysColor(COLOR_WINDOWTEXT));
					}
					// Draw the text and fill in the background at the same time
					//  with 5px offset for padding
					ExtTextOut(lpDrawItem->hDC,
						lpDrawItem->rcItem.left + 5, lpDrawItem->rcItem.top + 5,
						ETO_OPAQUE | ETO_CLIPPED, &lpDrawItem->rcItem,
						lpText, lstrlen(lpText), NULL);
					// If this item has the focus add the focus rect
					if(lpDrawItem->itemState & ODS_FOCUS)
						DrawFocusRect(lpDrawItem->hDC, &lpDrawItem->rcItem);
					return TRUE;
				}
			}
			break;

		// This message is sent for each item deleted from an owner drawn control so that 
		//  you can perform custom clean up.
		case WM_DELETEITEM:
			{
				LPDELETEITEMSTRUCT lpDeleteItem = (LPDELETEITEMSTRUCT)lParam;
				// Is this delete request for our control?
				if(lpDeleteItem->CtlID == IDC_LSTCUSTOM){
					delete (LPTSTR)lpDeleteItem->itemData;
					return TRUE;
				}
			}
			break;


		// We accept this message so we can set a minimum window size. This only sets the users
		// tracking size. The window itself can always be resized smaller programmatically unless
		// you restrict it in WM_WINDOWPOSCHANGING/WM_WINDOWPOSCHANGED. 
		case WM_GETMINMAXINFO:
			{
				LPMINMAXINFO lpInfo = (LPMINMAXINFO)lParam;
				if(lpInfo)
					lpInfo->ptMinTrackSize.x = 250, lpInfo->ptMinTrackSize.y = 300;
			}
			return 0;
		
		// These next two messages are better to use rather than WM_MOVE/WM_SIZE.
		// Remember WM_MOVE/WM_SIZE are from 16bit windows. In 32bit windows the window
		// manager only sends these two messages and the DefWindowProc() handler actually
		// accepts them and converts them to WM_MOVE/WM_SIZE.
		// 
		// We accept this so we can scale our controls to the client size.
		case WM_WINDOWPOSCHANGING:
		case WM_WINDOWPOSCHANGED:
			{
				HDWP hDWP;
				RECT rc;
				
				// Create a deferred window handle.
				if(hDWP = BeginDeferWindowPos(3)){ // Deferring 3 child controls
					GetClientRect(hWnd, &rc);

					// Calculate the size needed for the static text at the top
					RECT rcText = { 10, 10, rc.right - 20, 0 } ;
					CalcWindowTextSize(GetDlgItem(hWnd, IDC_LBLINFO), &rcText);

					// Defer each window move/size until end and do them all at once.
					hDWP = DeferWindowPos(hDWP, GetDlgItem(hWnd, IDC_LBLINFO), NULL,
						10, 10, rc.right - 20, rcText.bottom,
						SWP_NOZORDER | SWP_NOREDRAW);
					
					// Move/Size the listbox
					hDWP = DeferWindowPos(hDWP, GetDlgItem(hWnd, IDC_LSTCUSTOM), NULL,
						10, rcText.bottom + 20, rc.right - 20, rc.bottom - rcText.bottom - 75,
						SWP_NOZORDER | SWP_NOREDRAW);
					
					// Move/Size the close button
					hDWP = DeferWindowPos(hDWP, GetDlgItem(hWnd, IDCANCEL), NULL,
						(rc.right  / 2) - 60, rc.bottom - 40, 120, 25,
						SWP_NOZORDER | SWP_NOREDRAW);
					
					// Resize all windows under the deferred window handled at the same time.
					EndDeferWindowPos(hDWP);
					
					// We told DeferWindowPos not to redraw the controls so we can redraw
					// them here all at once.
					RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | 
						RDW_ERASE | RDW_NOFRAME | RDW_UPDATENOW);
				}
			}
			return 0;
		
		// Handle the notifications of button presses.
		case WM_COMMAND:
			// If it was a button press and it came from our button.
			if(wParam == MAKELONG(IDCANCEL, BN_CLICKED)){
				DestroyWindow(hWnd);
				return 0;
			}
			break;
		
		case WM_DESTROY:
			// We post a WM_QUIT when our window is destroyed so we break the main message loop.
			PostQuitMessage(0);
			break;
		
	}
	
	// Not a message we wanted? No problem hand it over to the Default Window Procedure.
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// Calculates the size used by text to expand a rect
BOOL CalcWindowTextSize(HWND hWnd, LPRECT rcFit) // by Napalm
{
	BOOL bResult = FALSE;
	LPTSTR lpWindowText;
	HDC hdcWindow;
	INT nLen;
	
	// If the window has no text return true
	nLen = GetWindowTextLength(hWnd);
	if(nLen == 0)	
		return TRUE;
	
	// Get the HDC for the window
	if(hdcWindow = GetDC(hWnd)){
		// Allocate room for the text
		lpWindowText = new TCHAR[nLen + 1];
		if(lpWindowText){
			// Get the window text
			if(GetWindowText(hWnd, lpWindowText, nLen + 1)){
				// Use the CALCRECT option to determine the size
				//  of the text in the current font selected into the HDC
				DrawText(hdcWindow, lpWindowText, nLen, rcFit,
					DT_LEFT | DT_WORDBREAK | DT_CALCRECT);
				bResult = TRUE;
			}
			delete lpWindowText;
		}
		ReleaseDC(hWnd, hdcWindow);
	}
	
	return bResult;
}

// Center window in primary monitor or owner/parent.
BOOL CenterWindow(HWND hWnd, HWND hWndCenter = NULL) // by Napalm
{
	RECT rcDlg, rcArea, rcCenter;
	HWND hWndParent;
	DWORD dwStyle, dwStyleCenter;
	
	// Determine owner window to center against.
	dwStyle = GetWindowLong(hWnd, GWL_STYLE);
	if(!hWndCenter)
		hWndCenter = (dwStyle & WS_CHILD) ? GetParent(hWnd) : GetWindow(hWnd, GW_OWNER);
	
	// Get coordinates of the window relative to its parent.
	GetWindowRect(hWnd, &rcDlg);
	if(!(dwStyle & WS_CHILD)){
		// Don't center against invisible or minimized windows.
		if(hWndCenter){
			dwStyleCenter = GetWindowLong(hWndCenter, GWL_STYLE);
			if(!(dwStyleCenter & WS_VISIBLE) || (dwStyleCenter & WS_MINIMIZE))
				hWndCenter = NULL;
		}
		// Center within screen coordinates.
		SystemParametersInfo(SPI_GETWORKAREA, NULL, &rcArea, NULL);
		if(hWndCenter) GetWindowRect(hWndCenter, &rcCenter);
		else rcCenter = rcArea;
	}else{
		// Center within parent client coordinates.
		hWndParent = GetParent(hWnd);
		GetClientRect(hWndParent, &rcArea);
		GetClientRect(hWndCenter, &rcCenter);
		MapWindowPoints(hWndCenter, hWndParent, (LPPOINT)&rcCenter, 2);
	}

	int DlgWidth  = rcDlg.right  - rcDlg.left;
	int DlgHeight = rcDlg.bottom - rcDlg.top;

	// Find dialog's upper left based on rcCenter.
	int xLeft = (rcCenter.left + rcCenter.right)  / 2 - DlgWidth  / 2;
	int yTop  = (rcCenter.top  + rcCenter.bottom) / 2 - DlgHeight / 2;

	// If the dialog is outside the screen, move it inside.
	if(xLeft < rcArea.left) xLeft = rcArea.left;
	else if(xLeft + DlgWidth > rcArea.right) xLeft = rcArea.right - DlgWidth;
	if(yTop < rcArea.top) yTop = rcArea.top;
	else if(yTop + DlgHeight > rcArea.bottom) yTop = rcArea.bottom - DlgHeight;

	// Map screen coordinates to child coordinates.
	return SetWindowPos(hWnd, NULL, xLeft, yTop, 0, 0,
		SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}