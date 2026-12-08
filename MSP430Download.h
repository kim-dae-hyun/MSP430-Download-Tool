
// MSP430Download.h : PROJECT_NAME 응용 프로그램에 대한 주 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"		// 주 기호입니다.


// CMSP430DownloadApp:
// 이 클래스의 구현에 대해서는 MSP430Download.cpp을 참조하십시오.
//

class CMSP430DownloadApp : public CWinApp
{
public:
	CMSP430DownloadApp();

// 재정의입니다.
public:
	virtual BOOL InitInstance();

// 구현입니다.

	DECLARE_MESSAGE_MAP()
};

extern CMSP430DownloadApp theApp;


#define WM_FET_FW_PROGRESS_UPDATE (WM_USER+1)
#define WM_FEW_FW_PROGRASSBAR_EXIT (WM_USER+2)
#define WM_FEW_FW_PROGRASS_TEXT_UPDATE (WM_USER+3)
#define WM_DOWNLOAD_FAILED  (WM_USER+4)
#define WM_DOWNLOAD_SUCCESS  (WM_USER+5)
#define WM_DOWNLOAD_PROGRESS (WM_USER+6)