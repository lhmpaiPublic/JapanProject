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
//정수기 공유 data
SharData GlobalShare;
//카드 Data
CardSharData CardShare;
//물 data
WaterPurchaseShareData WaterShare;
//충전 FLOW 공유 데이터
ChargePurchaseShareData ChargeShare;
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
	cardTtrl.NFCDisConnect();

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

	BOOL b = cardTtrl.initAQdeviceCmd(hWnd, _T("DualDlleMbedded.dll"));
	cardTtrl.NFCAtypeConnect(this, AtypEventMessageCall, MtypEventMessageCall, DisConnectEventMessageCall);

	//정수기 PCB
	//
	WaterCtrl.initWaterCtrl(this, WaterEventFunc, DebugFunc);

	//null dlg
	IMainGdiDlg* _dlgnull=NULL;
	dlgWater[dlgnull]=_dlgnull;

	carddetectdlg.Create(hWnd);
	dlgWater[dlgcarddetect]=&carddetectdlg;
	//
	containersetcarddetectdlg.Create(hWnd);
	dlgWater[dlgcontainersetcarddetect]=&containersetcarddetectdlg;
	//
	containsetdlg.Create(hWnd);
	dlgWater[dlgcontainerset]=&containsetdlg;
	//
	manuselectdlg.Create(hWnd);
	dlgWater[dlgmanuselect]=&manuselectdlg;

	//
	pointidentfidlg.Create(hWnd);
	dlgWater[dlgpointidentify]=&pointidentfidlg;
	//
	wateroutcompletdlg.Create(hWnd);
	dlgWater[dlgwateroutcomplete]=&wateroutcompletdlg;
	//
	wateroutdlg.Create(hWnd);
	dlgWater[dlgwaterout]=&wateroutdlg;
	//
	waterquantitydlg.Create(hWnd);
	dlgWater[dlgwaterquantityselect]=&waterquantitydlg;
	//charge charge
	//
	chargeselectmanudlg.Create(hWnd);
	dlgWater[dlgchargeselectmenu]=&chargeselectmanudlg;
	//
	pointcheckcardchargedlg.Create(hWnd);
	dlgWater[dlgpointcheckcardcharge]=&pointcheckcardchargedlg;
	//
	pointcheckcarddetectdlg.Create(hWnd);
	dlgWater[dlgpointcheckcarddetect]=&pointcheckcarddetectdlg;
	//
	rollbackchargeidentitydlg.Create(hWnd);
	dlgWater[dlgrollbackchargeidentity]=&rollbackchargeidentitydlg;
	//
	cancelpointidentitydlg.Create(hWnd);
	dlgWater[dlgcancelpointidentity]=&cancelpointidentitydlg;
	//
	chargeidentitycarddetectdlg.Create(hWnd);
	dlgWater[dlgchargeidentitycarddetect]=&chargeidentitycarddetectdlg;
	//
	chargecancelcompletedlg.Create(hWnd);
	dlgWater[dlgchargecancelcomplete]=&chargecancelcompletedlg;
	//
	pointpurchaseidentitydlg.Create(hWnd);
	dlgWater[dlgpointpurchaseidentity]=&pointpurchaseidentitydlg;
	//
	userididentitydlg.Create(hWnd);
	dlgWater[dlguserididentity]=&userididentitydlg;
	//
	chargepurchasepointdlg.Create(hWnd);
	dlgWater[dlgchargepurchasepoint]=&chargepurchasepointdlg;
	//
	chargetotalpointdlg.Create(hWnd);
	dlgWater[dlgchargetotalpoint]=&chargetotalpointdlg;

	//
	dlgWater[dlgmanuselect]->Show(SW_SHOW);
	ActiveDlg = dlgmanuselect;
	//에러창
	dlgError = new CErrorPopDlg();
	dlgError->Create(hWnd);
	//충전 에러창
	dlgChargeError = new CChargeErrorPopDlg();
	dlgChargeError->Create(hWnd);
	//충전 전체 취소 확인 창
	chargeallcancel = new CAllCancelInquireDlg();
	chargeallcancel->Create(hWnd);
	//
	ThreadMakeObject();

	//카드 detect 시 flow가 충전이나 판매나 아니면 아무것도 아니냐 판단
	CardShare.flowflage = CWaterCmdFormat::flowflage_none;

	//카드 접촉을 왜 했는지 판단하는 flage
	CardShare.detecflage=CWaterCmdFormat::carddetectflage_none;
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
static int looptemp = 0;
static int loopchargetemp = 0;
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
			ActiveDlg = dlgwaterquantityselect;
			dlgWater[dlgwaterquantityselect]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETCARDDETECTDLGBTN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcarddetect;
			dlgWater[dlgcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETDLGBTN_GETWATERBUTTON:
		{
			byte wateroutcmd = 0x4F;
			DebugDlg->Write(_T("----------water out command start--------------------------"));
			WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_sellon);
			DebugDlg->Write(_T("-----------water out command end-------------------------"));
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterout;
			dlgWater[dlgwaterout]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_POINTFINDTHIS:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_waterpurchasepointcheck;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcarddetect;
			dlgWater[dlgcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_BUYTHIS:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterquantityselect;
			dlgWater[dlgwaterquantityselect]->Show(SW_SHOW);
		}break;
	case IDC_MANUSELECTDLGBTN_POINTCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_POINTIDENTIFYDLGBTN_BUYTHIS:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterquantityselect;
			dlgWater[dlgwaterquantityselect]->Show(SW_SHOW);
		}break;
	case IDC_POINTIDENTIFYDLGBTN_NOTBUYCLOSE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_WATEROUTCOMPLETEBTN_CONTINUOUSLYBUY:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_WATERQUANTITYSELECTDLGBTN_WATER250MLBUY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_water250mlbuy;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainersetcarddetect;
			dlgWater[dlgcontainersetcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_WATERQUANTITYSELECTDLGBTN_WATER500MLBUY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_water500mlbuy;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainersetcarddetect;
			dlgWater[dlgcontainersetcarddetect]->Show(SW_SHOW);
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ChargeButtonClickedMessage(UINT uNotifyCode, int nID)
{
	BOOL b=FALSE;
	switch(nID)
	{
	case IDC_ZBTN_CHARGESELECTMANU_POINTIDENTITY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_pointcheckcarddetect;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointcheckcarddetect;
			dlgWater[dlgpointcheckcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGESELECTMANU_CARDCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointpurchaseidentity;
			dlgWater[dlgpointpurchaseidentity]->Show(SW_SHOW);
			dlgChargeError->init(CChargeErrorPopDlg::blackcard);
			dlgChargeError->ShowWindow(SW_SHOW);
		}break;
	case IDC_ZBTN_POINTCHECKCARDCHARGE_BACKGO_01:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_POINTCHECKCARDCHARGE_CARDCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointpurchaseidentity;
			dlgWater[dlgpointpurchaseidentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_POINTCHECKCARDDETECT_BACKGO_02:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_ROLLBACKCHARGEIDENTITY_PAYMENTCOMPLETE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcancelpointidentity;
			dlgWater[dlgcancelpointidentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CANCELPOINTIDENTITY_BACKGO_01:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargetotalpoint;
			dlgWater[dlgchargetotalpoint]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CANCELPOINTIDENTITY_CHARGECANCEL:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_cancelpointidentity;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeidentitycarddetect;
			dlgWater[dlgchargeidentitycarddetect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGEIDENTITYCARDDETECT_BACKGO_02:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGECANCELCOMPLETE_CANCELCOMPLETE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_BACKGO_01:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
			dlgChargeError->init(CChargeErrorPopDlg::blackcard);
			dlgChargeError->ShowWindow(SW_HIDE);
		}break;
	case IDC_ZBTN_POINTPURCHASEIDENTITY_CARDCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlguserididentity;
			dlgWater[dlguserididentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_USERIDIDENTITY_BACKGO_01:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointpurchaseidentity;
			dlgWater[dlgpointpurchaseidentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_USERIDIDENTITY_CARDCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargepurchasepoint;
			dlgWater[dlgchargepurchasepoint]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGEPURCHASEPOINT_BACKGO_01:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlguserididentity;
			dlgWater[dlguserididentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGEPURCHASEPOINT_CARDCHARGE:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detecflage=CWaterCmdFormat::carddetectflage_chargeidentity;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeidentitycarddetect;
			dlgWater[dlgchargeidentitycarddetect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGEPURCHASEPOINT_TOP:
		{
			chargeallcancel->DoModal(hWnd);
		}break;
	case IDC_ZBTN_CHARGETOTALPOINT_PAYMENTCOMPLETE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGETOTALPOINT_CANCELLATION:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcancelpointidentity;
			dlgWater[dlgcancelpointidentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_ALLCANCELINQUIRE_YES:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
		}break;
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
void CMainGdiDlg::MainThreadFunc()
{
	if(dlgWater[ActiveDlg])
		dlgWater[ActiveDlg]->DrawAnimation();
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
	NFCErrorCode err = cardTtrl.DEA_Authkey(senddata, 4);
	if(err == DE_OK)
	{
		DebugDlg->Write(_T("Mifare type key AUTH"));
		int outdatalen;
		BYTE outdata[BUFFSIZE_1024];
		CString str;
		DebugDlg->Write(_T("print Card data"));
		for(int i = 0; i < 3; i++)
		{
			str=_T("");
			outdatalen=0;
			err = cardTtrl.DEA_Read(4+i, &outdatalen, outdata);
			if(err == DE_OK)
			{
				memcpy(&CardShare.cardlowedata[(CWaterCmdFormat::CardDataKind)i][0], &outdata[1], MAXLEN_CRADDATA);
				str.Format(_T("blockno:%d, data:%s"), 4+i, HCTypeChanger::byteToHexbyteValue(outdata, outdatalen));
				DebugDlg->Write(str.GetBuffer(0));

				switch ((CWaterCmdFormat::CardDataKind)i)
				{
				case CWaterCmdFormat::carddata_serial:
					{
						CardShare.cardserialnumber=HCTypeChanger::byteTostringValue(&outdata[1], 16);
					}break;
				case CWaterCmdFormat::carddata_point:
					{
						CardShare.cardpoint=HCTypeChanger::byteTostringValue(&outdata[1], 8);
						CardShare.usecount=HCTypeChanger::byteTostringValue(&outdata[9], 8);
					}break;
				case CWaterCmdFormat::carddata_date:
					{
						CardShare.expiredate=HCTypeChanger::byteTostringValue(&outdata[1], 8);
						CardShare.beforedate=HCTypeChanger::byteTostringValue(&outdata[9], 8);
					}break;
				}
			}			
		}
		//카드가 접촉 상태에서 어떤 상태에서 카드가 접촉했는지 판단하기 위한 루틴
		switch (CardShare.detecflage)
		{
		case CWaterCmdFormat::carddetectflage_none:
			{

			}break;
		case CWaterCmdFormat::carddetectflage_pointcheckcarddetect:
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgpointcheckcardcharge;
				dlgWater[dlgpointcheckcardcharge]->Show(SW_SHOW);
			}break;
		case CWaterCmdFormat::carddetectflage_chargeidentity:
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgchargetotalpoint;
				dlgWater[dlgchargetotalpoint]->Show(SW_SHOW);
			}break;
		case CWaterCmdFormat::carddetectflage_cancelpointidentity:
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgchargecancelcomplete;
				dlgWater[dlgchargecancelcomplete]->Show(SW_SHOW);
			}break;
		case CWaterCmdFormat::carddetectflage_water250mlbuy:
			{
				LONG64 templ;
				char tempstrl[MAX_PATH];
				memset(&tempstrl[0], 0, MAX_PATH);
				HCTypeChanger::stringtolong64(CardShare.cardpoint, templ);
				if(templ>=10)
				{
					//============================================
					// 날짜 시간 얻기
					//=============================================
					COleDateTime oletime;
					oletime = COleDateTime::GetCurrentTime();
					CString strtime;
					strtime.Format(_T("date:%04d%02d%02d"),oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
					DebugDlg->Write(strtime.GetBuffer(0));

					//1포인트 다운
					templ-=10;
					sprintf_s(tempstrl, MAX_PATH, "%d", templ);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempstrl, strlen(tempstrl));

					NFCErrorCode rwerr;
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CRADDATA, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
					CardShare.cardpoint=HCTypeChanger::byteTostringValue(&outdata[1], 8);
					CardShare.usecount=HCTypeChanger::byteTostringValue(&outdata[9], 8);
					str=_T("");
					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(outdata, outdatalen));
					DebugDlg->Write(str.GetBuffer(0));
				}

				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgcontainerset;
				dlgWater[dlgcontainerset]->Show(SW_SHOW);
			}break;
		case CWaterCmdFormat::carddetectflage_water500mlbuy:
			{
				LONG64 templ;
				char tempstrl[MAX_PATH];
				memset(&tempstrl[0], 0, MAX_PATH);
				HCTypeChanger::stringtolong64(CardShare.cardpoint, templ);
				if(templ>=30)
				{
					//============================================
					// 날짜 시간 얻기
					//=============================================
					COleDateTime oletime;
					oletime = COleDateTime::GetCurrentTime();
					CString strtime;
					strtime.Format(_T("date:%04d%02d%02d"),oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
					DebugDlg->Write(strtime.GetBuffer(0));

					//1포인트 다운
					templ-=30;
					sprintf_s(tempstrl, MAX_PATH, "%d", templ);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempstrl, strlen(tempstrl));

					NFCErrorCode rwerr;
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CRADDATA, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
					CardShare.cardpoint=HCTypeChanger::byteTostringValue(&outdata[1], 8);
					CardShare.usecount=HCTypeChanger::byteTostringValue(&outdata[9], 8);
					str=_T("");
					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(outdata, outdatalen));
					DebugDlg->Write(str.GetBuffer(0));
				}

				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgcontainerset;
				dlgWater[dlgcontainerset]->Show(SW_SHOW);
			}break;
		case CWaterCmdFormat::carddetectflage_waterpurchasepointcheck:
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgpointidentify;
				dlgWater[dlgpointidentify]->Show(SW_SHOW);
			}break;
		}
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
DWORD WINAPI CMainGdiDlg::WaterEventFunc(LPVOID lpThreadParameter, CWaterCmdFormat::WaterCheck check)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->WaterEventMessage(check);
}
DWORD  CMainGdiDlg::WaterEventMessage(CWaterCmdFormat::WaterCheck check)
{
	switch(check)
	{
	case CWaterCmdFormat::water_ready:
		{
			//급수완료 UI 표기용
			if(WaterShare.watercheckflage==CWaterCmdFormat::water_run)
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgwateroutcomplete;
				dlgWater[dlgwateroutcomplete]->Show(SW_SHOW);
			}
			WaterShare.watercheckflage=CWaterCmdFormat::water_ready;
			DebugDlg->Write(_T("water ready"));
		}break;
	case CWaterCmdFormat::water_readycomplete:
		{
			//급수완료 UI 표기용
			if(WaterShare.watercheckflage==CWaterCmdFormat::water_run)
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgwateroutcomplete;
				dlgWater[dlgwateroutcomplete]->Show(SW_SHOW);
			}
			WaterShare.watercheckflage=CWaterCmdFormat::water_readycomplete;
			DebugDlg->Write(_T("water ready complete"));
		}break;
	case CWaterCmdFormat::water_run:
		{
			//급수 중 UI 표기용
			if(WaterShare.watercheckflage==CWaterCmdFormat::water_readycomplete)
			{

			}
			WaterShare.watercheckflage=CWaterCmdFormat::water_run;
			DebugDlg->Write(_T("water run"));
		}break;
	case CWaterCmdFormat::water_error:
		{
			WaterShare.watercheckflage=CWaterCmdFormat::water_error;
			DebugDlg->Write(_T("water error"));
		}break;
	}
	return 0;
}
DWORD WINAPI CMainGdiDlg::DebugFunc(LPVOID lpThreadParameter, byte* data, int datalen, bool bsend)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->DebugMessage(data, datalen, bsend);
}
DWORD  CMainGdiDlg::DebugMessage(byte* data, int datalen, bool bsend)
{
	CString str = _T("PCB>> ");
	if(bsend==false)
		str = _T("PCB<< ");
	str += HCTypeChanger::byteToHexbyteValue(data, datalen);
	DebugDlg->Write(str.GetBuffer(0));
	return 0;
}