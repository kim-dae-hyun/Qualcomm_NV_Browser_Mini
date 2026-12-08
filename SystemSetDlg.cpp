// SystemSetDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SystemSet.h"
#include "SystemSetDlg.h"
#include "InternalLogItem.h"

#include "Communication\EnumSerial.h"
#include "Communication\Port.h"
#include "Communication\PacketProcess.h"
#include "Communication\Fs_fcntl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define CMNV_EFS_ID_LTE_BANDPREF "/nv/item_files/modem/mmode/lte_bandpref"

extern CPort	m_Port;
extern CPacketProcess	m_Packet;

extern diag_req_type	Request;
extern diag_rsp_type	Response;


/////////////////////////////////////////////////////////////////////////////
class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSystemSetDlg dialog

	int ControlSetbuttonarrary[]={	IDC_SET_MODE_PREF,
	IDC_SET_NET_SEL_MODE_PREF,
	IDC_SET_ACQ_ORDER_PREF,
	IDC_SET_SVC_DOMAIN_PREF,
	IDC_SET_SECURITY,
	IDC_SET_BAND_PREF,
	IDC_SET_WCDMA_CH,
	IDC_SET_RX_DIVERSITY,
	IDC_SET_TEST_MODE,
	IDC_BUTTON_SET_NV
};

int num_Setbutton = sizeof(ControlSetbuttonarrary)/sizeof(int);


int ControlGetbuttonarrary[]={	IDC_GET_MODE_PREF,
	IDC_GET_NET_SEL_MODE_PREF,
	IDC_GET_ACQ_ORDER_PREF,
	IDC_GET_SVC_DOMAIN_PREF,
	IDC_GET_SECURITY,
	IDC_GET_BAND_PREF,
	IDC_GET_WCDMA_CH,
	IDC_GET_RX_DIVERSITY,
	IDC_GET_TEST_MODE,
	IDC_BUTTON_GET_NV,
	IDC_Reset,
	IDC_Factory
};

int num_Getbutton = sizeof(ControlGetbuttonarrary)/sizeof(int);

typedef enum
{
DATA_TYPE_UINT8,
DATA_TYPE_INT8,
DATA_TYPE_BYTE_HEX,
DATA_TYPE_UINT16,
DATA_TYPE_INT16,
DATA_TYPE_WORD_HEX,
DATA_TYPE_UINT32,
DATA_TYPE_INT32,
DATA_TYPE_DWORD_HEX,
DATA_TYPE_STRING
}data_type_list;

typedef struct
{
	data_type_list index;
	char* TypeName;
}NV_Data_Type;

NV_Data_Type NV_Data_Type_Name[]={
	{DATA_TYPE_UINT8,		"UINT8(d)"},
	{DATA_TYPE_INT8,		"INT8(d)"},
	{DATA_TYPE_BYTE_HEX,	"UINT8(H)"},
	{DATA_TYPE_UINT16,		"UINT16(d)"},
	{DATA_TYPE_INT16,		"INT16(d)"},
	{DATA_TYPE_WORD_HEX,	"UINT16(H)"},
	{DATA_TYPE_UINT32,		"UINT32(d)"},
	{DATA_TYPE_INT32,		"INT32(d)"},
	{DATA_TYPE_DWORD_HEX,	"UINT32(H)"},
	{DATA_TYPE_STRING,		"String"}
};

int NV_Data_Type_Name_Length = sizeof(NV_Data_Type_Name)/sizeof(NV_Data_Type);




CSystemSetDlg::CSystemSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSystemSetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSystemSetDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_hIconConnect = AfxGetApp()->LoadIcon(IDI_ICON_CONNECT);
	m_hIconDisconnect = AfxGetApp()->LoadIcon(IDI_ICON_DISCONNECT);
}

void CSystemSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSystemSetDlg)
	DDX_Control(pDX, IDC_COMBO_USB_PORT, m_combo_usb_port);
	DDX_Control(pDX, IDC_COMBO_NV_DATA_TYPE, m_combo_nv_data_type);
	DDX_Control(pDX, IDC_EDIT_NVITEM_ID, m_edit_nv_id);
	DDX_Control(pDX, IDC_DISCONNECT, m_btnDisconnect);
	DDX_Control(pDX, IDC_CONNECT, m_btnConnect);
	DDX_Control(pDX, IDC_EDIT_INTERNAL_LOG, m_editDisplay);
	DDX_Control(pDX, IDC_EDIT_STATUS, m_editStatus);
	DDX_Control(pDX, IDC_RADIO_USB, m_ctrlUSB);
	DDX_Control(pDX, IDC_RADIO_UART, m_ctrlCOM1);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSystemSetDlg, CDialog)
	//{{AFX_MSG_MAP(CSystemSetDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_RADIO_USB, OnRadioUsb)
	ON_BN_CLICKED(IDC_RADIO_UART, OnRadioUart)
	ON_BN_CLICKED(IDC_CONNECT, OnConnect)
	ON_BN_CLICKED(IDC_DISCONNECT, OnDisconnect)
	ON_BN_CLICKED(IDC_Reset, OnReset)
	ON_BN_CLICKED(IDC_GET_MODE_PREF, OnGetModePref)
	ON_BN_CLICKED(IDC_GET_NET_SEL_MODE_PREF, OnGetNetSelModePref)
	ON_BN_CLICKED(IDC_GET_ACQ_ORDER_PREF, OnGetAcqOrderPref)
	ON_BN_CLICKED(IDC_GET_SVC_DOMAIN_PREF, OnGetSvcDomainPref)
	ON_BN_CLICKED(IDC_SET_MODE_PREF, OnSetModePref)
	ON_BN_CLICKED(IDC_SET_ACQ_ORDER_PREF, OnSetAcqOrderPref)
	ON_BN_CLICKED(IDC_SET_NET_SEL_MODE_PREF, OnSetNetSelModePref)
	ON_BN_CLICKED(IDC_SET_SVC_DOMAIN_PREF, OnSetSvcDomainPref)
	ON_BN_CLICKED(IDC_GET_SECURITY, OnGetSecurity)
	ON_BN_CLICKED(IDC_SET_SECURITY, OnSetSecurity)
	ON_BN_CLICKED(IDC_GET_BAND_PREF, OnGetBandPref)
	ON_BN_CLICKED(IDC_SET_BAND_PREF, OnSetBandPref)
	ON_BN_CLICKED(IDC_GET_WCDMA_CH, OnGetWcdmaCh)
	ON_BN_CLICKED(IDC_SET_WCDMA_CH, OnSetWcdmaCh)
	ON_BN_CLICKED(IDC_GET_RX_DIVERSITY, OnGetRxDiversity)
	ON_BN_CLICKED(IDC_SET_RX_DIVERSITY, OnSetRxDiversity)
	ON_BN_CLICKED(IDC_GET_TEST_MODE, OnGetTestMode)
	ON_BN_CLICKED(IDC_SET_TEST_MODE, OnSetTestMode)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_GET_NV, OnButtonGetNv)
	ON_BN_CLICKED(IDC_BUTTON_SET_NV, OnButtonSetNv)
	ON_CBN_SELENDOK(IDC_COMBO_NV_DATA_TYPE, OnSelendokComboNvDataType)
	ON_EN_CHANGE(IDC_EDIT_NVITEM_ID, OnChangeEditNvitemId)
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_Factory, OnFactory)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSystemSetDlg message handlers

