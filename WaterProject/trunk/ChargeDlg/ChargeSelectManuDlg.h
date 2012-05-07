// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once


class CChargeSelectManuDlg : public CDialogImpl<CChargeSelectManuDlg>,public IMainGdiDlg, public CMessageFilter
{
	int ShowWin;
	//배경 이미지
	vector<UINT> backimage;
	//ani image num
	int AniSelectNum;
	//Rgn
	//CRgnHandle m_hRgn;

	//
	CSuperButton top;
	CSuperButton pointcheck;
	CSuperButton charge;
	//
	BOOL bDestoryFlag;
	//
	HWND hWnd;
	//창이 활성화 타임
	DWORD dwDlgActiveTime;
public:
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CChargeSelectManuDlg)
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

	//======================================================//
	//			
	//======================================================//
	//생성자
	CChargeSelectManuDlg();
	//초기값 설정함수
	void init(HWND _hWnd);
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
	//|//Dlg destory
	//|
	//---------------------------------------------------------------
	virtual void DlgDestory();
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
