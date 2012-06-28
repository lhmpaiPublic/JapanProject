
// AQDeviceDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"


// CAQDeviceDlg 대화 상자
class CAQDeviceDlg : public CDialog
{
// 생성입니다.
public:
	CAQDeviceDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AQDEVICE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

//AQ Device 객체
	CDeviceCmd AQDevice;
	//
	CAQCmdFormat::AQErrorCode bAQStart;
	//Polling start type


	//=======================================================//
	//			콜백 함수 정의
	//======================================================//
	//리더모드 콜백
	static DWORD WINAPI ReaderEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	//P2P 모드 콜백
	static DWORD WINAPI P2pEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	//Card 모드 콜백
	static DWORD WINAPI CardEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventCardKind cardkind, byte* eventdata, int eventdatalen);

	//클래스 함수 호출
	DWORD  ReaderEventMessage(CAQCmdFormat::AQEventReaderKind readkind, byte* eventdata, int eventdatalen);
	DWORD  P2pEventMessage(CAQCmdFormat::AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen);
	DWORD  CardEventMessage(CAQCmdFormat::AQEventCardKind cardkind, byte* eventdata, int eventdatalen);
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
	static CString byteToHexbyteValue(byte* data, int len) ;
	static int  ChangeHexCord(CString data, BYTE* hex, int maxlen);
	afx_msg void OnDestroy();
	CComboBox m_PollingType;
	CComboBox m_PollingReaderKind;
	CListBox m_DataPrint;
	//디버그 출력
	void  DebugWrite(CString data);
	afx_msg void OnBnClickedButPollingstart();
	afx_msg void OnBnClickedButPollingstop();
	afx_msg void OnBnClickedButNdefdatawrite();
	afx_msg void OnBnClickedButSamcount();
	afx_msg void OnBnClickedButAqsamauth();
	CComboBox m_getParametervalue;
	afx_msg void OnBnClickedButGetparameter();
};
