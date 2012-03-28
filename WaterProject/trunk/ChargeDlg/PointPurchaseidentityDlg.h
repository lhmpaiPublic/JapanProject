// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CPointPurchaseidentityDlg : public CDialogImpl<CPointPurchaseidentityDlg>,public IMainGdiDlg, public CMessageFilter
{
	int ShowWin;
	
	//배경 이미지
	vector<UINT> backimage;
	//ani image num
	int AniSelectNum;
	//Rgn
	CRgnHandle m_hRgn;

	//뒤로
	CSuperButton prereturn;
	//카드 충전
	CSuperButton cardcharge;

	//clear
	CSuperButton number_clear;
	//decide
	CSuperButton number_decide;
	//0
	CSuperButton number_0;
	//1
	CSuperButton number_1;
	//2
	CSuperButton number_2;
	//3
	CSuperButton number_3;
	//4
	CSuperButton number_4;
	//5
	CSuperButton number_5;
	//6
	CSuperButton number_6;
	//7
	CSuperButton number_7;
	//8
	CSuperButton number_8;
	//9
	CSuperButton number_9;
	//
	//CThread AniThread;
	//
	BOOL bDestoryFlag;
	//
	HWND hWnd;
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;
	//money
	byte chargemoney[MAXLEN_MAXMONEY];
	int chargelen;
	//창이 활성화 타임
	DWORD dwDlgActiveTime;
public:
	//이미지
	static enum BackgrandSelect{
		screenrightcardreader=0x00,
		containerprepare=0x01
	};
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CPointPurchaseidentityDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER(IDOK, OnCloseCmd)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnButtonClickedEvent)
		MSG_WM_MOUSEMOVE(OnMouseMove)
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
	CPointPurchaseidentityDlg();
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
	//
	void DrawWhiteText(CDC* pDC);
};
