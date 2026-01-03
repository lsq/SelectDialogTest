// SelectDialogTest.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "SelectDialogTest.h"
#include "SelectDialogTestDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSelectDialogTestApp
BEGIN_MESSAGE_MAP(CSelectDialogTestApp, CWinApp)
END_MESSAGE_MAP()

// The one and only CSelectDialogTestApp object
CSelectDialogTestApp theApp;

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
