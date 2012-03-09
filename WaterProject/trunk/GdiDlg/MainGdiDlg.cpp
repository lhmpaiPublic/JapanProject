#include "stdAfx.h"
#include "MainGdiDlg.h"
#include <imaging.h>
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
//스래드 타임아웃
#define THREAD_LOOPTIME 1000
SharData GlobalShare;
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
m_memDC(NULL),
pImgFactory(NULL)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
	if( m_memDC )
	{
		delete m_memDC;
	}
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::Release()
{
	test.NFCDisConnect();

	if(WaterClose.IsWindow())
		WaterClose.DestroyWindow();
	//
	if(backimage)
		backimage.DeleteObject();
// 	for (int dlg = 0; dlg < (int)dlgWater.size(); dlg++)
// 	{
// 		delete dlgWater[dlg];
// 	}
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------

void CMainGdiDlg::initDlg(HWND _hWnd)
{
	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
	//========================================

	//배경 이미지
	_GARes::ImageLoad(GetModuleHandle(NULL),IDB_DLGBACK_BUTTONTOUCH_01,_T("PNG"), backimage);
	BITMAP bitmap;
	::GetObject(backimage, sizeof(BITMAP), &bitmap); 
	int imgX = bitmap.bmWidth;
	int imgY = bitmap.bmHeight;
	SetWindowPos(hWnd, NULL, 0, 0, imgX, imgX, 0);

	//종료
	WaterClose.Create(hWnd, CRect(39, 395, 0, 0),_T(""), WS_CHILD | WS_VISIBLE , 0, IDOK);
	WaterClose.initRgnSuperButton(IDB_BTN_BACKGO, IDB_BTNMASK_04);

	DebugDlg->Write(_T("유니코드 테스트"));
	DebugDlg->Write(_T("English 한글"));

	BOOL b = test.initAQdeviceCmd(hWnd, _T("DualDlleMbedded.dll"));
	test.NFCAtypeConnect(this, AtypEventMessageCall, MtypEventMessageCall, DisConnectEventMessageCall);

	CCardDetectDlg* detectdlg=NULL;
	detectdlg=new CCardDetectDlg;
	detectdlg->Create(hWnd);
	dlgWater.push_back(detectdlg);
	//
	CContainerSetCardDetectDlg* containersetcarddetectdlg=NULL;
	containersetcarddetectdlg=new CContainerSetCardDetectDlg;
	containersetcarddetectdlg->Create(hWnd);
	dlgWater.push_back(containersetcarddetectdlg);
	//
	CContainerSetDlg* containsetdlg=NULL;
	containsetdlg=new CContainerSetDlg;
	containsetdlg->Create(hWnd);
	dlgWater.push_back(containsetdlg);
	//
	CManuSelectDlg* selectdlg=NULL;
	selectdlg=new CManuSelectDlg;
	selectdlg->Create(hWnd);
	dlgWater.push_back(selectdlg);

	//
	CPointIdentifyDlg* pointidentfidlg=NULL;
	pointidentfidlg=new CPointIdentifyDlg;
	pointidentfidlg->Create(hWnd);
	dlgWater.push_back(pointidentfidlg);
	//
	CWaterOutCompleteDlg* wateroutcompletdlg=NULL;
	wateroutcompletdlg=new CWaterOutCompleteDlg;
	wateroutcompletdlg->Create(hWnd);
	dlgWater.push_back(wateroutcompletdlg);
	//
	CWaterOutDlg* wateroutdlg=NULL;
	wateroutdlg=new CWaterOutDlg;
	wateroutdlg->Create(hWnd);
	dlgWater.push_back(wateroutdlg);
	//
	CWaterQuantitySelectDlg* waterquantitydlg=NULL;
	waterquantitydlg=new CWaterQuantitySelectDlg;
	waterquantitydlg->Create(hWnd);
	dlgWater.push_back(waterquantitydlg);	

	//
	dlgWater[dlgmanuselect_buttontouch]->Show(SW_SHOW);
	ActiveDlg = dlgmanuselect_buttontouch;
	//에러창
	dlgError = new CErrorPopDlg();
	//
	ThreadMakeObject();

	GlobalShare.cardpoint=_T("1000");
}
//--------------------------------------------------------------
//|
//|Dlg 배경 그리기 함수
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::EraseBkgnd(CDCHandle dc)
{
	if(!m_memDC)
	{
		m_memDC = new CMemDC(hWnd);
	}
	if(backimage)
	{
		// create memory DC
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(dc.m_hDC);
		CBitmapHandle pOldBitmap;
		pMemDC -> SetBkColor(RGB(255,0,0));
		SIZE bmSize;
		backimage.GetSize(bmSize);
		pOldBitmap = pMemDC -> SelectBitmap(backimage);
		dc.BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
		pMemDC -> SelectBitmap(pOldBitmap);
		delete pMemDC;
	}
	//모두 그리고 복사한다
	m_memDC->Paint( );
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Dlg 그리기 함수
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawPaint()
{
	if(!m_memDC)
	{
		m_memDC = new CMemDC(hWnd);
	}


	//모두 그리고 복사한다
	m_memDC->Paint( );
}

//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	BOOL b=FALSE;
	switch(nID)
	{
	case IDC_CLOSE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ShowWindow(hWnd, SW_SHOW);
		}break;
	case IDC_CARDDETECTDLGBTN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterquantityselect_buyquantityselect;
			dlgWater[dlgwaterquantityselect_buyquantityselect]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETCARDDETECTDLGBTN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcarddetect_screenrightcardreader;
			dlgWater[dlgcarddetect_screenrightcardreader]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETDLGBTN_GETWATERBUTTON:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainersetcarddetect_containerprepare;
			dlgWater[dlgcontainersetcarddetect_containerprepare]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_POINTFINDTHIS:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainerset_containerset;
			dlgWater[dlgcontainerset_containerset]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_BUYTHIS:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterout_waterout;
			dlgWater[dlgwaterout_waterout]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_POINTCHARGE:
		{
			static int staticimagenum = 0;
			dlgError->init((CErrorPopDlg::ErrorImageListSet)staticimagenum++);
			dlgError->DoModal(hWnd);
			if(CErrorPopDlg::watercolding==staticimagenum)
			{
				staticimagenum=0;
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgmanuselect_buttontouch;
				dlgWater[dlgmanuselect_buttontouch]->Show(SW_SHOW);
			}
		}break;
	case IDC_POINTIDENTIFYDLGBTN_BUYTHIS:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect_buttontouch;
			dlgWater[dlgmanuselect_buttontouch]->Show(SW_SHOW);
		}break;
		// 	case IDC_POINTIDENTIFYDLGBTN_NOTBUYCLOSE:
		// 		{
		// 			dlgWater[ActiveDlg]->Show(SW_HIDE);
		// 			ActiveDlg = dlgmanuselect_buttontouch;
		// 			dlgWater[dlgmanuselect_buttontouch]->Show(SW_SHOW);
		// 		}break;
	case IDC_WATEROUTCOMPLETEBTN_CONTINUOUSLYBUY:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointidentify_pointfind_continuouslybuy;
			dlgWater[dlgpointidentify_pointfind_continuouslybuy]->Show(SW_SHOW);
		}break;
	case IDC_WATERQUANTITYSELECTDLGBTN_WATER250MLBUY:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwateroutcomplete_wateroutcomplet;
			dlgWater[dlgwateroutcomplete_wateroutcomplet]->Show(SW_SHOW);
		}break;
		// 	case IDC_WATERQUANTITYSELECTDLGBTN_WATER500MLBUY:
		// 		{
		// 			dlgWater[ActiveDlg]->Show(SW_HIDE);
		// 			ActiveDlg = dlgmanuselect_buttontouch;
		// 			dlgWater[dlgmanuselect_buttontouch]->Show(SW_SHOW);
		// 		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|텍스트 쓴다
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawWhiteText(CDC* pDC, CRect textrc, CString text)
{
// 	if(text.GetLength())
// 	{
// 		CFont font;
// 		font.CreateFontIndirect(&fontinfo);
// 		int nOldMode = pDC->SetBkMode(TRANSPARENT);
// 		pDC->SetTextColor(fontcolor);
// 		HFONT hOldFont  = pDC->SelectFont (font);
// 		pDC->DrawText (text, -1, textrc, DT_SINGLELINE | DT_LEFT |	DT_VCENTER);
// 
// 		pDC->SelectFont (hOldFont);
// 		pDC->SetBkMode(nOldMode);
// 	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainGdiDlg::ThreadMakeObject()
{
	////////////////////////////////////////////////////////////////
	// 스레드 생성
	maingdithread.Create(ThreadProcess, (LPVOID)this);
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CMainGdiDlg::ThreadProcess(LPVOID lpArg)
{
	CMainGdiDlg *maingdi = (CMainGdiDlg *)lpArg;
	maingdi->MainThreadFunc();
	CMainGdiDlg *Dlg = (CMainGdiDlg *)lpArg;
	while (Dlg->maingdithread.IsRunning()  && Dlg->maingdithread.WaitForThread(THREAD_LOOPTIME)==FALSE)
	{
		Dlg->MainThreadFunc();
	}
	Dlg->maingdithread.SetCloseEvent();
	return 0;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
static int looptemp = 0;
void CMainGdiDlg::MainThreadFunc()
{
	if(dlgWater[ActiveDlg])
		dlgWater[ActiveDlg]->DrawAnimation();
	looptemp--;
	if(looptemp<= 0 && dlgError->bDestoryFlag==FALSE)
	{
		looptemp = 0;
		dlgError->EndDialog(0);

	}
}
DWORD WINAPI CMainGdiDlg::AtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->AtypEventMessage(eventdata, eventdatalen);
}
DWORD CMainGdiDlg::AtypEventMessage(byte* eventdata, int eventdatalen)
{
	DebugDlg->Write(_T("a type"));
	return 0;
}
DWORD WINAPI CMainGdiDlg::MtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->MtypEventMessage(eventdata, eventdatalen);
}
DWORD CMainGdiDlg::MtypEventMessage(byte* eventdata, int eventdatalen)
{
	int senddatalen=0;
	BYTE senddata[BUFFSIZE_1024];
	DebugDlg->Write(_T("Mifare type"));
	senddata[0]=0x31;
	senddata[1]=0x32;
	senddata[2]=0x33;
	senddata[3]=0x34;
	senddata[4]=0x00;
	senddata[5]=0x00;
	NFCErrorCode err = test.DEA_Authkey(senddata, 4);
	if(err == DE_OK)
	{
		DebugDlg->Write(_T("Mifare type key 인증"));
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::DisConnectEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->DisConnectEventMessage(eventdata, eventdatalen);
}
DWORD CMainGdiDlg::DisConnectEventMessage(byte* eventdata, int eventdatalen)
{
	DebugDlg->Write(_T("Card DisConnect"));
	return 0;
}