BOOL CSystemSetDlg::OnInitDialog()
{
	int i,j;
	CDialog::OnInitDialog();
	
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
	
	m_nUSBPort_ID = 0xFF;
	FlatButtonStyleInit();
	for( i= 0; i< num_Setbutton; i++)
		GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	for( j= 0; j< num_Getbutton; j++)
		GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(false);

	for(i =0; i < NV_Data_Type_Name_Length; i++)
		m_combo_nv_data_type.InsertString(NV_Data_Type_Name[i].index, NV_Data_Type_Name[i].TypeName);


	m_combo_nv_data_type.SetCurSel(2);
	m_pre_nv_data_type = 0;
	m_editDisplay.SetTabStops(11);
	ZeroMemory(&m_nv_data, sizeof(m_nv_data));

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CSystemSetDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CSystemSetDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
	DrawConnectStatus();
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSystemSetDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CSystemSetDlg::OnRadioUsb() 
{
	m_nUSBPort_ID = GetPortID();
	if(m_nUSBPort_ID == -1 )
	{
		m_ctrlCOM1.SetCheck(TRUE);	
		m_ctrlUSB.SetCheck(FALSE);	
	}
	m_Port.m_SerialComm.Close();
	DrawConnectStatus();
}

void CSystemSetDlg::OnRadioUart() 
{
	int i, j;
	m_nUSBPort_ID = 0;
//	m_ctrlCOM1.SetCheck(true);	
//	m_ctrlUSB.SetCheck(false);	
	m_Port.m_SerialComm.Close();
	m_combo_usb_port.ResetContent();
	DrawConnectStatus();

	for( i= 0; i< num_Setbutton; i++)
		GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	for( j= 0; j< num_Getbutton; j++)
		GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(false);
}


int CSystemSetDlg::GetPortID()
{
	CArray<SSerInfo,SSerInfo&> asi;
	int comport_id = -1;
	int qct_comport_id = -1;
	int skt_comport_id = -1;
	int combo_index =0;
	int j;
	// Populate the list of serial ports.
	EnumSerialPorts(asi,FALSE);
	int nNum = asi.GetSize();
	CString CStrPort;
	CString CStrData;
	m_combo_usb_port.ResetContent();
	for(j = 0; j  < nNum ; j++)
	{
		if((asi[j].strFriendlyName.Find("Android") != -1)||(asi[j].strFriendlyName.Find("CDMA") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find("COM") + 3;
			comport_id = atoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
/*
		else if((asi[j].strFriendlyName.Find("LGE CDMA") != -1)||(asi[j].strFriendlyName.Find("LG CDMA USB Modem") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find("COM") + 3;
			comport_id = atoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if((asi[j].strFriendlyName.Find("LGE Android Platform USB Serial") != -1))	//COM Port 이름이 "LG CDMA...(COMx)" 이런것은 USB
		{
			int nDigitPos = asi[j].strFriendlyName.Find("COM") + 3;
			comport_id = atoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
		else if((asi[j].strFriendlyName.Find("Qualcomm") != -1)||(asi[j].strFriendlyName.Find("QCT") != -1))
		{
			int nDigitPos = asi[j].strFriendlyName.Find("COM") + 3;
			qct_comport_id = atoi(asi[j].strFriendlyName.Mid(nDigitPos)) - 1;
		}
*/
		if(asi[j].strFriendlyName.Find("COM") != -1)
		{
			int nDigitPos = asi[j].strFriendlyName.Find("COM") + 3;
			int port_id = atoi(asi[j].strFriendlyName.Mid(nDigitPos));
			CStrData.Format("COM%d", port_id);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

	}

	if(comport_id == -1)
	{
		SSerInfo si;
		if(GetVirtualSerialPort(si))
		{
			int nDigitPos = si.strFriendlyName.Find("COM") + 3;
			skt_comport_id = atoi(si.strFriendlyName.Mid(nDigitPos)) - 1;
			CStrData.Format("COM%d", skt_comport_id + 1);
			m_combo_usb_port.InsertString(combo_index++, CStrData);
		}

		if(skt_comport_id != -1)
			comport_id = skt_comport_id;
		else if(qct_comport_id != -1)
			comport_id = qct_comport_id;
	}

	m_combo_usb_port.SetCurSel(m_combo_usb_port.GetCount() -1);
	if(comport_id == -1 && m_combo_usb_port.GetCount() > 0)
	{
		m_combo_usb_port.GetLBText(m_combo_usb_port.GetCurSel(), CStrPort);
		comport_id = atoi(CStrPort.Mid(3)) -1;
	}
	else
	{
		for( j = 0; j < m_combo_usb_port.GetCount(); j++)
		{
			int port_list_id;
			m_combo_usb_port.GetLBText(j, CStrPort);
			port_list_id = atoi(CStrPort.Mid(3)) -1;
			if(	comport_id == port_list_id)
			{
				m_combo_usb_port.SetCurSel(j);
				break;
			}
		}
	}
	return comport_id;
}


void CSystemSetDlg::OnConnect()
{
	CString CStrPort;
	int CurSelId;

	CurSelId = m_combo_usb_port.GetCurSel();
	if(m_nUSBPort_ID >= 0xFF || m_ctrlCOM1.GetCheck())
	{	
		AfxMessageBox("Comport Not Selected!!");
		m_editStatus.SetWindowText("Comport Not Selected!!");
		return;
	}

	m_combo_usb_port.GetLBText(CurSelId, CStrPort);
	m_nUSBPort_ID = atoi(CStrPort.Mid(3)) -1;

	if(m_Port.m_SerialComm.GetOpenFlag())
	{
		m_editStatus.SetWindowText("Comport Already Opened!!");
		return;
	}
	

	m_Port.m_SerialComm.SetPort((COMM_PORT)m_nUSBPort_ID);
	m_Port.m_SerialComm.SetBaudRate(38400);
	if (!m_Port.m_SerialComm.Open()) 
	{	
		AfxMessageBox("Comport Open failed. First Close Comport!!");
		m_editStatus.SetWindowText("Comport Open failed. First Close Comport!!");
		return;
	}

	//AfxMessageBox("Comport Open Success!!");
	m_editStatus.SetWindowText("Comport Open Success!!");
	DrawConnectStatus();

	for(int j= 0; j< num_Getbutton; j++)
		GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(true);

}


void CSystemSetDlg::OnDisconnect()
{
	int i,j;
	m_Port.m_SerialComm.Close();
	m_editStatus.SetWindowText("Comport Closed!!");
	DrawConnectStatus();

	for( i= 0; i< num_Setbutton; i++)
		GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	for( j= 0; j< num_Getbutton; j++)
		GetDlgItem(ControlGetbuttonarrary[j])->EnableWindow(false);

}

unsigned int CSystemSetDlg::StrToHex(char* buf)
{
	int i= strlen(buf)-1;
	int n=0;
	long l=0;
	char temp[10];
	long minus = 1;
	for(int k=i;k>=0;k--)
	{
		temp[0] = buf[k];
		temp[1] = NULL;
		l=strtol(temp, NULL, 16);
		n = n+l*ttt(i-k);

		if(buf[k]=='-')
			minus = -1;
	}
	return n*minus;
}

unsigned int CSystemSetDlg::ttt(int n)
{
	if(n<=0)
		return 1;
	return ttt(n-1)*16;
}



void CSystemSetDlg::OnGetModePref() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word mode_pref;
	CFile helpfile;
	int len;
	char *help_buf;



	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}

	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = 	NV_PREF_MODE_I;	// 50061

	Request.nv_read.item_data.pref_mode.nam =0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	mode_pref = Response.nv_read.item_data.pref_mode.mode;

	Ctemp.Format("mode_pref = %d\r\n", mode_pref);
	Cresult+=Ctemp;
	
	if(helpfile.Open("SystemSet_modepref.txt",CFile::modeRead))
	{	len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}
		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();

		Cresult+=Ctemp;
	}

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);

	UpdateControlButton(IDC_SET_MODE_PREF);

}

