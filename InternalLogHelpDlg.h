#if !defined(AFX_INTERNALLOGHELPDLG_H__1C40C669_F832_4481_8758_02C94C55D06D__INCLUDED_)
#define AFX_INTERNALLOGHELPDLG_H__1C40C669_F832_4481_8758_02C94C55D06D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InternalLogHelpDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// InternalLogHelpDlg dialog

class InternalLogHelpDlg : public CDialog
{
// Construction
public:
	InternalLogHelpDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(InternalLogHelpDlg)
	enum { IDD = IDD_ABOUTBOX };
	CEdit	m_editHelp;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(InternalLogHelpDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(InternalLogHelpDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG


	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INTERNALLOGHELPDLG_H__1C40C669_F832_4481_8758_02C94C55D06D__INCLUDED_)
