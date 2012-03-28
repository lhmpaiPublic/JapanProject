//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CancelPointidentityDlg.h"

//#define THREAD_LOOPTIME 1000

CCancelPointidentityDlg::CCancelPointidentityDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CCancelPointidentityDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CCancelPointidentityDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_ZDLGBACK_CANCELPOINT_01);
	
	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//top
	topbtn.Create(m_hWnd, CRect(590, 25, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CANCELPOINTIDENTITY_TOP);
	topbtn.initRgnSuperButton(IDB_ZBTN_TOP, IDB_ZBTNMASK_04);

	//돌아가기
	prereturn.Create(m_hWnd, CRect(39, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CANCELPOINTIDENTITY_BACKGO_01);
	prereturn.initRgnSuperButton(IDB_ZBTN_BACKGO_01, IDB_ZBTNMASK_02);

	//충전취소
	chargecalcel.Create(m_hWnd, CRect(421, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CANCELPOINTIDENTITY_CHARGECANCEL);
	chargecalcel.initRgnSuperButton(IDB_ZBTN_CHARGECANCEL, IDB_ZBTNMASK_02);

	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);
	
	memset(&fontinfo, 0, sizeof(LOGFONT));
	fontinfo.lfHeight   = 60;
	fontinfo.lfWeight   = 30;
	fontinfo.lfWeight   = FW_BOLD;
	_tcscpy_s(fontinfo.lfFaceName, sizeof(fontinfo.lfFaceName)/sizeof(fontinfo.lfFaceName[0]), _T("MS UI Gothic"));
	fontcolor=0;

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CCancelPointidentityDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
// 	if(AniThread.IsRunning())
// 	{
// 		AniThread.Release();
// 	}
	bDestoryFlag=TRUE;
	if(topbtn.IsWindow())
		topbtn.DestroyWindow();
	if(prereturn.IsWindow())
		prereturn.DestroyWindow();
	if(chargecalcel.IsWindow())
		chargecalcel.DestroyWindow();
	//이미지 ID 제거
    backimage.clear();

	return 0;
}
LRESULT CCancelPointidentityDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CCancelPointidentityDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CCancelPointidentityDlg::AnimationFunc()
// {
// 	if(backimage.size()>0)
// 	{
// 		++AniSelectNum%=backimage.size();
// 		InvalidateRect(NULL);
// 		//InvalidateRect를 강제로 바로 실행 하기 위해존제..
// 		UpdateWindow();
// 	}
// }

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
// DWORD WINAPI CCancelPointidentityDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CCancelPointidentityDlg *Dlg = (CCancelPointidentityDlg *)lpArg;
// 	while (Dlg->AniThread.IsRunning()  && Dlg->AniThread.WaitForThread(THREAD_LOOPTIME)==FALSE)
// 	{
// 		Dlg->AnimationFunc();
// 	}
// 	Dlg->AniThread.SetCloseEvent();
// 	return 0;
// }
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CCancelPointidentityDlg::OnEraseBkgnd(CDCHandle dc)
{
	// create memory DC
	if( backimage.size())
	{
		CBitmapHandle bit;
		_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
		if(bit)
		{
			CDC * pMemDC = new CDC;
			pMemDC -> CreateCompatibleDC(dc.m_hDC);
			CBitmapHandle pOldBitmap;
			pMemDC -> SetBkColor(RGB(255,0,0));
			SIZE bmSize;
			bit.GetSize(bmSize);
			pOldBitmap = pMemDC -> SelectBitmap(bit);
			DrawWhiteText(pMemDC);
			dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
			pMemDC -> SelectBitmap(pOldBitmap);
			delete pMemDC;
			bit.DeleteObject();
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|//Dlg Show
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
		//창 생성 타임
		dwDlgActiveTime=GetTickCount();
	}
	else if(nCmdShow==SW_HIDE && ShowWin != SW_HIDE)
	{
		ShowWin = SW_HIDE;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
	}
}

//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::ImageChange(int _ImageNum)
{
	if(_ImageNum>=0 && _ImageNum < (int)backimage.size())
	{
		AniSelectNum=_ImageNum;
	}
}
//--------------------------------------------------------------
//|
//|//배경 애니메이션
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::DrawAnimation()
{

}
//--------------------------------------------------------------
//|
//|텍스트 쓴다
//|
//---------------------------------------------------------------
void CCancelPointidentityDlg::DrawWhiteText(CDC* pDC)
{
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//취소 포인트
	pDC->DrawText (ChargeShare.PurchaseMoney, -1, CRect(399,140,686,185), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	//취소금액
	pDC->DrawText (ChargeShare.PurchasePoint, -1, CRect(399,257,686,305), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CCancelPointidentityDlg::GetCreateTime()
{
	return 0;
}