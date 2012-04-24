//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ChargeidentityCardDetectDlg.h"

//#define THREAD_LOOPTIME 1000

CChargeidentityCardDetectDlg::CChargeidentityCardDetectDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CChargeidentityCardDetectDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CChargeidentityCardDetectDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_ZDLGBACK_CHARGEIDENTITYCARDDETECT_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//돌아가기
	prereturn.Create(m_hWnd, CRect(39, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_CHARGEIDENTITYCARDDETECT_BACKGO_02);
	prereturn.initRgnSuperButton(IDB_ZBTN_BACKGO_02, IDB_ZBTNMASK_03);

	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);
	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CChargeidentityCardDetectDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	if(prereturn.IsWindow())
		prereturn.DestroyWindow();

	//이미지 ID 제거
	backimage.clear();

	return 0;
}
LRESULT CChargeidentityCardDetectDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CChargeidentityCardDetectDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CChargeidentityCardDetectDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CChargeidentityCardDetectDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CChargeidentityCardDetectDlg::AnimationFunc()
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
// DWORD WINAPI CChargeidentityCardDetectDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CChargeidentityCardDetectDlg *Dlg = (CChargeidentityCardDetectDlg *)lpArg;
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
BOOL CChargeidentityCardDetectDlg::OnEraseBkgnd(CDCHandle dc)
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
//|//Dlg Show
//|
//---------------------------------------------------------------
void CChargeidentityCardDetectDlg::Show(int nCmdShow, int _startImage)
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
		//카드 접속 창이 사라질 때 flage 삭제하고 물 재 판매를 위한 백업
		CardShare.detectflagebackup=CardShare.detectflage;
		CardShare.detectflage=CWaterCmdFormat::carddetectflage_none;
	}
}

//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CChargeidentityCardDetectDlg::ImageChange(int _ImageNum)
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
void CChargeidentityCardDetectDlg::DrawAnimation()
{

}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CChargeidentityCardDetectDlg::GetCreateTime()
{
	return 0;
}