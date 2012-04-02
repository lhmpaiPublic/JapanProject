//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PointPurchaseidentityDlg.h"

//#define THREAD_LOOPTIME 1000

CPointPurchaseidentityDlg::CPointPurchaseidentityDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
{

}
void CPointPurchaseidentityDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CPointPurchaseidentityDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_ZDLGBACK_BUYPOINT_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//돌아가기
	prereturn.Create(m_hWnd, CRect(39, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_BACKGO_01);
	prereturn.initRgnSuperButton(IDB_ZBTN_BACKGO_01, IDB_ZBTNMASK_02);

	//카드 충전
	cardcharge.Create(m_hWnd, CRect(421, 368, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_ZBTN_POINTPURCHASEIDENTITY_CARDCHARGE);
	cardcharge.initRgnSuperButton(IDB_ZBTN_CARDCHARGE, IDB_ZBTNMASK_02);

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

	//스래드 생성
	//AniThread.Create(ThreadProcess, (LPVOID)this);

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
LRESULT CPointPurchaseidentityDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
	if(cardcharge.IsWindow())
		cardcharge.DestroyWindow();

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
LRESULT CPointPurchaseidentityDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CPointPurchaseidentityDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CPointPurchaseidentityDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CPointPurchaseidentityDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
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
			if(nID==IDC_ZBTN_POINTPURCHASEIDENTITY_0&&chargelen==0) break;
			if((chargelen<MAXLEN_MAXMONEY))
			{
				chargemoney[chargelen++]=(nID-IDC_ZBTN_POINTPURCHASEIDENTITY_0)+0x30;
				InvalidateRect(NULL);
				//InvalidateRect를 강제로 바로 실행 하기 위해존제..
				UpdateWindow();
			}
			_GASOUND::SoundPlay(_T("\\NandFlash\\JapanCharge\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_CLEAR:
		{
			chargelen=0;
			ChargeShare.PurchasePoint=_T("0");
			//
			cardcharge.EnableWindow(FALSE);
			InvalidateRect(NULL);
			//InvalidateRect를 강제로 바로 실행 하기 위해존제..
			UpdateWindow();
			_GASOUND::SoundPlay(_T("\\NandFlash\\JapanCharge\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_DECIDE:
		{
			ChargeShare.PurchaseMoney= HCTypeChanger::byteTostringValueback(chargemoney, chargelen);
			ChargeShare.PurchasePoint= HCTypeChanger::byteTostringValueback(chargemoney, chargelen);
			//
			cardcharge.EnableWindow(TRUE);
			InvalidateRect(NULL);
			//InvalidateRect를 강제로 바로 실행 하기 위해존제..
			UpdateWindow();
			_GASOUND::SoundPlay(_T("\\NandFlash\\JapanCharge\\button.wav"));
		}break;
	default:
		{
			GetParent().PostMessage(WM_CHARGEBUTTONLICKMSG, nID);
		}break;
	}
}
//--------------------------------------------------------------
//|
//|버튼 애니메이션
//|
//---------------------------------------------------------------
// void CPointPurchaseidentityDlg::AnimationFunc()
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
// DWORD WINAPI CPointPurchaseidentityDlg::ThreadProcess(LPVOID lpArg)
// {
// 	CPointPurchaseidentityDlg *Dlg = (CPointPurchaseidentityDlg *)lpArg;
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
BOOL CPointPurchaseidentityDlg::OnEraseBkgnd(CDCHandle dc)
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
void CPointPurchaseidentityDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
		//money 입력 데이터
		memset(&chargemoney[0], 0, MAXLEN_MAXMONEY);
		chargelen=0;
		ChargeShare.PurchasePoint=_T("0");
		//창 생성 타임
		dwDlgActiveTime=GetTickCount();
		//
		cardcharge.EnableWindow(FALSE);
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
void CPointPurchaseidentityDlg::ImageChange(int _ImageNum)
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
void CPointPurchaseidentityDlg::DrawAnimation()
{

}
void CPointPurchaseidentityDlg::DrawWhiteText(CDC* pDC)
{
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	//구입 금액
	CString money=_T("0");
	if(chargelen>0)
		money = HCTypeChanger::byteTostringValueback(chargemoney, chargelen);
	pDC->DrawText (money, -1, CRect(233,109,397,149), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	//구입 포인트
	pDC->DrawText (ChargeShare.PurchasePoint, -1, CRect(233,221,397,262), DT_SINGLELINE | DT_RIGHT |DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CPointPurchaseidentityDlg::GetCreateTime()
{
	return 0;
}