void CSystemSetDlg::OnSetModePref() 
{
	int nRet = 0;
	unsigned short mode_pref;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;	
	CString Crequest, Ctemp, Cresult;
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, "mode_pref =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("mode_pref =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	mode_pref = atoi(search_ptr);


	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x25, 39
	Request.nv_write.item = 	NV_PREF_MODE_I;	// 50061

	Request.nv_write.item_data.pref_mode.nam = 0;
	Request.nv_write.item_data.pref_mode.mode = mode_pref;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");


}

void CSystemSetDlg::OnGetNetSelModePref() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word network_selection_mode;
	CFile helpfile;
	int len;
	char *help_buf;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}

	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = 	NV_NET_SEL_MODE_PREF_I;	// 50061

	Request.nv_read.item_data.net_sel_mode_pref.nam =0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	network_selection_mode = Response.nv_read.item_data.net_sel_mode_pref.net_sel_mode;

	Ctemp.Format("network_selection_mode = %d\r\n", network_selection_mode);
	Cresult+=Ctemp;
	
	if(helpfile.Open("SystemSet_netselmode.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);


	UpdateControlButton(IDC_SET_NET_SEL_MODE_PREF);

}

void CSystemSetDlg::OnSetNetSelModePref() 
{
	int nRet = 0;
	word network_selection_mode;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;	
	CString Crequest, Ctemp, Cresult;
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, "network_selection_mode =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("network_selection_mode =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	network_selection_mode = atoi(search_ptr);


	
	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x25, 39
	Request.nv_write.item = 	NV_NET_SEL_MODE_PREF_I;	// 50061

	Request.nv_write.item_data.net_sel_mode_pref.nam =0;;
	Request.nv_write.item_data.net_sel_mode_pref.net_sel_mode = network_selection_mode;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}


void CSystemSetDlg::OnGetAcqOrderPref() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word acq_order;
	CFile helpfile;
	int len;
	char *help_buf;

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = 	NV_ACQ_ORDER_PREF_I;	// 50061

	Request.nv_read.item_data.acq_order_pref.nam =0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	acq_order = Response.nv_read.item_data.acq_order_pref.acq_order;

	Ctemp.Format("acq_order = %d\r\n", acq_order);
	Cresult+=Ctemp;
	
	if(helpfile.Open("SystemSet_acqorder.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);



	UpdateControlButton(IDC_SET_ACQ_ORDER_PREF);

}

void CSystemSetDlg::OnSetAcqOrderPref() 
{
	int nRet = 0;
	unsigned short acq_order;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;	
	CString Crequest, Ctemp, Cresult;
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, "acq_order =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("acq_order =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	acq_order = atoi(search_ptr);


	
	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x25, 39
	Request.nv_write.item = 	NV_ACQ_ORDER_PREF_I;	// 50061

	Request.nv_write.item_data.acq_order_pref.nam =0;
	Request.nv_write.item_data.acq_order_pref.acq_order = acq_order; 

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}



void CSystemSetDlg::OnGetSvcDomainPref() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	word srv_domain;
	CFile helpfile;
	int len;
	char *help_buf;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_SERVICE_DOMAIN_PREF_I;	// 50061

	Request.nv_read.item_data.service_domain_pref.nam = 0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	srv_domain = Response.nv_read.item_data.service_domain_pref.srv_domain;

	Ctemp.Format("srv_domain = %d\r\n", srv_domain);
	Cresult+=Ctemp;
	
	if(helpfile.Open("SystemSet_srvdomain.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}
	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);


	UpdateControlButton(IDC_SET_SVC_DOMAIN_PREF);

}


void CSystemSetDlg::OnSetSvcDomainPref() 
{
	int nRet = 0;
	word srv_domain;
	char *search_ptr, *temp_ptr;

	diag_req_type Request;
	diag_rsp_type Response;	
	CString Crequest, Ctemp, Cresult;
	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

	search_ptr = strstr(search_ptr, "srv_domain =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("srv_domain =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	srv_domain = atoi(search_ptr);


	
	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x25, 39
	Request.nv_write.item = 	NV_SERVICE_DOMAIN_PREF_I;	// 50061

	Request.nv_write.item_data.service_domain_pref.nam =0;;
	Request.nv_write.item_data.service_domain_pref.srv_domain = srv_domain;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}




void CSystemSetDlg::OnReset() 
{
	m_Port.ModeReset();
	m_Port.m_SerialComm.Close();
	DrawConnectStatus();
}

void CSystemSetDlg::FlatButtonStyleInit()
{
	m_btnConnect.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, true);
	m_btnConnect.SetRounded(true);

	m_btnDisconnect.OffsetColor(CButtonST::BTNST_COLOR_BK_IN, 30, true);
	m_btnDisconnect.SetRounded(true);
}

void CSystemSetDlg::DrawConnectStatus()
{
	CClientDC dc(this);//클라이언트 dc생성
	if(m_Port.m_SerialComm.GetOpenFlag())
		dc.DrawIcon(275, 20, m_hIconConnect);
	else
		dc.DrawIcon(275, 20, m_hIconDisconnect);
}




bool CSystemSetDlg::bubble_sort_long(unsigned long data[], int n)
{
	int i, j, s;
	unsigned long t;
	for( i=0 ; i <n-1; i++)
	{
		s=1;
		for(j=1;j<n-i;j++)
		{
			if(data[j-1] >data[j])
			{
				t=data[j-1];
				data[j-1]=data[j];
				data[j]=t;
				s=0;
			}
			if(data[j-1] == data[j])
				return false;
		}
		if(s==1)break;
	}
	return true;
}

bool CSystemSetDlg::bubble_sort_short(unsigned short data[], int n)
{
	int i, j, s;
	short t;
	for( i=0 ; i <n-1; i++)
	{
		s=1;
		for(j=1;j<n-i;j++)
		{
			if(data[j-1] >data[j])
			{
				t=data[j-1];
				data[j-1]=data[j];
				data[j]=t;
				s=0;
			}
			if(data[j-1] == data[j])
				return false;
		}
		if(s==1)break;
	}
	return true;
}




void CSystemSetDlg::OnGetSecurity() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	byte rrc_integrity_enabled;
	byte rrc_ciphering_enabled;
	byte rrc_fake_security_enabled;
	CFile helpfile;
	int len;
	char *help_buf;

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_RRC_INTEGRITY_ENABLED_I;	// 50061

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	rrc_integrity_enabled = Response.nv_read.item_data.rrc_integrity_enabled;


/////////////////////////////////////////////////////////////////////////////////////////////
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_RRC_CIPHERING_ENABLED_I;	// 50061

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	rrc_ciphering_enabled = Response.nv_read.item_data.rrc_ciphering_enabled;

/////////////////////////////////////////////////////////////////////////////////////////////
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_RRC_FAKE_SECURITY_ENABLED_I;	// 50061

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}


	rrc_fake_security_enabled = Response.nv_read.item_data.rrc_fake_security_enabled;

//////////////////////////////////////////////////////////////////////////////////////////

	Ctemp.Format("rrc_integrity_enabled = %d\r\n", rrc_integrity_enabled);
	Cresult+=Ctemp;
	Ctemp.Format("rrc_ciphering_enabled = %d\r\n", rrc_ciphering_enabled);
	Cresult+=Ctemp;
	Ctemp.Format("rrc_fake_security_enabled = %d\r\n", rrc_fake_security_enabled);
	Cresult+=Ctemp;

	if(helpfile.Open("SystemSet_security.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}


	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);


	UpdateControlButton(IDC_SET_SECURITY);
}

void CSystemSetDlg::OnSetSecurity() 
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	byte rrc_integrity_enabled;
	byte rrc_ciphering_enabled;
	byte rrc_fake_security_enabled;

	CString Crequest, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "rrc_integrity_enabled =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("rrc_integrity_enabled =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	rrc_integrity_enabled = atoi(search_ptr);
	search_ptr = temp_ptr + 2;

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "rrc_ciphering_enabled =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("rrc_ciphering_enabled =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	rrc_ciphering_enabled = atoi(search_ptr);
	search_ptr = temp_ptr + 2;

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "rrc_fake_security_enabled =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("rrc_fake_security_enabled =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	rrc_fake_security_enabled = atoi(search_ptr);

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_RRC_INTEGRITY_ENABLED_I; // NV_ESN_I
	Request.nv_write.item_data.rrc_integrity_enabled = rrc_integrity_enabled;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_RRC_CIPHERING_ENABLED_I; // NV_ESN_I
	Request.nv_write.item_data.rrc_ciphering_enabled = rrc_ciphering_enabled;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Ciphering Packet Fail");
		return;
	}

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_RRC_FAKE_SECURITY_ENABLED_I; // NV_ESN_I
	Request.nv_write.item_data.rrc_fake_security_enabled = rrc_fake_security_enabled;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Fake Security Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}


