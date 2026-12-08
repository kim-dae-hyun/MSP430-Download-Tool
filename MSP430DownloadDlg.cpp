
// MSP430DownloadDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "MSP430Download.h"
#include "MSP430DownloadDlg.h"
#include "afxdialogex.h"

#include "StdUseCase.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

extern sRTE_t g_RTE;
extern sDef_t g_Def;
extern int32_t BPAddr[];
HWND DownloadHwnd = NULL;
extern FILE* lfile;

UINT DownloadThread(LPVOID lpData);
UINT BeepThread(LPVOID lpData);

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CMSP430DownloadDlg 대화 상자



CMSP430DownloadDlg::CMSP430DownloadDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_MSP430Download_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMSP430DownloadDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_PATH, mEditPath);
	DDX_Control(pDX, IDC_COMBO_COMPORT, mComboPort);
	DDX_Control(pDX, IDC_CHECK_MANUAL_PORT, mCheckManualPort);
	//  DDX_Control(pDX, IDC_RADIO_ERASE_ALL, mRadioEraseAll);

	DDX_Control(pDX, IDC_CHECK_FET_FW_CHECK, mCheckFetFwCheck);
	DDX_Control(pDX, IDC_PROGRESS_DOWNLOAD, mProgressDownload);
	DDX_Control(pDX, IDC_EDIT_STATUS, mEditStatus);
	DDX_Control(pDX, IDC_CHECK_VERIFY, mCheckVerify);
	DDX_Control(pDX, IDC_CHECK_RESET, mCheckReboot);
	DDX_Control(pDX, IDC_CHECK_BEEP, mCheckBeep);
	DDX_Control(pDX, IDC_BUTTON_DOWNLOAD, mButtonDownload);

	DDX_Control(pDX, IDC_CHECK_LOG_SAVE, mCheckLogSave);
	DDX_Control(pDX, IDC_RADIO_NO_ERASE, mRadioNoErase);
	//  DDX_Control(pDX, IDC_RADIO_ERASE_MAIN, mRadioEraseMain);
	//  DDX_Radio(pDX, IDC_RADIO_ERASE_ALL, mRadioErase);
	DDX_Control(pDX, IDC_RADIO_ERASE_ALL, mRadioEraseAll);
	DDX_Control(pDX, IDC_RADIO_ERASE_MAIN, mRadioEraseMain);
}

BEGIN_MESSAGE_MAP(CMSP430DownloadDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_PATH, &CMSP430DownloadDlg::OnBnClickedButtonPath)
	ON_BN_CLICKED(IDC_CHECK_MANUAL_PORT, &CMSP430DownloadDlg::OnBnClickedCheckManualPort)
	ON_CBN_SELCHANGE(IDC_COMBO_COMPORT, &CMSP430DownloadDlg::OnCbnSelchangeComboComport)
	ON_BN_CLICKED(IDC_RADIO_ERASE_ALL, &CMSP430DownloadDlg::OnBnClickedRadioEraseAll)
	ON_BN_CLICKED(IDC_RADIO_ERASE_MAIN, &CMSP430DownloadDlg::OnBnClickedRadioEraseMain)
	ON_BN_CLICKED(IDC_CHECK_FET_FW_CHECK, &CMSP430DownloadDlg::OnBnClickedCheckFetFwCheck)
	ON_BN_CLICKED(IDC_BUTTON_DOWNLOAD, &CMSP430DownloadDlg::OnBnClickedButtonDownload)
	ON_BN_CLICKED(IDC_CHECK_VERIFY, &CMSP430DownloadDlg::OnBnClickedCheckVerify)
	ON_MESSAGE(WM_DOWNLOAD_FAILED, &CMSP430DownloadDlg::OnDownloadFailed)
	ON_MESSAGE(WM_DOWNLOAD_SUCCESS, &CMSP430DownloadDlg::OnDownloadSuccess)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_DOWNLOAD_PROGRESS, &CMSP430DownloadDlg::OnDownloadProgress)
	ON_BN_CLICKED(IDC_RADIO_NO_ERASE, &CMSP430DownloadDlg::OnBnClickedRadioNoErase)
