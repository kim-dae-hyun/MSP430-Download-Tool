#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CFetFirmWareUpdateProgress 대화 상자입니다.

class CFetFirmWareUpdateProgress : public CDialogEx
{
	DECLARE_DYNAMIC(CFetFirmWareUpdateProgress)

public:
	CFetFirmWareUpdateProgress(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFetFirmWareUpdateProgress();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_FET_UPGRADE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
protected:
	afx_msg LRESULT OnProgressUpdate(WPARAM wParam, LPARAM lParam);
public:
	CProgressCtrl mProgressBar;
protected:
	afx_msg LRESULT OnPrograssbarExit(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPrograssTextUpdate(WPARAM wParam, LPARAM lParam);
public:
	CStatic mEditStatus;
};