void CSystemSetDlg::OnGetBandPref() 
{
	int nRet = 0;
	CString Cresult, Ctemp;

	word       band_pref;
	word       band_pref_16_31;
	uint32 band_pref_32_63;

	CFile helpfile;
	int len;
	char *help_buf;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_BAND_PREF_I;	// 50061

	Request.nv_read.item_data.band_pref.nam = 0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	band_pref = Response.nv_read.item_data.band_pref.band;

	Ctemp.Format("band_pref = 0x%04X\r\n", band_pref);
	Cresult+=Ctemp;

/////////////////////////////////////////////////////////////////////////////////////////////
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_BAND_PREF_16_31_I;	// 50061
	Request.nv_read.item_data.band_pref_16_31.nam = 0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	band_pref_16_31 = Response.nv_read.item_data.band_pref_16_31.band;

	Ctemp.Format("band_pref_16_31 = 0x%04X\r\n", band_pref_16_31);
	Cresult+=Ctemp;

/////////////////////////////////////////////////////////////////////////////////////////////
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_BAND_PREF_32_63_I;	// 50061
	Request.nv_read.item_data.band_pref_32_63.nam = 0;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	band_pref_32_63 = Response.nv_read.item_data.band_pref_32_63.band;

	Ctemp.Format("band_pref_32_63 = 0x%08X\r\n", band_pref_32_63);
	Cresult+=Ctemp;
//LTE _band_pref//
//
	/*
	Request.efs2_diag_open_req.hdr.CmdCode = 
	Request.efs2_diag_open_req.oflag = O_RDWR;
	strcpy(Request.efs2_diag_open_req.path, CMNV_EFS_ID_LTE_BANDPREF);
	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(efs2_diag_open_req_type), 3000, FALSE);
	*/








	if(helpfile.Open("SystemSet_bandpref.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}
	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);



	UpdateControlButton(IDC_SET_BAND_PREF);

}

void CSystemSetDlg::OnSetBandPref() 
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	word       band_pref;
	word       band_pref_16_31;
	uint32 band_pref_32_63;

	CString Crequest, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "band_pref =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("band_pref =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	band_pref = StrToHex(search_ptr);
	search_ptr = temp_ptr + 2;

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "band_pref_16_31 =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("band_pref_16_31 =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	band_pref_16_31 = StrToHex(search_ptr);
	search_ptr = temp_ptr + 2;

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "band_pref_32_63 =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("band_pref_32_63 =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	band_pref_32_63 = StrToHex(search_ptr);

///////////////////////////////////////////////////////////////////////////////


	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_BAND_PREF_I; // NV_ESN_I

	Request.nv_write.item_data.band_pref.nam = 0;
	Request.nv_write.item_data.band_pref.band = band_pref;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_BAND_PREF_16_31_I; // NV_ESN_I

	Request.nv_write.item_data.band_pref_16_31.nam = 0;
	Request.nv_write.item_data.band_pref_16_31.band = band_pref_16_31;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_BAND_PREF_32_63_I; // NV_ESN_I

	Request.nv_write.item_data.band_pref_32_63.nam = 0;
	Request.nv_write.item_data.band_pref_32_63.band = band_pref_32_63;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}

