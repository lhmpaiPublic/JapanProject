// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMainDlg : public CDialogImpl<CMainDlg>, public CUpdateUI<CMainDlg>,
		public CMessageFilter, public CIdleHandler
{
	CMainGdiDlg maingdi;
	int TaskbarShow;
public:
	enum { IDD = IDD_MAINDLG };

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnIdle();

	BEGIN_UPDATE_UI_MAP(CMainDlg)
	END_UPDATE_UI_MAP()

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		MESSAGE_HANDLER(WM_BUTTONLICKMSG, OnButtonClickedEvent)
		MESSAGE_HANDLER(WM_CHARGEBUTTONLICKMSG, OnChargeButtonClickedEvent)
		MESSAGE_HANDLER(WM_MANAGERMODEBUTTONLICKMSG, OnManagerModeButtonClickedEvent)
		MESSAGE_HANDLER(WM_WATERERRORPOP, OnWaterErrorPopEvent)
		MESSAGE_HANDLER(WM_DLGACTIVEMSG, OnDlgActiveMsgEvent)
		MESSAGE_HANDLER(WM_CHARGEERRORPOP, OnChargeErrorPopEvent)
		MESSAGE_HANDLER(WM_TASKBARSETEVENT, OnTaskbarSetEvent)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_PAINT(OnPaint)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	//======================================================//
	//			초기화
	//======================================================//
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			윈도우 파괴함수
	//======================================================//
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료버튼
	//======================================================//
	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//======================================================//
	//			그리기 함수
	//======================================================//
	void OnPaint(CDCHandle dc);
	//======================================================//
	//			버튼의 클릭 메시지 받는다
	//======================================================//
	LRESULT OnButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//charge button event
	LRESULT OnChargeButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);

	//manager mode button event
	LRESULT OnManagerModeButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//======================================================//
	//			종료 함수
	//======================================================//
	void CloseDialog(int nVal);
	//======================================================//
	//			
	//======================================================//
	BOOL OnEraseBkgnd(CDCHandle dc);
	//
	LRESULT OnWaterErrorPopEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//charge button event
	LRESULT OnChargeErrorPopEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//
	LRESULT OnDlgActiveMsgEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//Task bar Set Event
	LRESULT OnTaskbarSetEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/);
};
