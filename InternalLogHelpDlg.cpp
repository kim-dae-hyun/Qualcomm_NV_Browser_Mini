// InternalLogHelpDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SystemSet.h"
#include "InternalLogHelpDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// InternalLogHelpDlg dialog


InternalLogHelpDlg::InternalLogHelpDlg(CWnd* pParent /*=NULL*/)
	: CDialog(InternalLogHelpDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(InternalLogHelpDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void InternalLogHelpDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(InternalLogHelpDlg)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(InternalLogHelpDlg, CDialog)
	//{{AFX_MSG_MAP(InternalLogHelpDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// InternalLogHelpDlg message handlers


BOOL InternalLogHelpDlg::OnInitDialog()
{
	CFile helpfile;
	int len;
	char *help_buf;
	
	CDialog::OnInitDialog();

	helpfile.Open("help.txt",CFile::modeRead);
	len = helpfile.GetLength();

	help_buf = new char[len+1];

	if(help_buf == NULL)
		return FALSE;

	if((len=helpfile.Read(help_buf,len))){
		help_buf[len]='\0';
	
	m_editHelp.SetWindowText(help_buf);
	}
	delete help_buf;
	return true;
}