void CSystemSetDlg::OnGetWcdmaCh() 
{
	int nRet = 0;
	CString Cresult, Ctemp;

    BOOL                 bGCF_Flag;// 2번 

	CFile helpfile;
	int len;
	char *help_buf;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_GPRS_ANITE_GCF_I;	// 947

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	bGCF_Flag = Response.nv_read.item_data.gprs_anite_gcf;

	Ctemp.Format("GCF_Flag = %d\r\n", bGCF_Flag);

	if(helpfile.Open("SystemSet_GCFflag.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();

		Cresult+=Ctemp;
	}
	else
		Cresult += Ctemp;

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);

	UpdateControlButton(IDC_SET_WCDMA_CH);
}

void CSystemSetDlg::OnSetWcdmaCh() 
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	BOOL                 bGCF_Flag;// 2번 


	CString Crequest, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "GCF_Flag = ");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("GCF_Flag = ");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	bGCF_Flag = atoi(search_ptr);

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_GPRS_ANITE_GCF_I; // NV_ESN_I

	Request.nv_write.item_data.gprs_anite_gcf = bGCF_Flag;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}

void CSystemSetDlg::OnGetRxDiversity() 
{
	int nRet = 0;
	CString Cresult, Ctemp;

	uint8  wcdma_rx_diversity_ctrl;

	CFile helpfile;
	int len;
	char *help_buf;
	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_WCDMA_RX_DIVERSITY_CTRL_I;	// 50061

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	wcdma_rx_diversity_ctrl = Response.nv_read.item_data.wcdma_rx_diversity_ctrl;

	Cresult.Format("wcdma_rx_diversity_ctrl = %d\r\n", wcdma_rx_diversity_ctrl);

	if(helpfile.Open("SystemSet_wcdmarxdiversity.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();

		Cresult+=Ctemp;
	}

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);

	UpdateControlButton(IDC_SET_RX_DIVERSITY);

}

