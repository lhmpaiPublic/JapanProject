// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once
class CChargeErrorPopDlg : public CDialogImpl<CChargeErrorPopDlg>, public CMessageFilter
{
	struct ChargeErrorImageList 
	{
		UINT imgid;
		UINT rgnimgid;
		ChargeErrorImageList(UINT _imgid, UINT _rgnimgid)
		{imgid=_imgid; rgnimgid=_rgnimgid;}
	};
	//배경 이미지
	vector<ChargeErrorImageList> backimage;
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
	static enum ChargeErrorImageListSet{
		blackcard=0x00,
		expirationcard=0x01,
		callcenter=0x02,
		overflowpoint=0x03
	};
	//팝업 이미지 list id
	ChargeErrorImageListSet listsetvalue;

	enum { IDD = IDD_MODALDLG };

	BEGIN_MSG_MAP(CChargeErrorPopDlg)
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
	CChargeErrorPopDlg();
	//초기값 설정함수
	void init(ChargeErrorImageListSet _listset, HWND hWnd);
	//
	void destory();
	//
	BOOL isdestory();
	//창 자동 죽음
	void destorytime();
	//Dlg 종료 함수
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
