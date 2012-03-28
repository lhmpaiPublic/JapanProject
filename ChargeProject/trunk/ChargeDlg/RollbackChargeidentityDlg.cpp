//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "RollbackChargeidentityDlg.h"

//#define THREAD_LOOPTIME 1000

CRollbackChargeidentityDlg::CRollbackChargeidentityDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CRollbackChargeidentityDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CRollbackChargeidentityDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_ZDLGBACK_TOTALPOINT_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//지급완료
	paymount.Create(m_hWnd, CRect(39, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_ROLLBACKCHARGEIDENTITY_PAYMENTCOMPLETE);
	paymount.initRgnSuperButton(IDB_ZBTN_PAYMENTCOMPLETE, IDB_ZBTNMASK_02);

	//취소
	cancellation.Create(m_hWnd, CRect(421, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_ROLLBACKCHARGEIDENTITY_CANCELLATION);
	cancellation.initRgnSuperButton(IDB_ZBTN_CANCELLATION, IDB_ZBTNMASK_02);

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
LRESULT CRollbackChargeidentityDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	if(paymount.IsWindow())
		paymount.DestroyWindow();
	if(cancellation.IsWindow())
		cancellation.DestroyWindow();

	//이미지 ID 제거
	backimage.clear();

	return 0;
}
LRESULT CRollbackChargeidentityDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CRollbackChargeidentityDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CRollbackChargeidentityDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CRollbackChargeidentityDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CRollbackChargeidentityDlg::AnimationFunc()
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
// DWORD WINAPI CRollbackChargeidentityDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CRollbackChargeidentityDlg *Dlg = (CRollbackChargeidentityDlg *)lpArg;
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
BOOL CRollbackChargeidentityDlg::OnEraseBkgnd(CDCHandle dc)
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
void CRollbackChargeidentityDlg::Show(int nCmdShow, int _startImage)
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
void CRollbackChargeidentityDlg::ImageChange(int _ImageNum)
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
void CRollbackChargeidentityDlg::DrawAnimation()
{

}
//--------------------------------------------------------------
//|
//|텍스트 쓴다
//|
//---------------------------------------------------------------
void CRollbackChargeidentityDlg::DrawWhiteText(CDC* pDC)
{
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//충전 금액
	pDC->DrawText (CardShare.cardpoint, -1, CRect(491,116,683,161), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	//금회 추가 포인트
	pDC->DrawText (CardShare.cardpoint, -1, CRect(491,199,683,240), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	//함계 포인트
	pDC->DrawText (CardShare.cardpoint, -1, CRect(491,284,683,323), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CRollbackChargeidentityDlg::GetCreateTime()
{
	return 0;
}