void CSystemSetDlg::OnSetRxDiversity() 
{
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	uint8  wcdma_rx_diversity_ctrl;

	CString Crequest, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "wcdma_rx_diversity_ctrl = ");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("wcdma_rx_diversity_ctrl =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	wcdma_rx_diversity_ctrl = atoi(search_ptr);

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_WCDMA_RX_DIVERSITY_CTRL_I; // NV_ESN_I

	Request.nv_write.item_data.wcdma_rx_diversity_ctrl = wcdma_rx_diversity_ctrl;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}

void CSystemSetDlg::OnGetTestMode() 
{
	int nRet = 0;
	CString Cresult, Ctemp;
	CFile helpfile;
	int len;
	char *help_buf;

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.nv_read.cmd_code = DIAG_NV_READ_F; // 0x26, 38
	Request.nv_read.item = NV_PRODUCTION_TEST_MODE_I;	// 50061

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	Ctemp.Format("TEST MODE = %d\r\n", Response.nv_read.item_data.production_test_mode);
	Cresult+=Ctemp;

	if(helpfile.Open("SystemSet_testmode.txt",CFile::modeRead))
	{
		len = helpfile.GetLength();

		help_buf = new char[len+1];

		if(help_buf == NULL)
			return;

		if((len=helpfile.Read(help_buf,len))){
			help_buf[len]='\0';
		}

		Ctemp.Format("%s", help_buf);
		delete help_buf;
		helpfile.Close();


		Cresult+=Ctemp;
	}

	m_editStatus.SetWindowText("Received Packet Success!!");
	m_editDisplay.SetWindowText(Cresult);

	UpdateControlButton(IDC_SET_TEST_MODE);
}

void CSystemSetDlg::OnSetTestMode() 
{
	// TODO: Add your control notification handler code here
	int nRet = 0;
	char *search_ptr, *temp_ptr;
	byte test_mode_value;
	CString Crequest, Cresult;

	m_editDisplay.GetWindowText(Crequest);

	search_ptr = LPSTR(LPCTSTR(Crequest));

///////////////////////////////////////////////////////////////////
	search_ptr = strstr(search_ptr, "TEST MODE =");
	if(search_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	search_ptr += strlen("TEST MODE =");
	temp_ptr = strstr(search_ptr, "\r\n");
	if(temp_ptr == NULL)
	{
		AfxMessageBox("잘못된 문자열이 있습니다");
		return;
	}
	*temp_ptr = 0;
	*(temp_ptr+1) = 0;
	test_mode_value = atoi(search_ptr);

///////////////////////////////////////////////////////////////////////////////

	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x26, 38
	Request.nv_write.item = NV_PRODUCTION_TEST_MODE_I; // NV_ESN_I

	Request.nv_write.item_data.production_test_mode = test_mode_value;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F || Response.nv_write.nv_stat != NV_DONE_S)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Integrity Packet Fail");
		return;
	}
	AfxMessageBox("Wirte Complete Succefully !   ");
}



void CSystemSetDlg::UpdateControlButton(int idc_number)
{
	int i;
	for(i=0; i< num_Setbutton; i++)
	{
		if(idc_number == ControlSetbuttonarrary[i])
			GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(true);
		else
			GetDlgItem(ControlSetbuttonarrary[i])->EnableWindow(false);
	}
}

void CSystemSetDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	m_Port.m_SerialComm.Close();
	CDialog::OnClose();
}

void CSystemSetDlg::OnButtonGetNv() 
{
	int nRet = 0;
	CString CStrData, CStrTemp;
	byte *data_ptr;

	data_ptr = (byte*)&Response.nv_read.item_data;

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		m_editStatus.SetWindowText("Comport Not Yet Opened. First Connect Comport!");
		return;
	}

	if(m_edit_nv_id.GetWindowTextLength() == 0)
	{
		AfxMessageBox("NV ID Not Yet Set !!");
		m_editStatus.SetWindowText("First NV ID Set!");
		return;
	}
	ZeroMemory(&Request, sizeof(diag_req_type));
	ZeroMemory(&Response, sizeof(diag_rsp_type));
	ZeroMemory(&m_nv_data, sizeof(m_nv_data));

	m_edit_nv_id.GetWindowText(CStrData);
	Request.nv_read.cmd_code = DIAG_NV_READ_F;
	Request.nv_read.item = atoi(CStrData);
	UpdateSetData();
	Request.nv_read.item_data.a_key.nam = m_nv_data[0];

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_read_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_READ_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	else if(Response.nv_read.nv_stat == NV_NOTACTIVE_S)
	{
		memset(data_ptr,0x00, sizeof(Response.nv_read.item_data));
		m_editStatus.SetWindowText("NV Item NOTACTIVE Stauts");
	}
	else if(Response.nv_read.nv_stat != NV_DONE_S)
	{
		memset(data_ptr,0x00, sizeof(Response.nv_read.item_data));
		AfxMessageBox("NV Item Read Fail");
		m_editStatus.SetWindowText("NV Item Read Fail");
	}
	else
		m_editStatus.SetWindowText("Received Packet Success!!");

	memcpy(m_nv_data, data_ptr, sizeof(diag_nv_read_req_type));

	DisplayNVData();

	UpdateControlButton(IDC_BUTTON_SET_NV);
}

