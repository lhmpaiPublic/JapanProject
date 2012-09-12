//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ManagerMainDlg.h"

CManagerMainDlg::CManagerMainDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CManagerMainDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CManagerMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_MDLGBACK_MANAGERMAIN_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//돌아가기
	prereturn.Create(m_hWnd, CRect(251, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERMAIN_BACKGO);
	prereturn.initRgnSuperButton(IDB_MBTN_BACKGO, IDB_MBTNMASK_02);

	//
	ok.Create(m_hWnd, CRect(40, 396, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERMAIN_OK);
	ok.initRgnSuperButton(IDB_MBTN_OK, IDB_MBTNMASK_02);

	//clear
	number_clear.Create(m_hWnd, CRect(484, 274, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_CLEAR);
	number_clear.initRgnSuperButton(IDB_ZBTN_NUMBER_CLEAR, IDB_ZBTNMASK_01);

	//decide
	number_decide.Create(m_hWnd, CRect(676, 274, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_DECIDE);
	number_decide.initRgnSuperButton(IDB_ZBTN_NUMBER_DECIDE, IDB_ZBTNMASK_01);

	//0
	number_0.Create(m_hWnd, CRect(580, 274, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_0);
	number_0.initRgnSuperButton(IDB_ZBTN_NUMBER_0, IDB_ZBTNMASK_01);

	//1
	number_1.Create(m_hWnd, CRect(484, 25, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_1);
	number_1.initRgnSuperButton(IDB_ZBTN_NUMBER_1, IDB_ZBTNMASK_01);

	//2
	number_2.Create(m_hWnd, CRect(580, 25, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_2);
	number_2.initRgnSuperButton(IDB_ZBTN_NUMBER_2, IDB_ZBTNMASK_01);

	//3
	number_3.Create(m_hWnd, CRect(676, 25, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_3);
	number_3.initRgnSuperButton(IDB_ZBTN_NUMBER_3, IDB_ZBTNMASK_01);

	//4
	number_4.Create(m_hWnd, CRect(484, 108, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_4);
	number_4.initRgnSuperButton(IDB_ZBTN_NUMBER_4, IDB_ZBTNMASK_01);

	//5
	number_5.Create(m_hWnd, CRect(580, 108, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_5);
	number_5.initRgnSuperButton(IDB_ZBTN_NUMBER_5, IDB_ZBTNMASK_01);

	//6
	number_6.Create(m_hWnd, CRect(676, 108, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_6);
	number_6.initRgnSuperButton(IDB_ZBTN_NUMBER_6, IDB_ZBTNMASK_01);

	//7
	number_7.Create(m_hWnd, CRect(484, 192, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_7);
	number_7.initRgnSuperButton(IDB_ZBTN_NUMBER_7, IDB_ZBTNMASK_01);

	//8
	number_8.Create(m_hWnd, CRect(580, 192, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_8);
	number_8.initRgnSuperButton(IDB_ZBTN_NUMBER_8, IDB_ZBTNMASK_01);

	//9
	number_9.Create(m_hWnd, CRect(676, 192, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_9);
	number_9.initRgnSuperButton(IDB_ZBTN_NUMBER_9, IDB_ZBTNMASK_01);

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
LRESULT CManagerMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	bDestoryFlag=TRUE;
	if(prereturn.IsWindow())
		prereturn.DestroyWindow();
	if(ok.IsWindow())
		ok.DestroyWindow();

	if(number_clear.IsWindow())
		number_clear.DestroyWindow();
	if(number_decide.IsWindow())
		number_decide.DestroyWindow();
	if(number_0.IsWindow())
		number_0.DestroyWindow();
	if(number_1.IsWindow())
		number_1.DestroyWindow();
	if(number_2.IsWindow())
		number_2.DestroyWindow();
	if(number_3.IsWindow())
		number_3.DestroyWindow();
	if(number_4.IsWindow())
		number_4.DestroyWindow();
	if(number_5.IsWindow())
		number_5.DestroyWindow();
	if(number_6.IsWindow())
		number_6.DestroyWindow();
	if(number_7.IsWindow())
		number_7.DestroyWindow();
	if(number_8.IsWindow())
		number_8.DestroyWindow();
	if(number_9.IsWindow())
		number_9.DestroyWindow();

	//이미지 ID 제거
	backimage.clear();

	return 0;
}
LRESULT CManagerMainDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerMainDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerMainDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerMainDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch (nID)
	{
	case IDC_ZBTN_POINTPURCHASEIDENTITY_0:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_1:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_2:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_3:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_4:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_5:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_6:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_7:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_8:
	case IDC_ZBTN_POINTPURCHASEIDENTITY_9:
		{
			if(nID==IDC_ZBTN_POINTPURCHASEIDENTITY_0&&manageridlen==0) break;
			if((manageridlen<MAXLEN_MANAGERID))
			{
				managerid[manageridlen++]=(nID-IDC_ZBTN_POINTPURCHASEIDENTITY_0)+0x30;
				InvalidateRect(NULL);
			}
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_CLEAR:
		{
			manageridlen=0;
			//
			InvalidateRect(NULL);
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_DECIDE:
		{
			//id 슈퍼키
			CString id=_T("");
			CString idcompare=_T("");
			if(manageridlen < MAXLEN_MANAGERID)
			{
				break;
			}
			id = HCTypeChanger::byteTostringValueback(managerid, manageridlen);
			COleDateTime oletime;
			oletime = COleDateTime::GetCurrentTime();
			idcompare.Format(_T("%d%d"), oletime.GetDay()+10, oletime.GetMonth()+10);
			if(id.Compare(idcompare)!=0)
			{
				break;
			}
			ManagerShare.Managerid = id;
			//관리자모드 id 변경
			CWinceIni::WritePrivateProfileString(_T("MANAGER"), _T("ID"), ManagerShare.Managerid, _T("\\NandFlash\\Water\\managerinfo.ini"));
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_MBTN_MANAGERMAIN_OK:
		{
			//id 확인
			CString id=_T("");
			if(manageridlen>0)
				id = HCTypeChanger::byteTostringValueback(managerid, manageridlen);
			if(id.Compare(ManagerShare.Managerid)!=0)
			{
				MessageBox(_T("ID Error"), _T("Manager"), MB_OK);
				break;
			}
		}
	default:
		{
			GetParent().PostMessage(WM_MANAGERMODEBUTTONLICKMSG, nID);
		}break;
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerMainDlg::OnEraseBkgnd(CDCHandle dc)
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
void CManagerMainDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
		//id 입력 데이터
		manageridlen=0;
		memset(&managerid[0], 0, MAXLEN_MANAGERID);
		manageridlen=0;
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
void CManagerMainDlg::DlgDestory()
{

}
//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CManagerMainDlg::ImageChange(int _ImageNum)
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
void CManagerMainDlg::DrawAnimation()
{

}
void CManagerMainDlg::DrawWhiteText(CDC* pDC)
{
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//
	CString id=_T("");
	id = PWViewString.Left(manageridlen);
	pDC->DrawText (id, -1, CRect(138,159,435,245), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CManagerMainDlg::GetCreateTime()
{
	//창 생성 타임
	return	dwDlgActiveTime;
}