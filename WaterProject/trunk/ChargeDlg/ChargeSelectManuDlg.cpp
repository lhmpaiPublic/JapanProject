//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ChargeSelectManuDlg.h"

CChargeSelectManuDlg::CChargeSelectManuDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CChargeSelectManuDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CChargeSelectManuDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_ZDLGBACK_CHARGESELECTMENU_01);
	backimage.push_back(IDB_ZDLGBACK_CHARGESELECTMENU_02);
	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),IDB_ZDLGBACK_CHARGESELECTMENU_01,_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//Top 판매화면으로 복귀
	top.Create(m_hWnd, CRect(40, 80, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CHARGESELECTMANU_TOP);
	top.initRgnSuperButton(IDB_ZBTN_TOP, IDB_ZBTNMASK_04);
	//포인트 체크
	pointcheck.Create(m_hWnd, CRect(40, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CHARGESELECTMANU_POINTIDENTITY);
	pointcheck.initRgnSuperButton(IDB_ZBTN_POINTIDENTITY,IDB_ZBTNMASK_02);
	//구입
	charge.Create(m_hWnd, CRect(419, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CHARGESELECTMANU_CARDCHARGE);
	charge.initRgnSuperButton(IDB_ZBTN_CARDCHARGE,IDB_ZBTNMASK_02);

	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CChargeSelectManuDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	if(charge.IsWindow())
		charge.DestroyWindow();
	if(top.IsWindow())
		top.DestroyWindow();

	//이미지 ID 제거
	backimage.clear();

	return 0;
}
LRESULT CChargeSelectManuDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CChargeSelectManuDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CChargeSelectManuDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CChargeSelectManuDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CChargeSelectManuDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CChargeSelectManuDlg::AnimationFunc()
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
// DWORD WINAPI CChargeSelectManuDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CChargeSelectManuDlg *Dlg = (CChargeSelectManuDlg *)lpArg;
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
BOOL CChargeSelectManuDlg::OnEraseBkgnd(CDCHandle dc)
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
			CBitmap pOldBitmap;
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
void CChargeSelectManuDlg::OnActivate(UINT nState, BOOL bMinimized, CWindow wndOther)
{

}
//--------------------------------------------------------------
//|
//|//Dlg Show
//|
//---------------------------------------------------------------
void CChargeSelectManuDlg::Show(int nCmdShow, int _startImage)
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
		CardShare.flowflage = CWaterCmdFormat::flowflage_charge;
		//충전 저장 객체 초기화
		ChargeShare.CardSerialNum=_T("0");
		ChargeShare.ChargeId=_T("0");
		ChargeShare.PurchaseMoney=_T("0");
		ChargeShare.BeforePoint=_T("0");
		ChargeShare.PurchasePoint=_T("0");
		ChargeShare.TotalPoint=_T("0");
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
void CChargeSelectManuDlg::ImageChange(int _ImageNum)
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
void CChargeSelectManuDlg::DrawAnimation()
{
	if(backimage.size()>0)
	{
		++AniSelectNum%=backimage.size();
		InvalidateRect(NULL);
		//InvalidateRect를 강제로 바로 실행 하기 위해존제..
		//UpdateWindow();
	}
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CChargeSelectManuDlg::GetCreateTime()
{
	//창 생성 타임
	return	dwDlgActiveTime;
}