END_MESSAGE_MAP()


// CMSP430DownloadDlg 메시지 처리기

BOOL CMSP430DownloadDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	if (!mCheckManualPort.GetCheck())
	{
		GetDlgItem(IDC_COMBO_COMPORT)->EnableWindow(FALSE);
	}

	mFetFwCheck = TRUE;
	mManualPort = FALSE;
	mCheckVerify.SetCheck(TRUE);
	mVerifyCheck = TRUE;
	mCheckFetFwCheck.SetCheck(TRUE);
	mCheckBeep.SetCheck(TRUE);
	mCheckLogSave.SetCheck(TRUE);


	m_redcolor = RGB(255, 0, 0);                      // red
	m_greencolor = RGB(0, 255, 0);                     // blue
	m_textcolor = RGB(240, 240, 240);                 // white text
	m_redbrush.CreateSolidBrush(m_redcolor);      // red background
	m_greenbrush.CreateSolidBrush(m_greencolor);    // blue background
	m_whitebrush.CreateSolidBrush(m_textcolor);

	mDownloadPass = DN_RESULT_INIT;
		pfont = mEditStatus.GetFont();
	memcpy(&m_bakfont, pfont, sizeof(CFont));
	
	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfCharSet = 0x81;// 한글 Character Set
	lf.lfHeight = 80;// 20 point 크기
	strcpy(lf.lfFaceName, "맑은고딕"); // 궁서체로 font setting
	m_font.CreateFontIndirect(&lf);

	mProgressDownload.SetRange(0, 90);


	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfCharSet = 0x81;// 한글 Character Set
	lf.lfHeight = 30;// 20 point 크기
	strcpy(lf.lfFaceName, "맑은고딕"); // 궁서체로 font setting
	VERIFY(mbFont.CreateFontIndirect(&lf));  // create the font

	mButtonDownload.SetFont(&mbFont);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CMSP430DownloadDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CMSP430DownloadDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CMSP430DownloadDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CMSP430DownloadDlg::OnBnClickedButtonPath()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CString szFilter("Binary (*.hex;*.txt;*.a43;*.int)|*.hex;*.txt;*a43;*.int|All Files(*.*)|*.*||");
	CFileDialog dlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);

	if (IDOK != dlg.DoModal())
		return;
	mBinPath = dlg.GetPathName();
	mEditPath.SetWindowText(mBinPath);

}


void CMSP430DownloadDlg::OnBnClickedCheckManualPort()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!mCheckManualPort.GetCheck())
	{
		GetDlgItem(IDC_COMBO_COMPORT)->EnableWindow(FALSE);
		mManualPort = FALSE;
	}
	else
	{
		GetDlgItem(IDC_COMBO_COMPORT)->EnableWindow(TRUE);
		mManualPort = TRUE;
		getSerialPort();
		//GetPortID();
		mComboPort.GetWindowText(mComPortStr);

	}
}


