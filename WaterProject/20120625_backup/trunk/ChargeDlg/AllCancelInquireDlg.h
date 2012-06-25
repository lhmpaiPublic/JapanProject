// aboutdlg.h : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once
class CAllCancelInquireDlg : public CDialogImpl<CAllCancelInquireDlg>, public CMessageFilter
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
	//예
	CSuperButton yesbut;
	//아니오
	CSuperButton nobut;

	//
	HWND hWnd;
public:
	//
	BOOL bDestoryFlag;

	enum { IDD = IDD_MODALDLG };

	BEGIN_MSG_MAP(CAllCancelInquireDlg)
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
	//생성자
	CAllCancelInquireDlg();
	//초기값 설정함수
	void init();
	//
	BOOL isdestory();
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
	void OnLButtonDown(UINT nFlags, CPoint point);

};
