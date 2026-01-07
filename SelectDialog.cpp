/********************************************************************
	created:	2008/07/22
	created:	22:7:2008   10:25
	filename: 	SelectDialog.cpp
	file base:	SelectDialog
	file ext:	cpp
	author:		Hojjat Bohlooli - software@tarhafarinin.ir
	
	purpose:	
*********************************************************************/
#include "stdafx.h"
#include ".\SelectDialog.h"

#pragma warning( push )
#pragma warning( disable : 4311 4312 )
// CSelectDialog
CString CSelectDialog::m_strCurrendDirectory;
CStringArray CSelectDialog::m_SelectedItemList;
WNDPROC CSelectDialog::m_wndProc = NULL;

IMPLEMENT_DYNAMIC(CSelectDialog, CFileDialog)

CSelectDialog::CSelectDialog(BOOL bOpenFileDialog,
							 LPCTSTR lpszDefExt,
							 LPCTSTR lpszFileName,
							 DWORD dwFlags,
							 LPCTSTR lpszFilter,
							 CWnd* pParentWnd)
							 :CFileDialog(
							 bOpenFileDialog,
							 lpszDefExt,
							 lpszFileName,
							 (dwFlags | OFN_EXPLORER | OFN_HIDEREADONLY) & (~OFN_SHOWHELP),
							 lpszFilter,
							 pParentWnd,0,FALSE)
{
	//dwFlags |= (OFN_EXPLORER | OFN_HIDEREADONLY & (~OFN_SHOWHELP));
	m_ofn.Flags |= OFN_ENABLEHOOK;
};

CSelectDialog::~CSelectDialog()
{
};

BEGIN_MESSAGE_MAP(CSelectDialog, CFileDialog)
END_MESSAGE_MAP()
// 在你的 CDialog / CFrameWnd / CView 派生类中（例如 CMyDlg）

BOOL CSelectDialog::OnCommand(WPARAM wParam, LPARAM lParam)
{
    UINT nID = LOWORD(wParam);      // 命令 ID（如 IDC_BUTTON1）
    UINT nNotifyCode = HIWORD(wParam); // 通知码（如 BN_CLICKED）
    HWND hWndCtrl = (HWND)lParam;   // 发送 WM_COMMAND 的子控件句柄（菜单为 NULL）

    // 打印基本信息
    CString msg;
    msg.Format(_T("WM_COMMAND: ID=%u (0x%X), Notify=%u, hWndCtrl=0x%p"),
               nID, nID, nNotifyCode, hWndCtrl);
    TRACE(_T("%s\n"), msg);

    // 如果是控件（非菜单），进一步打印类名和窗口文本
    if (hWndCtrl != NULL)
    {
        TCHAR szClassName[64] = { 0 };
        TCHAR szWindowText[256] = { 0 };

        ::GetClassName(hWndCtrl, szClassName, _countof(szClassName));
        ::GetWindowText(hWndCtrl, szWindowText, _countof(szWindowText));

        CString detail;
        detail.Format(_T("  -> Control Class: %s, Text: '%s'"),
                      szClassName, szWindowText);
        TRACE(_T("%s\n"), detail);
    }
    else
    {
        TRACE(_T("  -> Source: Menu or Accelerator (no HWND)\n"));
    }

    // 必须调用基类，否则按钮/控件将无响应！
    return CFileDialog::OnCommand(wParam, lParam);
}
// CSelectDialog message handlers
BOOL CSelectDialog::OnFileNameOK()
{
	if (CFileDialog* pDlg = (CFileDialog*)CWnd::FromHandle(GetParent()->m_hWnd))
	{
		CWnd* pWnd = pDlg->GetDlgItem(lst2);	//getting list
		if (pWnd == NULL)
			return FALSE;

		m_SelectedItemList.RemoveAll();			// emptying list
		
		CListCtrl* wndLst1 = (CListCtrl*)(pWnd->GetDlgItem(1));

		int nSelected = wndLst1->GetSelectedCount();
		if (!nSelected)		// nothing selected -- don't retrieve list
			return FALSE;
		CString strItemText, strDirectory = m_strCurrendDirectory;
		if (strDirectory.Right(1) != _T("\\"))
			strDirectory += _T("\\");

		CString fileslist = _T("");
		pDlg->SendMessage(CDM_GETSPEC, (WPARAM)MAX_PATH,
			(LPARAM)fileslist.GetBuffer(MAX_PATH));
		fileslist.ReleaseBuffer();

		strItemText = strDirectory + fileslist;
		if(nSelected == 1 && fileslist != _T(""))
		{
			m_SelectedItemList.Add(strItemText);
			return CFileDialog::OnFileNameOK();
		}
	}
	::MessageBeep( MB_ICONQUESTION );
	return 1; //don't let the dialog to close
};

void CSelectDialog::OnFolderChange()
{
	m_strCurrendDirectory = GetFolderPath();
	CFileDialog::OnFolderChange();
};

