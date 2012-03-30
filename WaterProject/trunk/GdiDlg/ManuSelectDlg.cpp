//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ManuSelectDlg.h"

//#define THREAD_LOOPTIME 1000

CManuSelectDlg::CManuSelectDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
StaticImageNum(0),
dwDlgActiveTime(0),
b1btn(TRUE),
b2btn(TRUE)
{

}
void CManuSelectDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}
void CManuSelectDlg::StaticImageChange(int _mgnum, BOOL _b1btn, BOOL _b2btn)
{
	if(StaticImageNum!=_mgnum)
	{
		StaticImageNum=_mgnum;
		waterstate.DrawImageChange(_mgnum);
	}
	if(b1btn!=_b1btn)
	{
		b1btn=_b1btn;
		purchase.EnableWindow(b1btn);
	}
	if(b2btn!=_b2btn)
	{
		b2btn=_b2btn;
		pointcheck.EnableWindow(b2btn);
	}
}
LRESULT CManuSelectDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_DLGBACK_BUTTONTOUCH_01);
	backimage.push_back(IDB_DLGBACK_BUTTONTOUCH_02);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//charge
	charge.Create(m_hWnd, CRect(39, 135, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MANUSELECTDLGBTN_POINTCHARGE);
	charge.initRgnSuperButton(IDB_BTN_POINTCHARGE, IDB_BTNMASK_02);

	//포인트 체크
	pointcheck.Create(m_hWnd, CRect(40, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MANUSELECTDLGBTN_POINTFINDTHIS);
	pointcheck.initRgnSuperButton(IDB_BTN_POINTFINDTHIS,IDB_BTNMASK_03);
	//구입
	purchase.Create(m_hWnd, CRect(419, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MANUSELECTDLGBTN_BUYTHIS);
	purchase.initRgnSuperButton(IDB_BTN_BUYTHIS,IDB_BTNMASK_03);

	waterstate.Create(m_hWnd, CRect(453, 135, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDS_STATIC);
	waterstate.initSuperStatic(IDB_STA_WATERSUPPLYMAKING, _T("PNG"), 2, FALSE);

	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CManuSelectDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	if(pointcheck.IsWindow())
		pointcheck.DestroyWindow();
	if(purchase.IsWindow())
		purchase.DestroyWindow();

	if(charge.IsWindow())
		charge.DestroyWindow();
	if(waterstate.IsWindow())
		waterstate.DestroyWindow();


	//이미지 ID 제거
	backimage.clear();
	return 0;
}
LRESULT CManuSelectDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManuSelectDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManuSelectDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManuSelectDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_BUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManuSelectDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if((point.x>0 && point.x < 50) && point.y < 50)
		GetParent().PostMessage(WM_BUTTONLICKMSG, IDC_CLOSE);
	if((point.x>100 && point.x < 150) && point.y < 50)
		GetParent().PostMessage(WM_BUTTONLICKMSG, IDC_TESTID_REGULARFLUSHING);
	if((point.x>750 && point.x < 800)  && point.y < 50)
		DebugDlg->ShowWindow(SW_SHOW);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CManuSelectDlg::AnimationFunc()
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
// DWORD WINAPI CManuSelectDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CManuSelectDlg *Dlg = (CManuSelectDlg *)lpArg;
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
BOOL CManuSelectDlg::OnEraseBkgnd(CDCHandle dc)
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
//|
//|
//---------------------------------------------------------------
void CManuSelectDlg::OnActivate(UINT nState, BOOL bMinimized, CWindow wndOther)
{

}
//--------------------------------------------------------------
//|
//|//Dlg Show
//|
//---------------------------------------------------------------
void CManuSelectDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
		//카드 detect 시 flow가 충전이나 판매나 아니면 아무것도 아니냐 판단
		CardShare.flowflage = CWaterCmdFormat::flowflage_water;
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
void CManuSelectDlg::ImageChange(int _ImageNum)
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
void CManuSelectDlg::DrawAnimation()
{
	if(backimage.size()>0)
	{
		++AniSelectNum%=backimage.size();
		InvalidateRect(NULL);
		//InvalidateRect를 강제로 바로 실행 하기 위해존제..
		UpdateWindow();
	}
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CManuSelectDlg::GetCreateTime()
{
	return 0;
}