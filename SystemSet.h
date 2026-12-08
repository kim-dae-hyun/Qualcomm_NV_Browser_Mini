// SystemSet.h : main header file for the SystemSet application
//

#if !defined(AFX_SystemSet_H__678051E1_72EC_4BBC_A24F_D6D8CF0FD484__INCLUDED_)
#define AFX_SystemSet_H__678051E1_72EC_4BBC_A24F_D6D8CF0FD484__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CSystemSetApp:
// See SystemSet.cpp for the implementation of this class
//

class CSystemSetApp : public CWinApp
{
public:
	CSystemSetApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSystemSetApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSystemSetApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SystemSet_H__678051E1_72EC_4BBC_A24F_D6D8CF0FD484__INCLUDED_)
