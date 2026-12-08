# Microsoft Developer Studio Project File - Name="SystemSet" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=SystemSet - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "SystemSet.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "SystemSet.mak" CFG="SystemSet - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "SystemSet - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "SystemSet - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SystemSet - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x412 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x412 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 Setupapi.lib /nologo /subsystem:windows /machine:I386
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy ".\release\SystemSet.exe" "C:\LG Electronics\SystemSet\SystemSet.exe"	copy ".\release\SystemSet.exe" "C:\LG Electronics\SystemSet.exe"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "SystemSet - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x412 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x412 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 Setupapi.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept

!ENDIF 

# Begin Target

# Name "SystemSet - Win32 Release"
# Name "SystemSet - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\InternalLogHelpDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\SystemSet.cpp
# End Source File
# Begin Source File

SOURCE=.\SystemSet.rc
# End Source File
# Begin Source File

SOURCE=.\SystemSetDlg.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\InternalLogHelpDlg.h
# End Source File
# Begin Source File

SOURCE=.\InternalLogItem.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\SystemSet.h
# End Source File
# Begin Source File

SOURCE=.\SystemSetDlg.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\bitmap4.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Connect.ico
# End Source File
# Begin Source File

SOURCE=.\res\Disconnect.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon1.ico
# End Source File
# Begin Source File

SOURCE=.\res\idr_main.ico
# End Source File
# Begin Source File

SOURCE=.\res\SystemSet.ico
# End Source File
# Begin Source File

SOURCE=.\res\SystemSet.rc2
# End Source File
# End Group
# Begin Group "Communication"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Communication\2dload.h
# End Source File
# Begin Source File

SOURCE=.\Communication\api.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Async.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\Async.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Comdef.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Commport.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\Commport.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Diagcmd.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Diagpkt.h
# End Source File
# Begin Source File

SOURCE=.\Communication\EnumSerial.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\EnumSerial.h
# End Source File
# Begin Source File

SOURCE=.\Communication\ERROR_DEF.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Fs_fcntl.h
# End Source File
# Begin Source File

SOURCE=.\Communication\ftm.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Hs.h
# End Source File
# Begin Source File

SOURCE=.\Communication\LGComm.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\LGComm.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Nv.h
# End Source File
# Begin Source File

SOURCE=.\Communication\PacketProcess.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\PacketProcess.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Port.cpp
# End Source File
# Begin Source File

SOURCE=.\Communication\Port.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Queue.h
# End Source File
# Begin Source File

SOURCE=.\Communication\Rex.h
# End Source File
# End Group
# Begin Group "UI"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\UI\BtnST.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\BtnST.h
# End Source File
# Begin Source File

SOURCE=.\UI\WinXPButtonST.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\WinXPButtonST.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
