// SelectDialogTestDlg.h : header file
//
#pragma once
#include "afxwin.h"

// CSelectDialogTestDlg dialog
class CSelectDialogTestDlg : public CDialog
{
// Construction
public:
	CSelectDialogTestDlg(CWnd* pParent = NULL);	// standard constructor
	// Dialog Data
	enum { IDD = IDD_SELECTDIALOGTEST_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual BOOL OnInitDialog();

// Implementation
protected:
	HICON m_hIcon;
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	afx_msg void OnBrowse();
	CListBox m_lstSelectedItems;
};
