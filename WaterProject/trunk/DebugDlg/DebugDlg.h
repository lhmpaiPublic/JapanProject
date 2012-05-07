// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CDebugDlg : public CDialogImpl<CDebugDlg>, public CMessageFilter
{
	typedef deque<CString, allocator<CString> > CHARDEQUE;
	typedef queue<CString,CHARDEQUE> CHARQUEUE;
	CHARQUEUE qData;
	//
	CEvent OutputEvent;
	//
	CThread Outputthread;
	HWND hWnd;
	//리스트에 출력
	CListBox DebugMessage;
	//파일 출력
	HANDLE hFile;
	//파일이름
	TCHAR filename[MAX_PATH];
	//
	COleDateTime dateTime;
	//
	static CDebugDlg* debug;
	//
	static CString crlf;
public:
	//디버기 창 보이기, 숨기기 상태
	int nCmdShow;
	enum { IDD = IDD_DEBUGDLG};

	BEGIN_MSG_MAP(CDebugDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	//======================================================//
	//			
	//======================================================//
	//생성자
	CDebugDlg();
	//======================================================//
	//			초기화
	//======================================================//
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	LRESULT OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL PreTranslateMessage(MSG* pMsg);
	//
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void Write(const TCHAR* format,...);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OutputString();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	static CDebugDlg* GetDebug();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	static void ReleaseDebug();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	static void __cdecl WriteDebug(__in_z __format_string const TCHAR * _Format, ...);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	static void ShowDebug();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void DebugFileName();
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);
};