void CMSP430DownloadDlg::getSerialPort()
{
	//http://stackoverflow.com/questions/1388871/how-do-i-get-a-list-of-available-serial-ports-in-win32  
	//HKEY_LOCAL_MACHINE\HARDWARE\DEVICEMAP\SERIALCOMM 에  시리얼포트 번호들이 등록되어 있음.  
	//  
	//레지스터 읽어오면 됨. 코드는 아래 링크에서 가져옴  
	//http://www.devpia.com/MAEUL/Contents/Detail.aspx?BoardID=50&MAEULNo=20&no=887656&ref=887655  
	HKEY hKey;

	//https://msdn.microsoft.com/ko-kr/library/windows/desktop/ms724895(v=vs.85).aspx  
	//오픈할 레지스터 키에 대한 기본키 이름  
	//오픈할 레지스터 서브키 이름  
	//레지스터키에 대한 핸들  
	RegOpenKey(HKEY_LOCAL_MACHINE, TEXT("HARDWARE\\DEVICEMAP\\SERIALCOMM"), &hKey);

	TCHAR szData[20], szName[100];
	DWORD index = 0, dwSize = 100, dwSize2 = 20, dwType = REG_SZ;
	mComboPort.ResetContent();
	memset(szData, 0x00, sizeof(szData));
	memset(szName, 0x00, sizeof(szName));


	//https://msdn.microsoft.com/en-us/library/windows/desktop/ms724865(v=vs.85).aspx  
	//hKey - 레지스터키 핸들  
	//index - 값을 가져올 인덱스.. 다수의 값이 있을 경우 필요  
	//szName - 항목값이 저장될 배열  
	//dwSize - 배열의 크기  
	while (ERROR_SUCCESS == RegEnumValue(hKey, index, szName, &dwSize, NULL, NULL, NULL, NULL))
	{
		//https://msdn.microsoft.com/en-us/library/windows/desktop/ms724911(v=vs.85).aspx  
		//szName-레지터스터 항목의 이름  
		//dwType-항목의 타입, 여기에서는 널로 끝나는 문자열  
		//szData-항목값이 저장될 배열  
		//dwSize2-배열의 크기  
		RegQueryValueEx(hKey, szName, NULL, &dwType, (LPBYTE)szData, &dwSize2);
		mComboPort.InsertString(index, CString(szData));
		if (StrStr(szName, _T("ProlificSerial")))
			mComboPort.SetCurSel(index);
		memset(szData, 0x00, sizeof(szData));
		memset(szName, 0x00, sizeof(szName));
		dwSize = 100;
		dwSize2 = 20;
		index++;
	}
	RegCloseKey(hKey);
	if (mComboPort.GetCurSel() == -1)
		mComboPort.SetCurSel(0);
}

void CMSP430DownloadDlg::OnCbnSelchangeComboComport()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mComboPort.GetWindowText(mComPortStr);
}


void CMSP430DownloadDlg::OnBnClickedRadioEraseAll()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mRadioEraseAll.SetCheck(TRUE);
	mRadioEraseMain.SetCheck(FALSE);
	mRadioNoErase.SetCheck(FALSE);

}


void CMSP430DownloadDlg::OnBnClickedRadioEraseMain()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mRadioEraseAll.SetCheck(FALSE);
	mRadioEraseMain.SetCheck(TRUE);
	mRadioNoErase.SetCheck(FALSE);
}

void CMSP430DownloadDlg::OnBnClickedRadioNoErase()
{
	mRadioEraseAll.SetCheck(FALSE);
	mRadioEraseMain.SetCheck(FALSE);
	mRadioNoErase.SetCheck(TRUE);
}


void CMSP430DownloadDlg::OnBnClickedCheckFetFwCheck()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mFetFwCheck = mCheckFetFwCheck.GetCheck();

}


void CMSP430DownloadDlg::OnBnClickedCheckVerify()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (mCheckVerify.GetCheck() == FALSE)
	{
		AfxMessageBox("Warning:If you uncheck this option, it could not be sure downloading successfully", MB_ICONWARNING);
		mVerifyCheck = FALSE;
	}
	else
		mVerifyCheck = TRUE;
}


void CMSP430DownloadDlg::OnBnClickedButtonDownload()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString StrTemp;
	mDownloadPass = DN_RESULT_INIT;
	Invalidate();
	mEditStatus.SetWindowTextA("");
	mProgressDownload.SetPos(0);
	mEditStatus.SetFont(&m_bakfont);

	mEditPath.GetWindowTextA(StrTemp);
	if (StrTemp.GetLength() == 0)
	{
		AfxMessageBox("Download File is not selected", MB_ICONERROR);
		return;
	}

	if (!mRadioEraseAll.GetCheck() && !mRadioEraseMain.GetCheck() && !mRadioNoErase.GetCheck())
	{
		AfxMessageBox("Erase Option is not selected", MB_ICONERROR);
		return;
	}

	GetDlgItem(IDC_STATIC_PATH)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_PATH)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_PATH)->EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC_ERASE_OPTION)->EnableWindow(FALSE);	
	GetDlgItem(IDC_RADIO_ERASE_ALL)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_ERASE_MAIN)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_NO_ERASE)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_FET_FW_CHECK)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_VERIFY)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_RESET)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_BEEP)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_MANUAL_PORT)->EnableWindow(FALSE);
	GetDlgItem(IDC_STATIC_COM)->EnableWindow(FALSE);
	GetDlgItem(IDC_COMBO_COMPORT)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_DOWNLOAD)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_LOG_SAVE)->EnableWindow(FALSE);


	AfxBeginThread(DownloadThread, (LPVOID)this);

}