void CSelectDialog::OnInitDone()
{
	m_strCurrendDirectory = GetFolderPath();
	CWnd* pFD = GetParent();
	
	if (!pFD || !::IsWindow(pFD->GetSafeHwnd()))
		return;

	HWND hDlg = pFD->GetSafeHwnd();
	// 获取当前 DPI
	typedef UINT(WINAPI* LPFN_GetDpiForWindow)(HWND);
	auto pGetDpiForWindow = (LPFN_GetDpiForWindow)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
	UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(hDlg) : 96;
	float scale = dpi / 96.0f;

	if (scale > 1.0f)
	{
		// 尝试多种可能的 ID
		/*
		int possibleIds[] = { 0x470, 0x480, 1136, 1152 };
		HWND hFileName = nullptr;
		int idr;
		for (int id : possibleIds)
		{
			hFileName = GetDlgItem(hDlg, id);
			if (hFileName)
			{
				TCHAR cls[32];
				GetClassName(hFileName, cls, 32);
				if (_tcscmp(cls, _T("ComboBox")) == 0) {
					idr = id;
					break; // 找到 ComboBox
				}
				hFileName = nullptr;
			}
		}
		if (!hFileName)
			return 0;
		*/
		// === 调整控件位置 ===
		// 常见控件 ID（Windows 10/11 经典对话框）
		//const int ID_FILENAME_COMBO = 0x470; // cmb13
		//const int ID_FILETYPE_COMBO = 0x471; // cmb2
		const int ID_FILENAME_COMBO = 0x47C; // cmb13

		// 1. 扩展“文件名” ComboBox 宽度（防止文本被截断）
		CWnd* pFileNameCombo = pFD->GetDlgItem(ID_FILENAME_COMBO);
		if (pFileNameCombo)
		{
			CRect rc;
			pFileNameCombo->GetWindowRect(&rc);
			pFD->ScreenToClient(&rc);

			// 增加宽度（例如 +30 像素），可根据 DPI 缩放比例动态计算
			int extraWidth = (int)((dpi - 96) / 96.0f * 25); // 125% → ~12px, 150% → ~25px
			pFileNameCombo->SetWindowPos(nullptr, 0, 0, rc.Width() - extraWidth, rc.Height(),
				SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
		}
		// 2. 右移“打开”和“取消”按钮（避免与文件名重叠）
		CWnd* pOK = pFD->GetDlgItem(IDOK);
		CWnd* pCancel = pFD->GetDlgItem(IDCANCEL);
		if (pOK && pCancel)
		{
			CRect rcOK, rcCancel;
			pOK->GetWindowRect(&rcOK);
			pCancel->GetWindowRect(&rcCancel);
			pFD->ScreenToClient(&rcOK);
			pFD->ScreenToClient(&rcCancel);

			int shiftX = (int)((dpi - 96) / 96.0f * 20); // 125% → ~10px, 150% → ~20px

			pOK->SetWindowPos(nullptr, rcOK.left + shiftX, rcOK.top, 0, 0,
				SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
			pCancel->SetWindowPos(nullptr, rcCancel.left + shiftX, rcCancel.top, 0, 0,
				SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
		}
	}

	HideControl(edt1);
	HideControl(cmb1);
	HideControl(stc2);

	//HideControl(cmb13);
	//HideControl(stc3);

	/*
	CRect rectCancel; pFD->GetDlgItem(IDCANCEL)->GetWindowRect(&rectCancel);
	pFD->ScreenToClient(&rectCancel);

	CRect rectOK; pFD->GetDlgItem(IDOK)->GetWindowRect(&rectOK);
	pFD->ScreenToClient(&rectOK);
	pFD->GetDlgItem(IDOK)->SetWindowPos(0,rectCancel.left - rectOK.Width() - 5, rectCancel.top, 0,0, SWP_NOZORDER | SWP_NOSIZE);

	CRect rectList2; pFD->GetDlgItem(lst1)->GetWindowRect(&rectList2);
	pFD->ScreenToClient(&rectList2);
	pFD->GetDlgItem(lst1)->SetWindowPos(0,0,0,rectList2.Width(), abs(rectList2.top - (rectCancel.top - 5)), SWP_NOMOVE | SWP_NOZORDER);

	CRect rectStatic;pFD->GetDlgItem(stc3)->GetWindowRect(&rectStatic);
	pFD->ScreenToClient(&rectStatic);
	pFD->GetDlgItem(stc3)->SetWindowPos(0,rectCancel.left - 375,rectCancel.top + 5, rectStatic.Width(), rectStatic.Height(), SWP_NOZORDER);

	CRect rectEdit1;pFD->GetDlgItem(cmb13)->GetWindowRect(&rectEdit1);
	pFD->ScreenToClient(&rectEdit1);
	pFD->GetDlgItem(cmb13)->SetWindowPos(0,rectCancel.left - 320,rectCancel.top, rectEdit1.Width() - 15, rectEdit1.Height(), SWP_NOZORDER);

	SetControlText(stc3, _T("Item name:"));
	SetControlText(IDOK, _T("Select"));
	*/
#ifdef _WIN64
//#define GWL_WNDPROC_COMPAT GWLP_WNDPROC
	m_wndProc = (WNDPROC)::SetWindowLongPtr(pFD->m_hWnd, GWLP_WNDPROC, (LONG_PTR)WindowProcNew);
#else
//#define GWL_WNDPROC_COMPAT GWL_WNDPROC
	m_wndProc = (WNDPROC)::SetWindowLong(pFD->m_hWnd, GWL_WNDPROC, (long)WindowProcNew);
#endif
	pFD->CenterWindow();
};

LRESULT CALLBACK CSelectDialog::WindowProcNew(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message ==  WM_COMMAND)
	{
		UINT nID = LOWORD(wParam);
        UINT nNotifyCode = HIWORD(wParam);
        HWND hWndCtrl = (HWND)lParam;  // 控件句柄（菜单为 NULL）

        // 打印基本信息
        CStringA msg;
        msg.Format("WM_COMMAND: ID=%u (0x%X), Notify=%u, hWndCtrl=0x%p",
                   nID, nID, nNotifyCode, hWndCtrl);
        OutputDebugStringA(msg + "\r\n");

        // 如果是控件（非菜单），打印类名和窗口文本
        if (hWndCtrl != NULL)
        {
            char szClassName[64] = { 0 };
            char szWindowText[256] = { 0 };

            ::GetClassNameA(hWndCtrl, szClassName, _countof(szClassName));
            ::GetWindowTextA(hWndCtrl, szWindowText, _countof(szWindowText));

            CStringA detail;
            detail.Format("  -> Class: %s, Text: '%s'", szClassName, szWindowText);
            OutputDebugStringA(detail + "\r\n");
        }
        else
        {
            OutputDebugStringA("  -> Source: Menu or Accelerator\r\n");
        }
        
		if (HIWORD(wParam) == BN_CLICKED)
		{
			if (LOWORD(wParam) == IDOK)
			{
				if (CFileDialog* pDlg = (CFileDialog*)CWnd::FromHandle(hwnd))
				{
					m_SelectedItemList.RemoveAll();			// emptying list
					CWnd* pWnd = pDlg->GetDlgItem(lst2);	//getting list
					if (pWnd == NULL)
						return FALSE;

					CListCtrl* wndLst1 = (CListCtrl*)(pWnd->GetDlgItem(1));

					int nSelected = wndLst1->GetSelectedCount();
					if (!nSelected)		// nothing selected -- don't retrieve list
						return FALSE;
					CString strItemText, strDirectory = m_strCurrendDirectory;
					if (strDirectory.Right(1) != _T("\\"))
						strDirectory += _T("\\");

					int nItem = wndLst1->GetNextItem(-1,LVNI_SELECTED);
					CString fileslist = _T("");
					pDlg->SendMessage(CDM_GETSPEC, (WPARAM)MAX_PATH,
						(LPARAM)fileslist.GetBuffer(MAX_PATH));
					fileslist.ReleaseBuffer();
					//////////////////   Add directory names to list
					while((nSelected--) > 0)
					{
						strItemText = wndLst1->GetItemText(nItem,0);
						strItemText = strDirectory + strItemText;
						DWORD attr = GetFileAttributes(strItemText);
						if((attr != 0xFFFFFFFF) && (attr & FILE_ATTRIBUTE_DIRECTORY))
							m_SelectedItemList.Add(strItemText);							
						nItem = wndLst1->GetNextItem(nItem, LVNI_SELECTED);
					}
					//////////////////   Add FILE names to list
					strItemText = _T("");
					nSelected = wndLst1->GetSelectedCount();
					if(nSelected > m_SelectedItemList.GetCount())
					{
						int MoreThanOnFile = fileslist.Find(_T("\""));
						if(MoreThanOnFile != -1)
						{
							for(int i=0; i<fileslist.GetLength(); i++)
								if(fileslist[i] != '\"')
								{
									strItemText.AppendFormat(_T("%c"),fileslist[i]);
									if(fileslist[i-1] == '\"' && fileslist[i] == ' ')
										strItemText.Delete(strItemText.GetLength()-1);
								}
								else if(!strItemText.IsEmpty())
								{
									m_SelectedItemList.Add((strDirectory+strItemText));
									strItemText.Empty();
								}
						}
						else
							m_SelectedItemList.Add(strDirectory+fileslist);
					}
					pDlg->EndDialog(IDOK);
					return NULL;
				} // if IDOK
			}
		} // if BN_CLICKED
	}// if WM_COMMAND
	return CallWindowProc(m_wndProc, hwnd, message, wParam, lParam);
}

#pragma warning( pop )