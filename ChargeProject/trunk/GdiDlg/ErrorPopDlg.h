// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once
class CErrorPopDlg : public CDialogImpl<CErrorPopDlg>, public CMessageFilter
{
	struct ErrorImageList 
	{
		UINT imgid;
		UINT rgnimgid;
		ErrorImageList(UINT _imgid, UINT _rgnimgid)
		{imgid=_imgid; rgnimgid=_rgnimgid;}
	};
	//배경 이미지
	vector<ErrorImageList> backimage;
	//ani image num
	int AniSelectNum;
	//Rgn
	CRgnHandle m_hRgn;

	//
	//CThread AniThread;
	//
	HWND hWnd;
	//창 죽는 타임밍 설정
	BOOL bTimeCheck;
	DWORD dwDestoryTime;

public:
	//
	BOOL bDestoryFlag;
	static enum ErrorImageListSet{
		agianandinquiry=0x00,
		cardnotusing=0x01,
		cardpointshortage=0x02,
		expirationcard=0x03,
		maintenancing=0x04,
		notusing=0x05,
		nousing=0x06,
		watercolding=0x07
	};
	//팝업 이미지 list id
	ErrorImageListSet listsetvalue;

	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CErrorPopDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	//======================================================//
	//			
	//======================================================//
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)
	//생성자
	CErrorPopDlg();
	//--------------------------------------------------------------
	//| 초기값 설정함수
	//---------------------------------------------------------------
	void init(ErrorImageListSet _listset, HWND hWnd);
	//--------------------------------------------------------------
	//|
	//---------------------------------------------------------------
	void destory();
	//
	BOOL isdestory();
	//--------------------------------------------------------------
	//| 시간에 자동 장 사라짐
	//---------------------------------------------------------------
	void destorytime();
	//--------------------------------------------------------------
	//| Dlg 종료 함수
	//---------------------------------------------------------------
	void DlgClose();
	//Dlg 초기화 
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
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnMouseMove(UINT nFlags, CPoint point);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	//void AnimationFunc();
	//--------------------------------------------------------------
	//|
	//|//thread 함수
	//|
	//---------------------------------------------------------------
	//static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	BOOL OnEraseBkgnd(CDCHandle dc);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
};
