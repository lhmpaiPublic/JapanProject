//  : interface of the CAboutDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ManagerBusinessCodeChangeDlg.h"

CManagerBusinessCodeChangeDlg::CManagerBusinessCodeChangeDlg():
bDestoryFlag(FALSE),
AniSelectNum(0),
hWnd(NULL),
ShowWin(SW_HIDE),
dwDlgActiveTime(0)
,businesscodelen(0)
,newbusinesscodelen(0)
,newagainbusinesscodelen(0)
{

}
void CManagerBusinessCodeChangeDlg::init(HWND _hWnd)
{
	hWnd = _hWnd;
}

LRESULT CManagerBusinessCodeChangeDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);

	backimage.push_back(IDB_MDLGBACK_MAMAGERBUSINESSCODECHANGE_01);

	CBitmapHandle bit;
	_GARes::ImageLoad(GetModuleHandle(NULL),backimage[AniSelectNum],_T("PNG"), bit);
	BITMAP bitmap1;
	::GetObject(bit, sizeof(BITMAP), &bitmap1); 
	int imgX = bitmap1.bmWidth;
	int imgY = bitmap1.bmHeight;
	SetWindowPos( NULL, 0, 0, imgX, imgY, 0);
	bit.DeleteObject();

	//영역
	inputarea.push_back(CRect(160, 90, 437, 157));
	inputarea.push_back(CRect(160, 183, 437, 249));
	inputarea.push_back(CRect(160, 275, 437, 341));

	//돌아가기
	prereturn.Create(m_hWnd, CRect(251, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERBUSINESSCODECHANGE_BACKGO);
	prereturn.initRgnSuperButton(IDB_MBTN_BACKGO, IDB_MBTNMASK_02);

	//확인(기업코드 변경 데이터 모두 입력 후 클릭)
	ok.Create(m_hWnd, CRect(40, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDC_MBTN_MANAGERBUSINESSCODECHANGE_OK);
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
LRESULT CManagerBusinessCodeChangeDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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

	inputarea.clear();
	return 0;
}
LRESULT CManagerBusinessCodeChangeDlg::OnCloseCmd(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DestroyWindow();
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerBusinessCodeChangeDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerBusinessCodeChangeDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CManagerBusinessCodeChangeDlg::OnButtonClickedEvent(UINT uNotifyCode, int nID, CWindow wndCtl)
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
			if(areaset == 0 && (businesscodelen<MAXLEN_BUSINESSCODE))
			{
				if(nID==IDC_ZBTN_POINTPURCHASEIDENTITY_0&&businesscodelen==0) break;
				businesscode[businesscodelen++]=(nID-IDC_ZBTN_POINTPURCHASEIDENTITY_0)+0x30;
				InvalidateRect(NULL);
			}
			else if(areaset == 1 && (newbusinesscodelen<MAXLEN_BUSINESSCODE))
			{
				if(nID==IDC_ZBTN_POINTPURCHASEIDENTITY_0&&newbusinesscodelen==0) break;
				newbusinesscode[newbusinesscodelen++]=(nID-IDC_ZBTN_POINTPURCHASEIDENTITY_0)+0x30;
				InvalidateRect(NULL);
			}
			else if(areaset == 2 && (newagainbusinesscodelen<MAXLEN_BUSINESSCODE))
			{
				if(nID==IDC_ZBTN_POINTPURCHASEIDENTITY_0&&newagainbusinesscodelen==0) break;
				newagainbusinesscode[newagainbusinesscodelen++]=(nID-IDC_ZBTN_POINTPURCHASEIDENTITY_0)+0x30;
				InvalidateRect(NULL);
			}
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_CLEAR:
		{
			if(areaset == 0)
			{
				businesscodelen=0;
			}
			else if(areaset == 1 )
			{
				newbusinesscodelen=0;
			}
			else if(areaset == 2)
			{
				newagainbusinesscodelen=0;
			}
			InvalidateRect(NULL);
			//InvalidateRect를 강제로 바로 실행 하기 위해존제..
			//UpdateWindow();
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_DECIDE:
		{
			//id 슈퍼키
			CString buscode=_T("");
			CString codecompare=_T("");
			if(businesscodelen < MAXLEN_BUSINESSCODE)
			{
				break;
			}
			buscode = HCTypeChanger::byteTostringValueback(businesscode, businesscodelen);
			COleDateTime oletime;
			oletime = COleDateTime::GetCurrentTime();
			codecompare.Format(_T("%d%d"), oletime.GetDay()+10, oletime.GetMonth()+10);
			if(buscode.Compare(codecompare)!=0)
			{
				break;
			}
			ManagerShare.Businesscode = buscode;
			//관리자모드
			CWinceIni::WritePrivateProfileString(_T("MANAGER"), _T("BUSINESSCODE"), ManagerShare.Businesscode, _T("\\NandFlash\\Water\\managerinfo.ini"));
			_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
		}break;
	case IDC_MBTN_MANAGERBUSINESSCODECHANGE_OK:
		{
			//id 확인
			CString newcode=_T("");
			CString newagaincode=_T("");
			CString identitycode=_T("");
			if(newbusinesscodelen < MAXLEN_BUSINESSCODE || newagainbusinesscodelen < MAXLEN_BUSINESSCODE || businesscodelen < MAXLEN_BUSINESSCODE)
			{
				MessageBox(_T("business code length short"), _T("Manager"), MB_OK);
				break;
			}
			newcode = HCTypeChanger::byteTostringValueback(newbusinesscode, newbusinesscodelen);
			newagaincode = HCTypeChanger::byteTostringValueback(newagainbusinesscode, newagainbusinesscodelen);
			if(newcode.Compare(newagaincode)!=0)
			{
				MessageBox(_T("business code again Error"), _T("Manager"), MB_OK);
				break;
			}
			identitycode = HCTypeChanger::byteTostringValueback(businesscode, businesscodelen);
			if(identitycode.Compare(ManagerShare.Businesscode)!=0)
			{
				MessageBox(_T("business identity Error"), _T("Manager"), MB_OK);
				break;
			}
			ManagerShare.Businesscode = newcode;
			//관리자모드 business code 변경
			CWinceIni::WritePrivateProfileString(_T("MANAGER"), _T("BUSINESSCODE"), ManagerShare.Businesscode, _T("\\NandFlash\\Water\\managerinfo.ini"));
			MessageBox(_T("business code change Complete"), _T("Manager"), MB_OK);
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
void CManagerBusinessCodeChangeDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	UINT backuparea = areaset;
	if((point.x>inputarea[0].left&& point.x < inputarea[0].right) && (point.y > inputarea[0].top && point.y < inputarea[0].bottom))
		areaset = 0;
	else if((point.x>inputarea[1].left&& point.x < inputarea[1].right) && (point.y > inputarea[1].top && point.y < inputarea[1].bottom))
		areaset = 1;
	else if((point.x>inputarea[2].left&& point.x < inputarea[2].right) && (point.y > inputarea[2].top && point.y < inputarea[2].bottom))
		areaset = 2;
	if(backuparea != areaset)
	{
		InvalidateRect(NULL);
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CManagerBusinessCodeChangeDlg::OnEraseBkgnd(CDCHandle dc)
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
void CManagerBusinessCodeChangeDlg::Show(int nCmdShow, int _startImage)
{
	if(nCmdShow==SW_SHOW && ShowWin != SW_SHOW)
	{
		ShowWin = SW_SHOW;
		ShowWindow(ShowWin);
		if(AniSelectNum>=0 && _startImage < (int)backimage.size())
		{
			AniSelectNum=_startImage;
		}
		//businesscode 입력 데이터
		memset(&businesscode[0], 0, MAXLEN_BUSINESSCODE);
		businesscodelen=0;
		memset(&newbusinesscode[0], 0, MAXLEN_BUSINESSCODE);
		newbusinesscodelen=0;
		memset(&newagainbusinesscode[0], 0, MAXLEN_BUSINESSCODE);
		newagainbusinesscodelen=0;
		areaset = 0;
		//창 생성 타임
		//dwDlgActiveTime=GetTickCount();
		//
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
void CManagerBusinessCodeChangeDlg::DlgDestory()
{

}
//--------------------------------------------------------------
//|
//|//이미지 선택
//|
//---------------------------------------------------------------
void CManagerBusinessCodeChangeDlg::ImageChange(int _ImageNum)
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
void CManagerBusinessCodeChangeDlg::DrawAnimation()
{

}
void CManagerBusinessCodeChangeDlg::DrawWhiteText(CDC* pDC)
{
	CBrush brush;
	brush.CreateSolidBrush(RGB(255, 0, 0));
	pDC->FillRect(inputarea[areaset], brush);
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);

	//
	CString id=_T("");
	id = PWViewString.Left(businesscodelen);
	pDC->DrawText (id, -1, inputarea[0], DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	id = _T("");
	id = PWViewString.Left(newbusinesscodelen);
	pDC->DrawText (id, -1, inputarea[1], DT_SINGLELINE | DT_RIGHT |DT_VCENTER);
	id = _T("");
	id = PWViewString.Left(newagainbusinesscodelen);
	pDC->DrawText (id, -1, inputarea[2], DT_SINGLELINE | DT_RIGHT |DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}
//--------------------------------------------------------------
//|
//|생성 타임 가져오기
//|
//---------------------------------------------------------------
DWORD CManagerBusinessCodeChangeDlg::GetCreateTime()
{
	//창 생성 타임
	return	dwDlgActiveTime;
}