void CSystemSetDlg::OnButtonSetNv() 
{
	int nRet = 0;
	CString CStrData, CStrTemp;
	char StrData[3] ={0};

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		m_editStatus.SetWindowText("Comport Not Yet Opened. First Connect Comport!");
		return;
	}	


	if(m_editDisplay.GetWindowTextLength() == 0  ||  m_editDisplay.GetWindowTextLength() == 0) {
		AfxMessageBox("NV ID or NV Value Not Yet Set!!");
		return;
	}

/*	if(!m_Packet.UnLockBossCode()){
		AfxMessageBox("Boss Code가  일치하지 않습니다.");
		return;
	}
*/
	//if(!m_Packet.EnableNVPoke()){
	//	AfxMessageBox("NV Poke 해제가 실패하였습니다.");
	//	return;
	//}

	ZeroMemory(&Request, sizeof(diag_req_type));
	ZeroMemory(&Response, sizeof(diag_rsp_type));

	m_edit_nv_id.GetWindowText(CStrData);
	Request.nv_write.cmd_code = DIAG_NV_WRITE_F; // 0x27, 39
	Request.nv_write.item = atoi(CStrData);

	ZeroMemory(m_nv_data, sizeof(m_nv_data));
	
	UpdateSetData();
	memcpy((void*)&Request.nv_write.item_data, m_nv_data, sizeof(Request.nv_write.item_data));


	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(diag_nv_write_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_NV_WRITE_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}
	else if(Response.nv_write.nv_stat == NV_READONLY_S)
	{
		AfxMessageBox("NV Item is Read Only");
		m_editStatus.SetWindowText("NV Item is Read Only");
		return;
	}
	else if(Response.nv_write.nv_stat == NV_DONE_S)
	{
		AfxMessageBox("NV Item Wirte Success");
		m_editStatus.SetWindowText("NV Item Wirte Success");
		OnButtonGetNv();
		return;
	}
	else
	{
		OnButtonGetNv();
	}
}


void CSystemSetDlg::UpdateSetData() 
{
	CString CStrData, CStrTemp;
	int data_len;
	CStrData.Empty();
	char *char_ptr, *short_ptr, *int_ptr, *devide_ptr;
	if(m_editDisplay.GetWindowTextLength() == 0)
	{
		m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
		return;
	}

	m_editDisplay.GetWindowText(CStrData);

	if(m_pre_nv_data_type == DATA_TYPE_UINT8 || m_pre_nv_data_type == DATA_TYPE_INT8) //char
	{
		data_len = 0;

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(char_ptr, "\t");
		if(devide_ptr)
			m_nv_data[data_len++] = (char)atoi(devide_ptr);

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
				m_nv_data[data_len++] = (char)atoi(devide_ptr);
		}

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(char_ptr, " ");

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
				m_nv_data[data_len++] = (char)atoi(devide_ptr);
		}
	}
	else if(m_pre_nv_data_type == DATA_TYPE_BYTE_HEX) ////char hex
	{
		data_len = 0;

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(char_ptr, "\t");
		if(devide_ptr)
			m_nv_data[data_len++] = StrToHex(devide_ptr);

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
				m_nv_data[data_len++] = StrToHex(devide_ptr);
		}

		char_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(char_ptr, " ");
		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
				m_nv_data[data_len++] = StrToHex(devide_ptr);
		}

	}

	if(m_pre_nv_data_type == DATA_TYPE_UINT16 || m_pre_nv_data_type == DATA_TYPE_INT16) //short
	{
		data_len = 0;
		short *nv_data_ptr = (short*)m_nv_data;

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(short_ptr, "\t");
		if(devide_ptr)
		{
			*(nv_data_ptr + data_len) = (short)atoi(devide_ptr);
			data_len++;
		}

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (short)atoi(devide_ptr);
				data_len++;
			}
		}

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(short_ptr, " ");
		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (short)atoi(devide_ptr);
				data_len++;
			}
		}
	}
	else if( m_pre_nv_data_type == DATA_TYPE_WORD_HEX) //short hex
	{
		data_len = 0;
		short *nv_data_ptr = (short*)m_nv_data;

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(short_ptr, "\t");
		if(devide_ptr)
		{
			*(nv_data_ptr + data_len) = (short)StrToHex(devide_ptr);
			data_len++;
		}

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (short)StrToHex(devide_ptr);
				data_len++;
			}
		}

		short_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(short_ptr, " ");
		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (short)StrToHex(devide_ptr);
				data_len++;
			}
		}

	}

	if(m_pre_nv_data_type == DATA_TYPE_UINT32 || m_pre_nv_data_type == DATA_TYPE_INT32) //int
	{
		data_len = 0;
		int *nv_data_ptr = (int*)m_nv_data;

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(int_ptr, "\t");
		if(devide_ptr)
		{
			*(nv_data_ptr + data_len) = (int)atoi(devide_ptr);
			data_len++;
		}

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (int)atoi(devide_ptr);
				data_len++;
			}
		}

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(int_ptr, " ");
		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (int)atoi(devide_ptr);
				data_len++;
			}
		}
	}
	else if( m_pre_nv_data_type == DATA_TYPE_DWORD_HEX) //int hex
	{
		data_len = 0;
		int *nv_data_ptr = (int*)m_nv_data;

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(int_ptr, "\t");
		if(devide_ptr)
		{
			*(nv_data_ptr + data_len) = (int)StrToHex(devide_ptr);
			data_len++;
		}

		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL,"\t");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (int)StrToHex(devide_ptr);
				data_len++;
			}
		}

		int_ptr = LPSTR(LPCTSTR(CStrData));
		devide_ptr = strtok(int_ptr, " ");
		
		while(devide_ptr != NULL)
		{
			devide_ptr = strtok(NULL," ");
			if(devide_ptr)
			{
				*(nv_data_ptr + data_len) = (int)StrToHex(devide_ptr);
				data_len++;
			}
		}

	}
	else if(m_pre_nv_data_type == DATA_TYPE_STRING) //string
	{
		memcpy(m_nv_data, LPSTR(LPCTSTR(CStrData)), CStrData.GetLength());
		data_len = CStrData.GetLength();
	}

	DisplayNVData();

	m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
}


