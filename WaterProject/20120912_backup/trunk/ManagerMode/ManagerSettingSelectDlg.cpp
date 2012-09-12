//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ManagerSettingSelectDlg.h"

CManagerSettingSelectDlg::CManagerSettingSelectDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CManagerSettingSelectDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CManagerSettingSelectDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_MDLGBACK_MANAGERSETTINGSELECT_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//돌아가기
	prereturn.Create(m_hWnd, CRect(41, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERSETTINGSELECT_BACKGO);
	prereturn.initRgnSuperButton(IDB_MBTN_BACKGO, IDB_MBTNMASK_02);

	//id change
	idchange.Create(m_hWnd, CRect(41, 75, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERSETTINGSELECT_IDCHANGE);
	idchange.initRgnSuperButton(IDB_MBTN_IDCHANGE, IDB_MBTNMASK_01);

	//business code
	businesscodechange.Create(m_hWnd, CRect(41, 210, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERSETTINGSELECT_BUSINESSCODECHANGE);
	businesscodechange.initRgnSuperButton(IDB_MBTN_BUSINESSCODECHANGE, IDB_MBTNMASK_01);

	memset(&fontinfo, 0, sizeof(LOGFONT));
	fontinfo.lfHeight   = 50;
	fontinfo.lfWeight   = 20;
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
LRESULT CManagerSettingSelectDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	bDestoryFlag=TRUE;

	if(prereturn.IsWindow())
		prereturn.DestroyWindow();
	if(idchange.IsWindow())
		idchange.DestroyWindow();
	if(businesscodechange.IsWindow())
		businesscodechange.DestroyWindow();

	//이미지 ID 제거
	backimage.clear();
	return 0;
}
LRESULT CManagerSettingSelectDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerSettingSelectDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerSettingSelectDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerSettingSelectDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	GetParent().PostMessage(WM_MANAGERMODEBUTTONLICKMSG, nID);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerSettingSelectDlg::OnEraseBkgnd(CDCHandle dc)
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
			//pMemDC -> SetBkColor(RGB(255,0,0));
			SIZE bmSize;
			bit.GetSize(bmSize);
			pOldBitmap = pMemDC -> SelectBitmap(bit);
			//DrawWhiteText(pMemDC);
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
void CManagerSettingSelectDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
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
//|//Dlg destory
//|
//---------------------------------------------------------------
void CManagerSettingSelectDlg::DlgDestory()
{

}
//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CManagerSettingSelectDlg::ImageChange(int _ImageNum)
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
void CManagerSettingSelectDlg::DrawAnimation()
{

}
void CManagerSettingSelectDlg::DrawWhiteText(CDC* pDC)
{
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CManagerSettingSelectDlg::GetCreateTime()
{
	//창 생성 타임
	return	dwDlgActiveTime;
}