UINT DownloadThread(LPVOID lpData)
{
	int argc = 0;
	char *argv[10];
	int i;
	EXIT_CODE exit_code_v;
	CString StrTemp;
	#define EXE_FILE "MSP430Flasher.exe"
	#define ERASE_ALL "ERASE_ALL"
	#define ERASE_MAIN "ERASE_MAIN"
	#define NO_ERASE "NO_ERASE"

	CMSP430DownloadDlg* pDwnDlg = (CMSP430DownloadDlg*)lpData;
	DownloadHwnd = pDwnDlg->GetSafeHwnd();

	argv[argc] = new char[sizeof(EXE_FILE) + 1];
	strcpy(argv[argc], EXE_FILE);
	argc++;

	if (pDwnDlg->mManualPort)
	{
		argv[argc] = new char[3];
		strcpy(argv[argc], "-i");
		argc++;

		argv[argc] = new char[8];
		CString strport;
		pDwnDlg->mComboPort.GetWindowTextA(strport);
		strcpy(argv[argc], strport);
		argc++;
	}

	argv[argc] = new char[3];
	strcpy(argv[argc], "-w");
	argc++;


	pDwnDlg->mEditPath.GetWindowTextA(StrTemp);
	argv[argc] = new char[StrTemp.GetLength() + 3];
	//strcpy(argv[argc], "\"");
	strcpy(argv[argc], StrTemp);
	//strcat(argv[argc], "\"");
	argc++;

	argv[argc] = new char[3];
	strcpy(argv[argc], "-e");
	argc++;
	if (pDwnDlg->mRadioEraseAll.GetCheck())
	{
		argv[argc] = new char[sizeof(ERASE_ALL) + 1];
		strcpy(argv[argc], ERASE_ALL);
		argc++;
	}
	else if(pDwnDlg->mRadioEraseMain.GetCheck())
	{
		argv[argc] = new char[sizeof(ERASE_MAIN) + 1];
		strcpy(argv[argc], ERASE_MAIN);
		argc++;
	}
	else
	{
		argv[argc] = new char[sizeof(NO_ERASE) + 1];
		strcpy(argv[argc], NO_ERASE);
		argc++;
	}

	if (pDwnDlg->mVerifyCheck)
	{
		argv[argc] = new char[3];
		strcpy(argv[argc], "-v");
		argc++;
	}

	if (!pDwnDlg->mCheckLogSave.GetCheck())
	{
		argv[argc] = new char[3];
		strcpy(argv[argc], "-g");
		argc++;
	}

	if (pDwnDlg->mCheckReboot.GetCheck())
	{
		argv[argc] = new char[8];
		strcpy(argv[argc], "-z[VCC]");
		argc++;
	}

	exit_code_v = download(argc, argv);

	if (exit_code_v == EXIT_NO_ERROR)
	{
		if (DownloadHwnd)
			::PostMessage(DownloadHwnd, WM_DOWNLOAD_SUCCESS, 0, 0);
	}
	else
	{
		if (DownloadHwnd)
			::PostMessage(DownloadHwnd, WM_DOWNLOAD_FAILED, 0, 0);
	}

	for (i = 0; i < argc; i++)
	{
		delete argv[i];
	}

	return 0;
}



afx_msg LRESULT CMSP430DownloadDlg::OnDownloadFailed(WPARAM wParam, LPARAM lParam)
{
	mDownloadPass = DN_RESULT_FAIL;
	if (mCheckBeep.GetCheck())
	{
		AfxBeginThread(BeepThread, (LPVOID)this);
		//	Beep(1760, 700);
	}


	//mEditStatus.SetFont((CFont*)&m_font, FALSE);
	Print_N_Log(ERR_MSG, "* FAIL!!");
	Print_N_Log(ONE_LINE_MSG, "--------------------------------------------------------------------------");
	if (lfile != NULL)
	{
		fclose(lfile);
	}
	
	
	Invalidate();
	ControlReEnalbe();
	return 0;
}


