//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ErrorPopDlg.h"

//#define THREAD_LOOPTIME 1000

CErrorPopDlg::CErrorPopDlg():
bDestoryFlag(TRUE),
AniSelectNum(0),
listsetvalue(agianandinquiry),
hWnd(NULL),
bTimeCheck(FALSE)
{

}
void CErrorPopDlg::init(ErrorImageListSet _listset, HWND hWnd)
{
	//창이 생성되어 있는가 확인
	if(bDestoryFlag==FALSE)
	{
		if(listsetvalue == _listset)
			dwDestoryTime=GetTickCount()+5000;
		return;
	}
	if(_listset > watercolding ||_listset < agianandinquiry)
	{
		_listset=agianandinquiry;
	}
	listsetvalue = _listset;
	Create(hWnd);
	ShowWindow(SW_SHOW);
	bTimeCheck=TRUE;
	dwDestoryTime=GetTickCount()+5000;
}
//
//
void CErrorPopDlg::destory()
{
	if(bDestoryFlag!=TRUE)
		DestroyWindow();
}
//
BOOL CErrorPopDlg::isdestory()
{
	return bDestoryFlag;
}
void CErrorPopDlg::destorytime()
{
	if(bTimeCheck)
	{
		DWORD dwTime = GetTickCount();
		if(dwTime < 5000 || dwDestoryTime<dwTime)
		{
			DestroyWindow(); bTimeCheck=FALSE;
		}
	}
}
LRESULT CErrorPopDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(ErrorImageList(IDB_DLGPOP_AGAINANDINQUIRY, IDB_DLGMASK_02));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_CARDNOTUSING, IDB_DLGMASK_02));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_CARDPOINTSHORTAGE, IDB_DLGMASK_02));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_EXPIRATIONCARD, IDB_DLGMASK_02));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_MAINTENANCING, IDB_DLGMASK_03));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_NOTUSING, IDB_DLGMASK_03));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_NOUSING, IDB_DLGMASK_03));
	backimage.push_back(ErrorImageList(IDB_DLGPOP_WATERCOLDING, IDB_DLGMASK_03));

	//윈도우 RGN
	_GARgn::ImageLoadRgn(GetModuleHandle(NULL),backimage[listsetvalue].rgnimgid ,_T("PNG"),m_hRgn);
	SetWindowRgn(m_hRgn, false);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[listsetvalue].imgid,_T("PNG"), bit);

	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	bDestoryFlag=FALSE;
	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);
	//
	SetWindowPos(HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE);	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CErrorPopDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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

	backimage.clear();
	if(m_hRgn)
		m_hRgn.DeleteObject();

	return 0;
}
LRESULT CErrorPopDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CErrorPopDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CErrorPopDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CErrorPopDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_BUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CErrorPopDlg::AnimationFunc()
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
// DWORD WINAPI CErrorPopDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CErrorPopDlg *Dlg = (CErrorPopDlg *)lpArg;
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
BOOL CErrorPopDlg::OnEraseBkgnd(CDCHandle dc)
{
	// create memory DC
	if( backimage.size())
	{
		CBitmapHandle bit;
		_GARes::ImageLoad(GetModuleHandle(NULL),backimage[listsetvalue].imgid,_T("PNG"), bit);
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
void CErrorPopDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	//EndDialog(0);
	//GetParent().PostMessage(WM_BUTTONLICKMSG, IDC_MANUSELECTDLGBTN_POINTCHARGE);
}