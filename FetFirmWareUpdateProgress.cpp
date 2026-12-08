// FetFirmWareUpdateProgress.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MSP430Download.h"
#include "FetFirmWareUpdateProgress.h"
#include "afxdialogex.h"

HWND FetFwUpgradeProgBarHwnd =NULL;

typedef enum UPDATE_STATUS_MESSAGES {
	BL_INIT = 0, /**< Initializing Update Bootloader */
	BL_ERASE_INT_VECTORS = 1, /**< Erasing mapped interrupt vectors */
	BL_ERASE_FIRMWARE = 2, /**< Erasing firmware memory section */
	BL_PROGRAM_FIRMWARE = 3, /**< Program new firmware */
	BL_DATA_BLOCK_PROGRAMMED = 4, /**< One data block of the new firmware was successfully programmed */
	BL_EXIT = 5, /**< Exit Update Bootlader and reboot firmware */
	BL_UPDATE_DONE = 6, /**< Update was successfully finished */
	BL_UPDATE_ERROR = 7, /**< An error occured during firmware update */
	BL_WAIT_FOR_TIMEOUT = 8 /**< An error occured during firmware update */
} UPDATE_STATUS_MESSAGES_t;
// CFetFirmWareUpdateProgress 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFetFirmWareUpdateProgress, CDialogEx)

CFetFirmWareUpdateProgress::CFetFirmWareUpdateProgress(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_FET_UPGRADE, pParent)
{

}

CFetFirmWareUpdateProgress::~CFetFirmWareUpdateProgress()
{
}

void CFetFirmWareUpdateProgress::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS_FET_UPDATE, mProgressBar);
	DDX_Control(pDX, IDC_STATIC_TEXT, mEditStatus);
}


BEGIN_MESSAGE_MAP(CFetFirmWareUpdateProgress, CDialogEx)
	ON_MESSAGE(WM_FET_FW_PROGRESS_UPDATE, &CFetFirmWareUpdateProgress::OnProgressUpdate)
	ON_MESSAGE(WM_FEW_FW_PROGRASSBAR_EXIT, &CFetFirmWareUpdateProgress::OnPrograssbarExit)
	ON_MESSAGE(WM_FEW_FW_PROGRASS_TEXT_UPDATE, &CFetFirmWareUpdateProgress::OnPrograssTextUpdate)
END_MESSAGE_MAP()


// CFetFirmWareUpdateProgress 메시지 처리기입니다.


BOOL CFetFirmWareUpdateProgress::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	mProgressBar.SetRange(0, 100);
	FetFwUpgradeProgBarHwnd = GetSafeHwnd();
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


afx_msg LRESULT CFetFirmWareUpdateProgress::OnProgressUpdate(WPARAM wParam, LPARAM lParam)
{
	mProgressBar.SetPos(wParam);
	return 0;
}


afx_msg LRESULT CFetFirmWareUpdateProgress::OnPrograssbarExit(WPARAM wParam, LPARAM lParam)
{
	CDialog::OnOK();
	return 0;
}


afx_msg LRESULT CFetFirmWareUpdateProgress::OnPrograssTextUpdate(WPARAM wParam, LPARAM lParam)
{
	CString strtemp;
	switch (wParam)
	{
		case BL_INIT:
			strtemp.Format("Initializing Update Bootloader");
			break;
		case BL_PROGRAM_FIRMWARE:
			strtemp.Format("Programming new firmware...");
			break;
		case BL_DATA_BLOCK_PROGRAMMED:
			strtemp.Format("Programming new firmware...");
			break;
		case BL_UPDATE_DONE:
			strtemp.Format("Update was successfully finished");
			break;
		case BL_UPDATE_ERROR:
		case BL_WAIT_FOR_TIMEOUT:
			strtemp.Format("An error occured during firmware update");
			break;
		case BL_ERASE_INT_VECTORS:
			strtemp.Format("Erasing mapped interrupt vectors");
			break;
		case BL_ERASE_FIRMWARE:
			strtemp.Format("Erasing firmware memory section");
			break;
	}

	mEditStatus.SetWindowTextA(strtemp);

	return 0;
}
