//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "AllCancelInquireDlg.h"

//#define THREAD_LOOPTIME 1000

CAllCancelInquireDlg::CAllCancelInquireDlg():
bDestoryFlag(TRUE),
AniSelectNum(0),
hWnd(NULL)
{

}
void CAllCancelInquireDlg::init()
{
}
//
BOOL CAllCancelInquireDlg::isdestory()
{
	return bDestoryFlag;
}
LRESULT CAllCancelInquireDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(ErrorImageList(IDB_ZPOP_CHARGECANCELIDENTITY, IDB_ZDLGMASK_01));

	//윈도우 RGN
	_GARgn::ImageLoadRgn(GetModuleHandle(NULL),backimage[AniSelectNum].rgnimgid ,_T("PNG"),m_hRgn);
	SetWindowRgn(m_hRgn, false);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum].imgid,_T("PNG"), bit);

	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//예
	yesbut.Create(m_hWnd, CRect(146, 248, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_ALLCANCELINQUIRE_YES);
	yesbut.initRgnSuperButton(IDB_ZBTN_YES, IDB_ZBTNMASK_04);

	//아니오
	nobut.Create(m_hWnd, CRect(486, 248, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_ALLCANCELINQUIRE_NO);
	nobut.initRgnSuperButton(IDB_ZBTN_NO, IDB_ZBTNMASK_04);

	bDestoryFlag=FALSE;
	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);

	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CAllCancelInquireDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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

	if(yesbut.IsWindow())
		yesbut.DestroyWindow();
	if(nobut.IsWindow())
		nobut.DestroyWindow();

	backimage.clear();
	if(m_hRgn)
		m_hRgn.DeleteObject();

	return 0;
}
LRESULT CAllCancelInquireDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CAllCancelInquireDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAllCancelInquireDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CAllCancelInquireDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	EndDialog(0);
	GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CAllCancelInquireDlg::AnimationFunc()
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
// DWORD WINAPI CAllCancelInquireDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CAllCancelInquireDlg *Dlg = (CAllCancelInquireDlg *)lpArg;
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
BOOL CAllCancelInquireDlg::OnEraseBkgnd(CDCHandle dc)
{
	// create memory DC
	if( backimage.size())
	{
		CBitmapHandle bit;
		_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum].imgid,_T("PNG"), bit);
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
void CAllCancelInquireDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	//EndDialog(0);
	//GetParent().PostMessage(WM_BUTTONLICKMSG, IDC_MANUSELECTDLGBTN_POINTCHARGE);
}