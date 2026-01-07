// SelectDialogTestDlg.cpp : implementation file
//
#include "stdafx.h"
#include "SelectDialogTest.h"
#include "SelectDialogTestDlg.h"
#include "SelectDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CAboutDlg dialog used for App About
class CAboutDlg : public CDialog
{
public:
	CAboutDlg(){};
	// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

// CSelectDialogTestDlg dialog
CSelectDialogTestDlg::CSelectDialogTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSelectDialogTestDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CSelectDialogTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_SELECTED_ITEMS, m_lstSelectedItems);
}

BEGIN_MESSAGE_MAP(CSelectDialogTestDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_BN_CLICKED(IDC_BTN_BROWSE, &CSelectDialogTestDlg::OnBrowse)
END_MESSAGE_MAP()

// CSelectDialogTestDlg message handlers
BOOL CSelectDialogTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// 检查当前窗口 DPI
	typedef UINT(WINAPI* LPFN_GetDpiForWindow)(HWND);
	auto pGetDpiForWindow = (LPFN_GetDpiForWindow)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");

	if (pGetDpiForWindow)
	{
		UINT dpi = pGetDpiForWindow(m_hWnd);
		CString msg;
		msg.Format(L"DPI: %u", dpi);
		//AfxMessageBox(msg); // 125% 应返回 120
	}

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CSelectDialogTestDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CSelectDialogTestDlg::OnBrowse()
{
	CSelectDialog ofd( TRUE, _T("*.*"), NULL,
		OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT,
		_T("All files and folders(*.*)|*.*||") );
	// 确保 m_ofn.lpTemplateName == NULL 且未设 OFN_ENABLETEMPLATE
	//ASSERT((ofd.m_ofn.Flags & OFN_ENABLETEMPLATE) == 0);
	//ofd.m_ofn.lpfnHook = OfnHookProc;

	if( ofd.DoModal() != IDOK )
		return;

	for( int i=0; i<ofd.m_SelectedItemList.GetCount(); i++ )
		m_lstSelectedItems.AddString( ofd.m_SelectedItemList[i] );
}