afx_msg LRESULT CMSP430DownloadDlg::OnDownloadSuccess(WPARAM wParam, LPARAM lParam)
{
	mDownloadPass = DN_RESULT_PASS;
	if (mCheckBeep.GetCheck())
	{
		AfxBeginThread(BeepThread, (LPVOID)this);
		//Beep(560, 200);
		//Beep(560, 200);
	}
	//if (::IsWindow(m_hWnd))

	Print_N_Log(ERR_MSG, "* PASS!!");

	Print_N_Log(ONE_LINE_MSG, "--------------------------------------------------------------------------");
	if (lfile != NULL)
	{
		fclose(lfile);
	}
	
	mEditStatus.SetFont((CFont*)&m_font, FALSE);
	mEditStatus.SetWindowText("PASS!!");
	Invalidate();

	ControlReEnalbe();

	return 0;
}


HBRUSH CMSP430DownloadDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	COLORREF RedColor = 0x000000FF;

	CBrush BackgroundRed(RedColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			if (pWnd->GetDlgCtrlID() == IDC_EDIT_STATUS)
			{
				if (mDownloadPass == DN_RESULT_FAIL)
				{
					pDC->SetBkColor(m_redcolor);
					return m_redbrush;
				}
				else if (mDownloadPass == DN_RESULT_PASS)
				{
					pDC->SetBkColor(m_greencolor);
					return m_greenbrush;
				}
				else
				{
					pDC->SetBkColor(m_textcolor);
					return m_whitebrush;
				}
			}
		}
		break;
	}
	

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CMSP430DownloadDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	m_whitebrush.DeleteObject();
	m_redbrush.DeleteObject();
	m_greenbrush.DeleteObject();
	m_font.DeleteObject();
	mbFont.DeleteObject();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CMSP430DownloadDlg::ControlReEnalbe()
{
	GetDlgItem(IDC_STATIC_PATH)->EnableWindow(TRUE);
	GetDlgItem(IDC_BUTTON_PATH)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_PATH)->EnableWindow(TRUE);
	GetDlgItem(IDC_STATIC_ERASE_OPTION)->EnableWindow(TRUE);
	GetDlgItem(IDC_RADIO_ERASE_ALL)->EnableWindow(TRUE);
	GetDlgItem(IDC_RADIO_ERASE_MAIN)->EnableWindow(TRUE);
	GetDlgItem(IDC_RADIO_NO_ERASE)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_FET_FW_CHECK)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_VERIFY)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_RESET)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_BEEP)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_MANUAL_PORT)->EnableWindow(TRUE);
	GetDlgItem(IDC_STATIC_COM)->EnableWindow(TRUE);
	GetDlgItem(IDC_CHECK_LOG_SAVE)->EnableWindow(TRUE);
	if (mCheckManualPort.GetCheck())
	{
		GetDlgItem(IDC_COMBO_COMPORT)->EnableWindow(TRUE);
	}
	GetDlgItem(IDC_BUTTON_DOWNLOAD)->EnableWindow(TRUE);

	PostMessage(WM_SETFOCUS, 0, 0);

}


UINT BeepThread(LPVOID lpData)
{
	CMSP430DownloadDlg* pDwnDlg = (CMSP430DownloadDlg*)lpData;
	
	if (pDwnDlg->mDownloadPass == DN_RESULT_PASS)
	{
		Beep(560, 150);
		Beep(560, 150);
	}
	else
	{
		Beep(1760, 700);
	}
	return 0;
}



BOOL CMSP430DownloadDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_SPACE)
		{
			OnBnClickedButtonDownload();
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}




afx_msg LRESULT CMSP430DownloadDlg::OnDownloadProgress(WPARAM wParam, LPARAM lParam)
{
	mProgressDownload.SetPos(wParam);
	return 0;
}


void CAboutDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if (lfile != NULL)
	{
		fclose(lfile);
	}
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

