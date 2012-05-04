// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once


class CManuSelectDlg : public CDialogImpl<CManuSelectDlg>,public IMainGdiDlg, public CMessageFilter
{
	int ShowWin;
	//배경 이미지
	vector<CBitmapHandle> backbit;
	//ani image num
	int AniSelectNum;
	//static image num
	int StaticImageNum;
	//Rgn
	CRgnHandle m_hRgn;

	//charge button
	CSuperButton charge;
	//
	CSuperButton pointcheck;
	CSuperButton purchase;

	CSuperStatic waterstate;
	//
	//CThread AniThread;
	//
	BOOL bDestoryFlag;
	//
	HWND hWnd;
	//창이 활성화 타임
	DWORD dwDlgActiveTime;
	//버튼표시 상태
	BOOL b1btn;
	BOOL b2btn;
public:
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CManuSelectDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_ACTIVATE(OnActivate)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()

	static enum WaterListSet{
		wateruse=0x00,
		watermaking=0x01,
	};
	//======================================================//
	//			
	//======================================================//
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)
	//생성자
	CManuSelectDlg();
	//초기값 설정함수
	void init(HWND _hWnd);
	//Dlg 종료 함수
	void DlgClose();
	//제조중 표시 static image
	void StaticImageChange(int _mgnum, BOOL _b1btn=TRUE, BOOL _b2btn=TRUE);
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
	//
	//thread 함수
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
	void OnActivate(UINT nState, BOOL bMinimized, CWindow wndOther);
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	void OnLButtonDown(UINT nFlags, CPoint point);
	//--------------------------------------------------------------
	//|
	//|//Dlg Show
	//|
	//---------------------------------------------------------------
	virtual void Show(int nCmdShow, int _startImage=0);

	//--------------------------------------------------------------
	//|
	//|//이미지 선택
	//|
	//---------------------------------------------------------------
	virtual void ImageChange(int _ImageNum);
	//--------------------------------------------------------------
	//|
	//|생성 타임 가져오기
	//|
	//---------------------------------------------------------------
	virtual DWORD GetCreateTime();
	//--------------------------------------------------------------
	//|
	//|//배경 애니메이션
	//|
	//---------------------------------------------------------------
	virtual void DrawAnimation();
};