void CSystemSetDlg::OnSelendokComboNvDataType() 
{
	CString CStrData, CStrTemp;
	CStrData.Empty();
	if(m_editDisplay.GetWindowTextLength() == 0 && m_pre_nv_data_type != DATA_TYPE_STRING)
	{
		m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
		return;
	}

	DisplayNVData();

	m_pre_nv_data_type = m_combo_nv_data_type.GetCurSel();
}


void CSystemSetDlg::OnChangeEditNvitemId() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	if(m_edit_nv_id.GetWindowTextLength() == 0)
	{
		UpdateControlButton(-1);
		return;
	}
	else
	{
//		UpdateControlButton(IDC_BUTTON_SET_NV);
	}
}

BOOL CSystemSetDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
    if( pMsg->message == WM_KEYDOWN )
     {
          if( pMsg->wParam == VK_RETURN )
          {
               //OnConnect();
               return TRUE;
          }
     } 
	
	return CDialog::PreTranslateMessage(pMsg);
}



void CSystemSetDlg::DisplayNVData()
{
	CString CStrTemp, CStrData;
	int i;
	CStrData.Empty();

	if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_UINT8) // unsigned 1
	{
		for(i =0; i< sizeof(Response.nv_read.item_data); i++)
		{
			CStrTemp.Format("%u ", *(m_nv_data+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_INT8) // signed 1
	{
		char* signed_nv_data_ptr = (char*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data); i++)
		{
			CStrTemp.Format("%d ", *(signed_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_BYTE_HEX) //unsigned 1 HEX
	{
		for(i =0; i< sizeof(Response.nv_read.item_data); i++)
		{
			CStrTemp.Format("%02X\t", *(m_nv_data+i));
			CStrData += CStrTemp;
		}
	}

	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_UINT16) // unsigned 2
	{
		word* unsigned_nv_data_ptr = (word*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/2; i++)
		{
			CStrTemp.Format("%u ", *(unsigned_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_INT16) // signed 2
	{
		short* signed_nv_data_ptr = (short*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/2; i++)
		{
			CStrTemp.Format("%d ", *(signed_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_WORD_HEX) // unsigned 2 HEX
	{
		word* unsigned_nv_data_ptr = (word*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/2; i++)
		{
			CStrTemp.Format("%04X\t", *(unsigned_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}

	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_UINT32) // unsigned 4
	{
		unsigned int* unsigned_nv_data_ptr = (unsigned int*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/4; i++)
		{
			CStrTemp.Format("%u ", *(unsigned_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_INT32) // signed 4
	{
		int* signed_nv_data_ptr = (int*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/4; i++)
		{
			CStrTemp.Format("%d ", *(signed_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}
	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_DWORD_HEX) // unsigned 4 HEX
	{
		unsigned int* unsigned_nv_data_ptr = (unsigned int*)m_nv_data;
		for(i =0; i< sizeof(Response.nv_read.item_data)/4; i++)
		{
			CStrTemp.Format("%08X\t", *(unsigned_nv_data_ptr+i));
			CStrData += CStrTemp;
		}
	}


	else if(m_combo_nv_data_type.GetCurSel() == DATA_TYPE_STRING) // String
	{
		CStrTemp.Format("%s", m_nv_data);
		CStrData += CStrTemp;
	}
	m_editDisplay.SetWindowText(CStrData);	

}

void CSystemSetDlg::OnFactory() 
{
	// TODO: Add your control notification handler code here
	int nRet = 0;

	if(!m_Port.m_SerialComm.GetOpenFlag())
	{
		AfxMessageBox("Comport Not Yet Opened. First Connect Comport!");
		return;
	}
	Request.testmode_req.cmd_code = DIAG_TEST_MODE_F; //250
	Request.testmode_req.sub1_cmd = TEST_MODE_FACTORY_RESET_TEST;	// 50
	Request.testmode_req.sub2_cmd = FACTORY_RESET_CHECK;

	nRet =m_Port.AsyncTxRx(&Request, &Response, sizeof(testmode_req_type), 3000, FALSE);

	if(nRet != RX_ACK || Response.cmd_code != DIAG_TEST_MODE_F)
	{
		AfxMessageBox("Receive Packet Fail");
		m_editStatus.SetWindowText("Receive Packet Fail");
		return;
	}

	m_Port.ModeReset();
	m_Port.m_SerialComm.Close();
	DrawConnectStatus();

	AfxMessageBox("Factory Reset Preocedure Complete !   ");

}
