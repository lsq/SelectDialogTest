// SelectDialogTest.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "SelectDialogTest.h"
#include "SelectDialogTestDlg.h"
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
// 更准确的头文件（推荐）：
#include <shellscalingapi.h>  // 包含 SetProcessDpiAwarenessContext 声明
#pragma comment(lib, "shcore.lib")  // 注意：不是 dwmapi.lib！

#include <windows.h>

// 动态调用 SetProcessDpiAwarenessContext（无需修改 _WIN32_WINNT）
typedef BOOL(WINAPI* LPFN_SetProcessDpiAwarenessContext)(HANDLE);

void EnableDpiAwareness()
{
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32)
    {
        LPFN_SetProcessDpiAwarenessContext pSetProcessDpiAwarenessContext =
            (LPFN_SetProcessDpiAwarenessContext)GetProcAddress(hUser32, "SetProcessDpiAwarenessContext");

        if (pSetProcessDpiAwarenessContext)
        {
            // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 = -4
            pSetProcessDpiAwarenessContext((HANDLE)(-4));
        }
    }
}
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSelectDialogTestApp
BEGIN_MESSAGE_MAP(CSelectDialogTestApp, CWinApp)
END_MESSAGE_MAP()

// The one and only CSelectDialogTestApp object
CSelectDialogTestApp theApp;

// SelectDialogTest.cpp
CSelectDialogTestApp::CSelectDialogTestApp()
{
    EnableDpiAwareness(); // ← 在 InitInstance 之前！
}
// CSelectDialogTestApp initialization
BOOL CSelectDialogTestApp::InitInstance()
{
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	SetRegistryKey(_T("TarhAfarinan"));

	CSelectDialogTestDlg dlg;
	m_pMainWnd = &dlg;
	dlg.DoModal();

	return FALSE;
}
