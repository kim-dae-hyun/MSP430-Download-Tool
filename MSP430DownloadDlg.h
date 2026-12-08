
// MSP430DownloadDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"
#include "afxcmn.h"

typedef enum
{
	DN_RESULT_INIT=0,
	DN_RESULT_PASS,
	DN_RESULT_FAIL
}DownloadResultStatusType;


// CMSP430DownloadDlg 대화 상자
class CMSP430DownloadDlg : public CDialogEx
{
// 생성입니다.
public:
	CMSP430DownloadDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MSP430Download_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonPath();
	CEdit mEditPath;
	CString mBinPath;
	CComboBox mComboPort;
	CButton mCheckManualPort;
//	CButton mRadioEraseAll;
	afx_msg void OnBnClickedCheckManualPort();
	void getSerialPort();
	CString mComPortStr;
	afx_msg void OnCbnSelchangeComboComport();
	afx_msg void OnBnClickedRadioEraseAll();
	BOOL mFetFwCheck;
	BOOL mManualPort;
	BOOL mVerifyCheck;
	afx_msg void OnBnClickedRadioEraseMain();
	afx_msg void OnBnClickedCheckFetFwCheck();
	CButton mCheckFetFwCheck;
	CProgressCtrl mProgressDownload;
	CEdit mEditStatus;
	afx_msg void OnBnClickedButtonDownload();
	CButton mCheckVerify;
	afx_msg void OnBnClickedCheckVerify();
	CButton mCheckReboot;
	CButton mCheckBeep;
	CBrush m_redbrush, m_greenbrush, m_whitebrush;
	COLORREF m_redcolor, m_greencolor, m_textcolor;
protected:
	afx_msg LRESULT OnDownloadFailed(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnDownloadSuccess(WPARAM wParam, LPARAM lParam);
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	DownloadResultStatusType mDownloadPass;
	afx_msg void OnDestroy();
	CFont m_font;
	CFont m_bakfont;
	CFont *pfont;
	void ControlReEnalbe();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	afx_msg LRESULT OnDownloadProgress(WPARAM wParam, LPARAM lParam);
public:
	CButton mButtonDownload;
	CFont mbFont;
	CButton mCheckLogSave;
	CButton mRadioNoErase;
//	CButton mRadioEraseMain;
//	BOOL mRadioErase;
	CButton mRadioEraseAll;
	CButton mRadioEraseMain;
	afx_msg void OnBnClickedRadioNoErase();
};
