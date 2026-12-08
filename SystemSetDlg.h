// SystemSetDlg.h : header file
//

#if !defined(AFX_SystemSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_)
#define AFX_SystemSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef FLAT_BUTTON_UI
#include "UI\WinXPButtonST.h"
#endif
/////////////////////////////////////////////////////////////////////////////
// CSystemSetDlg dialog

class CSystemSetDlg : public CDialog
{
// Construction
public:
	void DisplayNVData(void);
	void UpdateSetData(void);
	void UpdateControlButton(int idc_number);
	bool bubble_sort_short(unsigned short data[], int n);
	bool bubble_sort_long(unsigned long data[], int n);
	void DrawConnectStatus(void);
	void FlatButtonStyleInit(void);
	unsigned int ttt(int n);
	unsigned int StrToHex(char* buf);
	byte m_nv_data[256];
	byte m_display_data[256];
	int m_pre_nv_data_type;
	int m_nUSBPort_ID;
	int GetPortID(void);
	CSystemSetDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CSystemSetDlg)
	enum { IDD = IDD_INTERNALLOG_CONFIG_DIALOG };
	CComboBox	m_combo_usb_port;
	CComboBox	m_combo_nv_data_type;
	CEdit	m_edit_nv_id;
	CWinXPButtonST	m_btnDisconnect;
	CWinXPButtonST	m_btnConnect;
	CEdit	m_editDisplay;
	CEdit	m_editStatus;
	CButton	m_ctrlUSB;
	CButton	m_ctrlCOM1;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSystemSetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIconConnect;
	HICON m_hIconDisconnect;
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CSystemSetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnRadioUsb();
	afx_msg void OnRadioUart();
	afx_msg void OnConnect();
	afx_msg void OnDisconnect();
	afx_msg void OnReset();
	afx_msg void OnGetModePref();
	afx_msg void OnGetNetSelModePref();
	afx_msg void OnGetAcqOrderPref();
	afx_msg void OnGetSvcDomainPref();
	afx_msg void OnSetModePref();
	afx_msg void OnSetAcqOrderPref();
	afx_msg void OnSetNetSelModePref();
	afx_msg void OnSetSvcDomainPref();
	afx_msg void OnGetSecurity();
	afx_msg void OnSetSecurity();
	afx_msg void OnGetBandPref();
	afx_msg void OnSetBandPref();
	afx_msg void OnGetWcdmaCh();
	afx_msg void OnSetWcdmaCh();
	afx_msg void OnGetRxDiversity();
	afx_msg void OnSetRxDiversity();
	afx_msg void OnGetTestMode();
	afx_msg void OnSetTestMode();
	afx_msg void OnClose();
	afx_msg void OnButtonGetNv();
	afx_msg void OnButtonSetNv();
	afx_msg void OnSelendokComboNvDataType();
	afx_msg void OnChangeEditNvitemId();
	afx_msg void OnFactory();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SystemSetDLG_H__A2362E92_A861_4EC1_9ABA_22738D3D8B46__INCLUDED_)
