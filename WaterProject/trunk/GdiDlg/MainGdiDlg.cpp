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
//충전 FLOW 공유 데이터
ChargePurchaseShareData ChargeShare;
//관리자 데이터 공용
ManagerShareData ManagerShare;
//
CString PWViewString = _T("********");
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL),
m_memDC(NULL),
//pImgFactory(NULL),
watercmdcondition(CWaterCmdFormat::watercmd_normal),
watercheckcondition(CWaterCmdFormat::watercheck_allcomplete),
bWaterManuSet(FALSE),
dwWaterManuSetTime(0),
SerialCheckTime(0)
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
	// Hide the task bar
// 	CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
// 	if(pTaskBar && ::IsWindow(pTaskBar))
// 	{
// 		pTaskBar.ShowWindow(SW_SHOW);
// 	}
	if(dlgWater.IsEmpty()==FALSE)
	{
		POSITION pos = dlgWater.GetStartPosition();
		while (pos)
		{
			MyDlgPair dlgpair = NULL;
			dlgpair = dlgWater.GetNext(pos);
			if(dlgpair->m_value)
			{
				dlgpair->m_value->DlgDestory();
			}
		}
		//리스트에서 모두 삭제
		dlgWater.RemoveAll();
	}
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
	//디버그 생성
// 	CDebugDlg::WriteDebug(_T("debug start"));
// 	CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
// 	if(pTaskBar && ::IsWindow(pTaskBar))
// 	{
// 		pTaskBar.ShowWindow(SW_HIDE);
// 	}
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

	BOOL b = cardTtrl.initAQdeviceCmd(hWnd, _T("DualDlleMbedded.dll"));
	b = cardTtrl.NFCAtypeConnect(this, AtypEventMessageCall, MtypEventMessageCall, DisConnectEventMessageCall);
	if(b==FALSE)
	{
		MessageBox(hWnd, _T("NFC Card Error"), _T("MainGdiDlg"), MB_OK);
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(hWnd, WM_COMMAND, wparam, 0);
		return;
	}

	//정수기 PCB
	//
	if(WaterCtrl.initWaterCtrl(this, WaterEventFunc, DebugFunc)!=CWaterCmdFormat::Any_Ok)
	{
		MessageBox(hWnd, _T("Water PCB"), _T("MainGdiDlg"), MB_OK);
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(hWnd, WM_COMMAND, wparam, 0);
		return;
	}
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
	//추가
	//flushing
	waterflushingdlg.Create(hWnd);
	dlgWater[dlgwaterflushing]=&waterflushingdlg;
	//충전취소 카드 접속 
	//charge cancel 카드 detect
	chargecancelcarddetectdlg.Create(hWnd);
	dlgWater[dlgchargecancelcarddetect]=&chargecancelcarddetectdlg;

	//	Manager mode
	//관리자 세팅 id 입력창
	managermaindlg.Create(hWnd);
	dlgWater[dlgmanagermain]=&managermaindlg;
	//id 바꾸기
	manageridchangedlg.Create(hWnd);
	dlgWater[dlgmanageridchange]=&manageridchangedlg;
	// id,  business code 설정 선택 화면
	managersettingselectdlg.Create(hWnd);
	dlgWater[dlgmanagersettingselect]=&managersettingselectdlg;
	// business code 입력
	managerbusinesscodechangedlg.Create(hWnd);
	dlgWater[dlgmanagerbusinesscodechange]=&managerbusinesscodechangedlg;

	//
	dlgWater[dlgmanuselect]->Show(SW_SHOW);
	ActiveDlg = dlgmanuselect;
	//에러창
	dlgError = new CErrorPopDlg();
	//충전 에러창
	dlgChargeError = new CChargeErrorPopDlg();
	//충전 전체 취소 확인 창
	chargeallcancel = new CAllCancelInquireDlg();
	//메인 작업 스래드 생성
	ThreadMakeObject();

	//카드 detect 시 flow가 충전이나 판매나 아니면 아무것도 아니냐 판단
	CardShare.flowflage = CWaterCmdFormat::flowflage_water;

	//카드 접촉을 왜 했는지 판단하는 flage
	CardShare.detectflage=CWaterCmdFormat::carddetectflage_none;
	CardShare.detectflagebackup=CWaterCmdFormat::carddetectflage_none;
	//시리얼 통신 체크
	SerialCheckTime = GetTickCount();
	//
	oletime = COleDateTime::GetCurrentTime();
	//처음 시점의 시간
	flushingtimehour = (oletime.GetHour()+1)%24;
	flushingtimeminute = oletime.GetMinute();
	//CDebugDlg::WriteDebug(_T("file make"));
	//디버그 상태를 파일로 생성

	//카드거래 로그파일 초기화
	if(logfile.initLogFile()==FALSE)
	{
		MessageBox(hWnd, _T("LogFile Error"), _T("MainGdiDlg"), MB_OK);
		WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
		PostMessage(hWnd, WM_COMMAND, wparam, 0);
		return;
	}

	//관리자모드 ini파일 로딩
	CWinceIni::GetPrivateProfileString(_T("MANAGER"), _T("ID"), ManagerShare.Managerid, _T("\\NandFlash\\Water\\managerinfo.ini"));
	CWinceIni::GetPrivateProfileString(_T("MANAGER"), _T("BUSINESSCODE"), ManagerShare.Businesscode, _T("\\NandFlash\\Water\\managerinfo.ini"));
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
		CBitmap pOldBitmap;
		//pMemDC -> SetBkColor(RGB(255,0,0));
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
//| 급수FLOW 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
static int looptemp = 0;
static int loopchargetemp = 0;
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
	BOOL b=TRUE;
	switch(nID)
	{
	case IDC_MANUSELECTDLGBTN_POINTFINDTHIS:
	case IDC_MANUSELECTDLGBTN_BUYTHIS:
	case IDC_MANUSELECTDLGBTN_POINTCHARGE:
		{
			if(ManagerShare.Managerid.GetLength()==0 || ManagerShare.Businesscode.GetLength()==0)
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgmanagersettingselect;
				dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
				return b;
			}
		}
	}
	switch(nID)
	{
	case IDC_TESTID_REGULARFLUSHING:
		{
			//flushing command
			//CDebugDlg::WriteDebug(_T("regular flushing command start"));
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_regularflushing)!=CWaterCmdFormat::watercmd_regularflushing)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_regularflushing;
		}break;
	case IDC_TESTID_AUTODRAIN200:
		{
			//flushing command
			//CDebugDlg::WriteDebug(_T("drain 2:00 command start"));
			
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_autodrain200)!=CWaterCmdFormat::watercmd_autodrain200)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_autodrain200;
		}break;
	case IDC_TESTID_AUTODRAIN240:
		{
			//flushing command
			//CDebugDlg::WriteDebug(_T("drain 2:40 command start"));
			
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_autodrain240)!=CWaterCmdFormat::watercmd_autodrain240)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_autodrain240;
		}break;
	case IDC_CLOSE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ShowWindow(hWnd, SW_SHOW);
		}break;
	case IDC_CARDDETECTDLGBTN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETCARDDETECTDLGBTN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterquantityselect;
			dlgWater[dlgwaterquantityselect]->Show(SW_SHOW);
		}break;
	case IDC_CONTAINERSETDLGBTN_GETWATERBUTTON:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgwaterout;
			dlgWater[dlgwaterout]->Show(SW_SHOW);
			Sleep(0);
			//sell command
			//CDebugDlg::WriteDebug(_T("water sell command start"));
			if(WaterCtrl.CommandSend(CardShare.waterquantityselect)!=CardShare.waterquantityselect)
			{
			}
			watercmdcondition=CardShare.waterquantityselect;
		}break;
	case IDC_MANUSELECTDLGBTN_POINTFINDTHIS:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_waterpurchasepointcheck;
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
// 			dlgWater[ActiveDlg]->Show(SW_HIDE);
// 			ActiveDlg = dlgmanuselect;
// 			dlgWater[dlgmanuselect]->Show(SW_SHOW);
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
			ActiveDlg = dlgcontainersetcarddetect;
			dlgWater[dlgcontainersetcarddetect]->Show(SW_SHOW);
			//메인 메뉴 복귀 취소
			bWaterManuSet=FALSE;
			//물 재 판매를 위한 백업값 설정
			CardShare.detectflage=CardShare.detectflagebackup;
		}break;
	case IDC_WATERQUANTITYSELECTDLGBTN_WATER250MLBUY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_water250mlbuy;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainersetcarddetect;
			dlgWater[dlgcontainersetcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_WATERQUANTITYSELECTDLGBTN_WATER500MLBUY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_water500mlbuy;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcontainersetcarddetect;
			dlgWater[dlgcontainersetcarddetect]->Show(SW_SHOW);
		}break;
	default:
		{
			b=FALSE;
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Charge FLOW 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ChargeButtonClickedMessage(UINT uNotifyCode, int nID)
{
	_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
	BOOL b=TRUE;
	switch(nID)
	{
	case IDC_ZBTN_CHARGESELECTMANU_POINTIDENTITY:
		{
			//카드 접촉을 왜 했는지 판단하는 flage
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_pointcheckcarddetect;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointcheckcarddetect;
			dlgWater[dlgpointcheckcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGESELECTMANU_CARDCHARGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgpointpurchaseidentity;
			dlgWater[dlgpointpurchaseidentity]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGESELECTMANU_TOP:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_POINTCHECKCARDCHARGE_TOP:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargeselectmenu;
			dlgWater[dlgchargeselectmenu]->Show(SW_SHOW);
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
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_cancelpointidentity;
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargecancelcarddetect;
			dlgWater[dlgchargecancelcarddetect]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CANCELPOINTIDENTITY_TOP:
		{
			chargeallcancel->DoModal(hWnd);
		}break;
	case IDC_ZBTN_CHARGEIDENTITYCARDDETECT_BACKGO_02:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgchargepurchasepoint;
			dlgWater[dlgchargepurchasepoint]->Show(SW_SHOW);
		}break;
	case IDC_ZBTN_CHARGECANCELCARDDETECT_BACKGO_02:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgcancelpointidentity;
			dlgWater[dlgcancelpointidentity]->Show(SW_SHOW);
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
			CardShare.detectflage=CWaterCmdFormat::carddetectflage_chargepurchasepoint;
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
	default:
		{
			b=FALSE;
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//| Charge FLOW 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ManagerModeButtonClickedMessage(UINT uNotifyCode, int nID)
{
	_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
	BOOL b = TRUE;
	switch(nID)
	{
	case IDC_MANAGERMODE_ACTIVE:
		{
			if(ManagerShare.Managerid.GetLength()==0 || ManagerShare.Businesscode.GetLength()==0)
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgmanagersettingselect;
				dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
			}
			else
			{
				dlgWater[ActiveDlg]->Show(SW_HIDE);
				ActiveDlg = dlgmanagermain;
				dlgWater[dlgmanagermain]->Show(SW_SHOW);
			}
		}break;
	case IDC_MBTN_MANAGERMAIN_OK:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagersettingselect;
			dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERMAIN_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERSETTINGSELECT_IDCHANGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanageridchange;
			dlgWater[dlgmanageridchange]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERSETTINGSELECT_BUSINESSCODECHANGE:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagerbusinesscodechange;
			dlgWater[dlgmanagerbusinesscodechange]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERSETTINGSELECT_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERIDCHANGE_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagersettingselect;
			dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERIDCHANGE_OK:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagersettingselect;
			dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERBUSINESSCODECHANGE_BACKGO:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagersettingselect;
			dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
		}break;
	case IDC_MBTN_MANAGERBUSINESSCODECHANGE_OK:
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanagersettingselect;
			dlgWater[dlgmanagersettingselect]->Show(SW_SHOW);
		}break;
	default:
		{
			b=FALSE;
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::WaterErrorPopMessage(UINT uNotifyCode, WPARAM wParam)
{
	BOOL b=TRUE;
	if(dlgError)
		dlgError->init((CErrorPopDlg::ErrorImageListSet)wParam,hWnd);
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::DlgActiveMessage(UINT uNotifyCode, WPARAM wParam)
{
	BOOL b=TRUE;
	switch (uNotifyCode)
	{
	case WM_DLGACTIVEMSG:
		{
			//다음단계의 창으로
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg =(DlgKind) wParam;
			dlgWater[ActiveDlg]->Show(SW_SHOW);
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ChargeErrorPopMessage(UINT uNotifyCode, WPARAM wParam)
{
	BOOL b=TRUE;
	if(dlgChargeError)
		dlgChargeError->init((CChargeErrorPopDlg::ChargeErrorImageListSet)wParam,hWnd);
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
	if(dlgWater.IsEmpty())
		return ;
	if(dlgWater[ActiveDlg])
		dlgWater[ActiveDlg]->DrawAnimation();
	//충전에서 판매로 복귀 5초 후
// 	if(ActiveDlg==dlgchargeselectmenu)
// 	{
// 		DWORD dwTime = GetTickCount();
// 		if(dwTime < 5000 || dlgWater[ActiveDlg]->GetCreateTime()+5000 < dwTime)
// 		{
// 			dlgWater[ActiveDlg]->Show(SW_HIDE);
// 			ActiveDlg = dlgmanuselect;
// 			dlgWater[dlgmanuselect]->Show(SW_SHOW);
// 		}
// 	}
	if(ActiveDlg==dlgcontainerset)
	{
		DWORD dwTime = GetTickCount();
		if(dwTime < dlgWater[ActiveDlg]->GetCreateTime() ||
			dlgWater[ActiveDlg]->GetCreateTime()+180000 < dwTime)
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
		}
	}
	if(dlgError)
	{
		dlgError->destorytime();
	}
	if(dlgChargeError)
	{
		dlgChargeError->destorytime();
	}
	if(bWaterManuSet)
	{
		if(dwWaterManuSetTime<GetTickCount())
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
			bWaterManuSet=FALSE;
		}
	}
	if(CardShare.flowflage!=CWaterCmdFormat::flowflage_charge)
	{
		DWORD dwTime = GetTickCount();
		if(dwTime < 6000 || SerialCheckTime+60000 < dwTime)
		{
			dlgWater[ActiveDlg]->Show(SW_HIDE);
			ActiveDlg = dlgmanuselect;
			dlgWater[dlgmanuselect]->Show(SW_SHOW);
			//버튼 사용 못하게
			manuselectdlg.StaticImageChange(0, FALSE, FALSE);
			SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::notusing, NULL);
		}
	}
	//시스템 시간 저장
	oletime = COleDateTime::GetCurrentTime();
	if(/*CardShare.flowflage!=CWaterCmdFormat::flowflage_charge && */watercmdcondition==CWaterCmdFormat::watercmd_normal)
	{
		//2  시 정시 drain
		if((oletime.GetHour()==2)&&(oletime.GetMinute()==00))
		{

			//2시 drain command
			//CDebugDlg::WriteDebug(_T("auto drain 200 command start"));
			
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_autodrain200)!=CWaterCmdFormat::watercmd_autodrain200)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_autodrain200;
		}
		else if((oletime.GetHour()==2)&&(oletime.GetMinute()==40))
		{

			//2시 40분 drain command
			//CDebugDlg::WriteDebug(_T("auto drain 240 command start"));
			
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_autodrain240)!=CWaterCmdFormat::watercmd_autodrain240)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_autodrain240;
		}
		//1시간 마다 flushing
		else if((oletime.GetHour()==flushingtimehour)&&(oletime.GetMinute()==flushingtimeminute))
		{

			//flushing command
			//CDebugDlg::WriteDebug(_T("regular flushing command start"));
			
			if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_regularflushing)!=CWaterCmdFormat::watercmd_regularflushing)
			{
			}
			watercmdcondition=CWaterCmdFormat::watercmd_regularflushing;
		}
	}
}
DWORD WINAPI CMainGdiDlg::AtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->AtypEventMessage(eventdata, eventdatalen);
}
DWORD CMainGdiDlg::AtypEventMessage(byte* eventdata, int eventdatalen)
{
	//CDebugDlg::WriteDebug(_T("a type"));
	return 0;
}
DWORD WINAPI CMainGdiDlg::MtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->MtypEventMessage(eventdata, eventdatalen);
}
DWORD CMainGdiDlg::MtypEventMessage(byte* eventdata, int eventdatalen)
{
	if(ActiveDlg!=dlgcontainersetcarddetect&&ActiveDlg!=dlgcarddetect&&ActiveDlg!= dlgpointcheckcarddetect
		&& ActiveDlg!=dlgchargeidentitycarddetect && ActiveDlg!=dlgchargecancelcarddetect)
	{
		_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\error.wav")); return 0;
	}
	//에러창
	if(dlgError->isdestory()==FALSE || dlgChargeError->isdestory()==FALSE)
	{
		return 0;
	}
	int senddatalen=0;
	BYTE senddata[BUFFSIZE_1024];
	//CDebugDlg::WriteDebug(_T("Mifare type"));
	senddata[0]=0x31;
	senddata[1]=0x32;
	senddata[2]=0x33;
	senddata[3]=0x34;
	senddata[4]=0x00;
	senddata[5]=0x00;
	NFCErrorCode err = cardTtrl.DEA_Authkey(senddata, 4);
	if(err == DE_OK)
	{
		//CDebugDlg::WriteDebug(_T("Mifare type key AUTH"));
		int outdatalen;
		BYTE outdata[BUFFSIZE_1024];
		CString str;
		//CDebugDlg::WriteDebug(_T("print Card data"));
		_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\card.wav"));
		for(int i = 0; i < 3; i++)
		{
			str=_T("");
			outdatalen=0;
			err = cardTtrl.DEA_Read(4+i, &outdatalen, outdata);
			if(err == DE_OK)
			{
				memcpy(&CardShare.cardlowedata[(CWaterCmdFormat::CardDataKind)i][0], &outdata[1], MAXLEN_CARDBLOCK);
// 				str.Format(_T("blockno:%d, data:%s"), 4+i, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[(CWaterCmdFormat::CardDataKind)i], MAXLEN_CARDBLOCK));
// 				//CDebugDlg::WriteDebug(str.GetBuffer(0));

				switch ((CWaterCmdFormat::CardDataKind)i)
				{
				case CWaterCmdFormat::carddata_serial:
					{
						CardShare.cardserialnumber=HCTypeChanger::byteTostringValueback(&outdata[1], MAXLEN_CARDBLOCK);
						CString serialcompare = CardShare.cardserialnumber.Left(ManagerShare.Businesscode.GetLength());
						if(serialcompare.Compare(ManagerShare.Businesscode)!=0)
						{
							//카드 Reader 이상 상태
							SendMessage(hWnd, WM_CHARGEERRORPOP, CChargeErrorPopDlg::blackcard, NULL);
							return 0;
						}
					}break;
				case CWaterCmdFormat::carddata_point:
					{
						CardShare.cardpoint=HCTypeChanger::byteTostringValueback(&outdata[1], MAXLEN_DATALEN);
						CardShare.usecount=HCTypeChanger::byteTostringValueback(&outdata[9], MAXLEN_DATALEN);
					}break;
				case CWaterCmdFormat::carddata_date:
					{
						CardShare.expiredate=HCTypeChanger::byteTostringValueback(&outdata[1], MAXLEN_DATALEN);
						CardShare.beforedate=HCTypeChanger::byteTostringValueback(&outdata[9], MAXLEN_DATALEN);
					}break;
				}
			}
			else
			{
				//카드 Reader 이상 상태
				SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::agianandinquiry, NULL);
				return 0;
			}
		}
		//카드가 접촉 상태에서 어떤 상태에서 카드가 접촉했는지 판단하기 위한 루틴
		switch (CardShare.detectflage)
		{
		case CWaterCmdFormat::carddetectflage_none:
			{

			}break;
		case CWaterCmdFormat::carddetectflage_pointcheckcarddetect:
			{
				//============================================
				// 날짜 시간 얻기 date block
				//=============================================
				char tempmakechar[MAX_PATH];
				memset(&tempmakechar[0], 0, MAX_PATH);
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
				//오늘날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][8], tempmakechar, MAXLEN_DATALEN);
				CString nowdate=tempmakechar;
				//CDebugDlg::WriteDebug(nowdate.GetBuffer(0));


				//유효 기간 체크
				LONG64 long64expiredate;
				LONG64 long64nowdate;
				HCTypeChanger::stringtolong64(CardShare.expiredate, long64expiredate);
				HCTypeChanger::stringtolong64(nowdate, long64nowdate);

				LONG64 long64cardpoint;
				HCTypeChanger::stringtolong64(CardShare.cardpoint, long64cardpoint);
				if(long64expiredate<long64nowdate && long64cardpoint!=0)
				{
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::expirationcard, NULL);
					break;
				}

				//유효기간 갱신
				memset(&tempmakechar[0], 0, MAX_PATH);
				//충전 시 유효날자 1년 연장
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear()+1,oletime.GetMonth(), oletime.GetDay());
				//유효 날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], tempmakechar, MAXLEN_DATALEN);
				NFCErrorCode rwerr;
				//유효날자, 오늘날자 write
				rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_date, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_date]);

				//날자 block
				rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_date, &outdatalen, outdata);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], &outdata[1], MAXLEN_CARDBLOCK);

// 				dlgWater[ActiveDlg]->Show(SW_HIDE);
// 				ActiveDlg = dlgpointcheckcardcharge;
// 				dlgWater[dlgpointcheckcardcharge]->Show(SW_SHOW);
				SendMessage(hWnd, WM_DLGACTIVEMSG, dlgpointcheckcardcharge, NULL);
			}break;
		case CWaterCmdFormat::carddetectflage_chargepurchasepoint:
			{
				//============================================
				// 날짜 시간 얻기 date block
				//=============================================
				char tempmakechar[MAX_PATH];
				//
				memset(&tempmakechar[0], 0, MAX_PATH);
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
				//오늘날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][8], tempmakechar, MAXLEN_DATALEN);

				CString nowdate=tempmakechar;
				//CDebugDlg::WriteDebug(nowdate.GetBuffer(0));

				//유효기간 체크
				LONG64 long64expiredate;
				LONG64 long64nowdate;
				HCTypeChanger::stringtolong64(CardShare.expiredate, long64expiredate);
				HCTypeChanger::stringtolong64(nowdate, long64nowdate);
				if(long64expiredate<long64nowdate)
				{
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::expirationcard, NULL);
					break;
				}

				//유효기간 갱신
				memset(&tempmakechar[0], 0, MAX_PATH);
				//충전 시 유효날자 1년 연장
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear()+1,oletime.GetMonth(), oletime.GetDay());
				//유효 날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], tempmakechar, MAXLEN_DATALEN);
				//============================================
				// point block
				//=============================================
				LONG64 long64cardpoint;
				LONG64 long64PurchasePoint;
				LONG64 long64TotalPoint;
				//충전하기 전에 Card point backup
				ChargeShare.BeforePoint=CardShare.cardpoint;
				//카드 point 형변환 string -> long64
				HCTypeChanger::stringtolong64(CardShare.cardpoint, long64cardpoint);
				//구매 point 형변환 string -> long64
				HCTypeChanger::stringtolong64(ChargeShare.PurchasePoint, long64PurchasePoint);

				//포인트 함계 write
				memset(&tempmakechar[0], 0, MAX_PATH);
				//total point
				long64TotalPoint=long64cardpoint+long64PurchasePoint;
				if(long64TotalPoint>50000)
				{
					SendMessage(hWnd, WM_CHARGEERRORPOP, CChargeErrorPopDlg::overflowpoint, NULL);
					break;
				}
				sprintf_s(tempmakechar, MAX_PATH, "%08d", long64TotalPoint);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempmakechar, MAXLEN_DATALEN);
				//공유 데이터에 함계 포인트 저장
				ChargeShare.TotalPoint.Format(_T("%d"),long64TotalPoint);

				//count 증가
				LONG64 long64usecount;
				HCTypeChanger::stringtolong64(CardShare.usecount, long64usecount);
				//Max 99999
				if(++long64usecount==99999)
				{
					long64usecount=1;
				}
				memset(&tempmakechar[0], 0, MAX_PATH);
				sprintf_s(tempmakechar, MAX_PATH, "%08d", long64usecount);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], tempmakechar, MAXLEN_DATALEN);

				//데이터 Write
				NFCErrorCode rwerr;
				//point count block write
				rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
				if(rwerr!=DE_OK)
				{
					break;
				}
				//유효날자, 오늘날자 write
				rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_date, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_date]);

				//point block read 다시 저정
				rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
				if(rwerr==DE_OK)
				{
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], &outdata[1], MAXLEN_CARDBLOCK);
					//카드 point, count
					CardShare.cardpoint=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], MAXLEN_DATALEN);
					CardShare.usecount=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], MAXLEN_DATALEN);
				}
				//날자 block
				rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_date, &outdatalen, outdata);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], &outdata[1], MAXLEN_CARDBLOCK);
				//기간은 CardShare에 업데이트안함 : 로그파일에서 사용하기 위해서

// 				str=_T("");
// 				str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_point], MAXLEN_CARDBLOCK));
// 				//CDebugDlg::WriteDebug(str.GetBuffer(0));
// 				str=_T("");
// 				str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_date, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_date], MAXLEN_CARDBLOCK));
// 				//CDebugDlg::WriteDebug(str.GetBuffer(0));
				//충전한 카드 시리얼번호 충전 롤백을 위한 저장
				ChargeShare.CardSerialNum=CardShare.cardserialnumber;

// 				dlgWater[ActiveDlg]->Show(SW_HIDE);
// 				ActiveDlg = dlgchargetotalpoint;
// 				dlgWater[dlgchargetotalpoint]->Show(SW_SHOW);
				SendMessage(hWnd, WM_DLGACTIVEMSG, dlgchargetotalpoint, NULL);

				//로그파일
				logfile.ChargeLogWrite((int)long64PurchasePoint);
			}break;
		case CWaterCmdFormat::carddetectflage_cancelpointidentity:
			{
				//============================================
				// point block
				//=============================================
				if(ChargeShare.CardSerialNum.Compare(CardShare.cardserialnumber)!=0)
				{
					SendMessage(hWnd, WM_CHARGEERRORPOP, CChargeErrorPopDlg::blackcard, NULL);
					break;
				}
				LONG64 long64beforepoint;
				//카드 point 형변환 string -> long64
				HCTypeChanger::stringtolong64(ChargeShare.BeforePoint, long64beforepoint);

				//충전 전 포인트로 다시 write 데이터 make
				char tempmakechar[MAX_PATH];
				memset(&tempmakechar[0], 0, MAX_PATH);
				sprintf_s(tempmakechar, MAX_PATH, "%08d", long64beforepoint);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempmakechar, MAXLEN_DATALEN);

				//count 증가
				LONG64 long64usecount;
				HCTypeChanger::stringtolong64(CardShare.usecount, long64usecount);
				//Max 99999
				if(++long64usecount==99999)
				{
					long64usecount=1;
				}
				memset(&tempmakechar[0], 0, MAX_PATH);
				sprintf_s(tempmakechar, MAX_PATH, "%08d", long64usecount);
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], tempmakechar, MAXLEN_DATALEN);

				NFCErrorCode rwerr;
				//point count block write
				rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
				if(rwerr!=DE_OK)
				{
					break;
				}

				//point block read 다시 저정
				rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
				if(rwerr==DE_OK)
				{
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], &outdata[1], MAXLEN_CARDBLOCK);
					//카드 point, count
					CardShare.cardpoint=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], MAXLEN_DATALEN);
					CardShare.usecount=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], MAXLEN_DATALEN);
				}
// 				str=_T("");
// 				str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_point], MAXLEN_CARDBLOCK));
// 				//CDebugDlg::WriteDebug(str.GetBuffer(0));

// 				dlgWater[ActiveDlg]->Show(SW_HIDE);
// 				ActiveDlg = dlgchargecancelcomplete;
// 				dlgWater[dlgchargecancelcomplete]->Show(SW_SHOW);
				SendMessage(hWnd, WM_DLGACTIVEMSG, dlgchargecancelcomplete, NULL);

				//로그파일
				LONG64 long64PurchasePoint;
				//구매 point 형변환 string -> long64
				HCTypeChanger::stringtolong64(ChargeShare.PurchasePoint, long64PurchasePoint);
				logfile.ChargeLogWrite((int)long64PurchasePoint, FALSE);
			}break;
		case CWaterCmdFormat::carddetectflage_water250mlbuy:
			{
				//판매 flage 초기화
				sellloop=0;
				sellflushingloop=0;
				LONG64 long64cardpoint;
				HCTypeChanger::stringtolong64(CardShare.cardpoint, long64cardpoint);
				if(long64cardpoint>=100)
				{
					//============================================
					// 날짜 시간 얻기 date block
					//=============================================
					char tempmakechar[MAX_PATH];
					memset(&tempmakechar[0], 0, MAX_PATH);
					sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
					//오늘날짜
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][8], tempmakechar, MAXLEN_DATALEN);
					CString nowdate=tempmakechar;
					//CDebugDlg::WriteDebug(nowdate.GetBuffer(0));
					
					//유효기간 체크
					LONG64 long64expiredate;
					LONG64 long64nowdate;
					HCTypeChanger::stringtolong64(CardShare.expiredate, long64expiredate);
					HCTypeChanger::stringtolong64(nowdate, long64nowdate);
					if(long64expiredate<long64nowdate)
					{
						SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::expirationcard, NULL);
						break;
					}

					//유효기간 갱신
					memset(&tempmakechar[0], 0, MAX_PATH);
					//충전 시 유효날자 1년 연장
					sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear()+1,oletime.GetMonth(), oletime.GetDay());
					//유효 날짜
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], tempmakechar, MAXLEN_DATALEN);
					//============================================
					// point block
					//=============================================
					//포인트 카운드 write 데이터 make
					memset(&tempmakechar[0], 0, MAX_PATH);
					//100포인트 차감
					long64cardpoint-=100;
					sprintf_s(tempmakechar, MAX_PATH, "%08d", long64cardpoint);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempmakechar, MAXLEN_DATALEN);
					//count 증가
					LONG64 long64usecount;
					HCTypeChanger::stringtolong64(CardShare.usecount, long64usecount);
					//Max 99999
					if(++long64usecount==99999)
					{
						long64usecount=1;
					}
					memset(&tempmakechar[0], 0, MAX_PATH);
					sprintf_s(tempmakechar, MAX_PATH, "%08d", long64usecount);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], tempmakechar, MAXLEN_DATALEN);

					NFCErrorCode rwerr;
					//point count block write
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
					if(rwerr!=DE_OK)
					{
						break;
					}
					//유효날자, 오늘날자 write
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_date, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_date]);

					//point block read 다시 저정
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
					if(rwerr==DE_OK)
					{
						memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], &outdata[1], MAXLEN_CARDBLOCK);
						//카드 point, count
						CardShare.cardpoint=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], 8);
						CardShare.usecount=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], 8);
					}
					//날자 block
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_date, &outdatalen, outdata);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], &outdata[1], MAXLEN_CARDBLOCK);

// 					str=_T("");
// 					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_point], MAXLEN_CARDBLOCK));
// 					//CDebugDlg::WriteDebug(str.GetBuffer(0));
// 					str=_T("");
// 					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_date, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_date], MAXLEN_CARDBLOCK));
// 					//CDebugDlg::WriteDebug(str.GetBuffer(0));

					//다음단계의 창으로
					// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
					// 					ActiveDlg = dlgwaterflushing;
					// 					dlgWater[dlgwaterflushing]->Show(SW_SHOW);
					SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwaterflushing, NULL);
					//flushing command
					//CDebugDlg::WriteDebug(_T("water flushing command start"));
										
					if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_sellflushing)!=CWaterCmdFormat::watercmd_sellflushing)
					{
					}
					watercmdcondition=CWaterCmdFormat::watercmd_sellflushing;
					//물선택 창
					CardShare.waterquantityselect=CWaterCmdFormat::watercmd_sell250mlon;
					//로그 파일
					logfile.WaterSaleLogWrite(100);
				} 
				else
				{
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::cardpointshortage, NULL);
				}

			}break;
		case CWaterCmdFormat::carddetectflage_water500mlbuy:
			{
				//판매 flage 초기화
				sellloop=0;
				sellflushingloop=0;
				LONG64 long64cardpoint;
				HCTypeChanger::stringtolong64(CardShare.cardpoint, long64cardpoint);
				if(long64cardpoint>=150)
				{
					//============================================
					// 날짜 시간 얻기 date block
					//=============================================
					char tempmakechar[MAX_PATH];
					sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
					//오늘날짜
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][8], tempmakechar, MAXLEN_DATALEN);
					CString nowdate=tempmakechar;
					//CDebugDlg::WriteDebug(nowdate.GetBuffer(0));

					
					//유효 기간 체크
					LONG64 long64expiredate;
					LONG64 long64nowdate;
					HCTypeChanger::stringtolong64(CardShare.expiredate, long64expiredate);
					HCTypeChanger::stringtolong64(nowdate, long64nowdate);
					if(long64expiredate<long64nowdate)
					{
						SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::expirationcard, NULL);
						break;
					}

					//유효기간 갱신
					memset(&tempmakechar[0], 0, MAX_PATH);
					//충전 시 유효날자 1년 연장
					sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear()+1,oletime.GetMonth(), oletime.GetDay());
					//유효 날짜
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], tempmakechar, MAXLEN_DATALEN);
					//============================================
					// point block
					//=============================================
					//포인트 카운드 write 데이터 make
					memset(&tempmakechar[0], 0, MAX_PATH);
					//500포인트 차감
					long64cardpoint-=150;
					sprintf_s(tempmakechar, MAX_PATH, "%08d", long64cardpoint);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], tempmakechar, MAXLEN_DATALEN);
					//count 증가
					LONG64 long64usecount;
					HCTypeChanger::stringtolong64(CardShare.usecount, long64usecount);
					//Max 99999
					if(++long64usecount==99999)
					{
						long64usecount=1;
					}
					memset(&tempmakechar[0], 0, MAX_PATH);
					sprintf_s(tempmakechar, MAX_PATH, "%08d", long64usecount);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], tempmakechar, MAXLEN_DATALEN);

					NFCErrorCode rwerr;
					//point count block write
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_point, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_point]);
					if(rwerr!=DE_OK)
					{
						break;
					}
					//유효날자, 오늘날자 write
					rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_date, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_date]);

					//point block read 다시 저정
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_point, &outdatalen, outdata);
					if(rwerr==DE_OK)
					{
						memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], &outdata[1], MAXLEN_CARDBLOCK);
						//카드 point, count
						CardShare.cardpoint=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][0], MAXLEN_DATALEN);
						CardShare.usecount=HCTypeChanger::byteTostringValueback(&CardShare.cardlowedata[CWaterCmdFormat::carddata_point][8], MAXLEN_DATALEN);
					}
					//날자 block
					rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_date, &outdatalen, outdata);
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], &outdata[1], MAXLEN_CARDBLOCK);

// 					str=_T("");
// 					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_point, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_point], MAXLEN_CARDBLOCK));
// 					//CDebugDlg::WriteDebug(str.GetBuffer(0));
// 					str=_T("");
// 					str.Format(_T("blockno:%d, data:%s"), 4+CWaterCmdFormat::carddata_date, HCTypeChanger::byteToHexbyteValue(CardShare.cardlowedata[CWaterCmdFormat::carddata_date], MAXLEN_CARDBLOCK));
// 					//CDebugDlg::WriteDebug(str.GetBuffer(0));

					//다음 단계 UI 
					// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
					// 					ActiveDlg = dlgwaterflushing;
					// 					dlgWater[dlgwaterflushing]->Show(SW_SHOW);
					SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwaterflushing, NULL);

					//flushing command
					//CDebugDlg::WriteDebug(_T("water flushing command start"));
					
					if(WaterCtrl.CommandSend(CWaterCmdFormat::watercmd_sellflushing)!=CWaterCmdFormat::watercmd_sellflushing)
					{
					}
					watercmdcondition=CWaterCmdFormat::watercmd_sellflushing;
					//물선택 창
					CardShare.waterquantityselect=CWaterCmdFormat::watercmd_sell500mlon;
					//로그 파일
					logfile.WaterSaleLogWrite(150);
				}
				else
				{
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::cardpointshortage, NULL);
				}
				
			}break;
		case CWaterCmdFormat::carddetectflage_waterpurchasepointcheck:
			{
				//============================================
				// 날짜 시간 얻기 date block
				//=============================================
				char tempmakechar[MAX_PATH];
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear(),oletime.GetMonth(), oletime.GetDay());
				//오늘날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][8], tempmakechar, MAXLEN_DATALEN);
				CString nowdate=tempmakechar;
				//CDebugDlg::WriteDebug(nowdate.GetBuffer(0));


				//유효 기간 체크
				LONG64 long64expiredate;
				LONG64 long64nowdate;
				HCTypeChanger::stringtolong64(CardShare.expiredate, long64expiredate);
				HCTypeChanger::stringtolong64(nowdate, long64nowdate);

				LONG64 long64cardpoint;
				HCTypeChanger::stringtolong64(CardShare.cardpoint, long64cardpoint);
				if(long64expiredate<long64nowdate && long64cardpoint!=0)
				{
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::expirationcard, NULL);
					break;
				}

				//유효기간 갱신
				memset(&tempmakechar[0], 0, MAX_PATH);
				//충전 시 유효날자 1년 연장
				sprintf_s(tempmakechar, MAX_PATH, "%04d%02d%02d", oletime.GetYear()+1,oletime.GetMonth(), oletime.GetDay());
				//유효 날짜
				memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], tempmakechar, MAXLEN_DATALEN);
				NFCErrorCode rwerr;
				//유효날자, 오늘날자 write
				rwerr = cardTtrl.DEA_Write(4+CWaterCmdFormat::carddata_date, MAXLEN_CARDBLOCK, CardShare.cardlowedata[CWaterCmdFormat::carddata_date]);

				//날자 block
				rwerr = cardTtrl.DEA_Read(4+CWaterCmdFormat::carddata_date, &outdatalen, outdata);
				if(rwerr!=DE_OK)
					memcpy(&CardShare.cardlowedata[CWaterCmdFormat::carddata_date][0], &outdata[1], MAXLEN_CARDBLOCK);

// 				dlgWater[ActiveDlg]->Show(SW_HIDE);
// 				ActiveDlg = dlgpointidentify;
// 				dlgWater[dlgpointidentify]->Show(SW_SHOW);
				SendMessage(hWnd, WM_DLGACTIVEMSG, dlgpointidentify, NULL);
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
	//CDebugDlg::WriteDebug(_T("Card DisConnect"));
	return 0;
}
DWORD WINAPI CMainGdiDlg::WaterEventFunc(LPVOID lpThreadParameter, byte check)
{
	CMainGdiDlg* mdlg = (CMainGdiDlg*)lpThreadParameter;
	return mdlg->WaterEventMessage(check);
}
DWORD  CMainGdiDlg::WaterEventMessage(byte check)
{
	if(CardShare.flowflage==CWaterCmdFormat::flowflage_charge)
	{
		Sleep(1);
		return 0;
	}
	//시리얼 통신 체크
	SerialCheckTime = GetTickCount();
	switch (watercmdcondition)
	{
	case CWaterCmdFormat::watercmd_normal:
		{
			if((check==CWaterCmdFormat::watercheck_allcomplete))
			{
				//CDebugDlg::WriteDebug(_T("water selling complete"));
				watercheckcondition=CWaterCmdFormat::watercheck_allcomplete;
				if(ActiveDlg == dlgmanuselect)
				{
					//제조중 표시 끄기
					manuselectdlg.StaticImageChange(0);
				}
			}
			else
			{
				if(check&CWaterCmdFormat::watercheck_susosucooling)
				{
					//CDebugDlg::WriteDebug(_T("susosu cooling!!"));
					watercheckcondition=CWaterCmdFormat::watercheck_susosucooling;
					//창이 띠워져 있지 않으면 창을 띠운다
					SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::watercolding, NULL);
					if(ActiveDlg == dlgmanuselect)
					{
						//제조중 표시
						manuselectdlg.StaticImageChange(1, FALSE, FALSE);
					}
				}
				else if(check&CWaterCmdFormat::watercheck_susomaking)
				{
					//CDebugDlg::WriteDebug(_T("susosu making!!"));
					watercheckcondition=CWaterCmdFormat::watercheck_susomaking;
					if(ActiveDlg == dlgmanuselect)
					{
						//제조중 표시
						manuselectdlg.StaticImageChange(1, FALSE);
					}
				}
				else if(check&CWaterCmdFormat::watercheck_sensererror)
				{
					//CDebugDlg::WriteDebug(_T("senser error!!"));
					watercheckcondition=CWaterCmdFormat::watercheck_sensererror;
				}
				else if(check&CWaterCmdFormat::watercheck_sellstop)
				{
					//CDebugDlg::WriteDebug(_T("ready sellstop"));
					watercheckcondition=CWaterCmdFormat::watercheck_sellstop;
				}
				if(check&CWaterCmdFormat::watercheck_autodrain)
				{
					watercmdcondition=CWaterCmdFormat::watercmd_autodrain200;
				}
				if(check&CWaterCmdFormat::watercheck_regularflushing)
				{
					watercmdcondition=CWaterCmdFormat::watercmd_regularflushing;
				}
				if(check&CWaterCmdFormat::watercheck_waterselling)
				{
					watercmdcondition=CWaterCmdFormat::watercmd_sell250mlon;
// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
// 					ActiveDlg = dlgwaterout;
// 					dlgWater[dlgwaterout]->Show(SW_SHOW);
					if(ActiveDlg!=dlgwaterout)
						SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwaterout, NULL);
				}
				if(check&CWaterCmdFormat::watercheck_sellflushing)
				{
					watercmdcondition=CWaterCmdFormat::watercmd_sellflushing;
// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
// 					ActiveDlg = dlgwaterflushing;
// 					dlgWater[dlgwaterflushing]->Show(SW_SHOW);
					if(ActiveDlg!=dlgwaterflushing)
						SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwaterflushing, NULL);

				}
			}
		}break;
	case CWaterCmdFormat::watercmd_sell500mlon:
	case CWaterCmdFormat::watercmd_sell250mlon:
		{
			if(check&CWaterCmdFormat::watercheck_waterselling)
			{
				//CDebugDlg::WriteDebug(_T("susosu selling....!!"));
				watercheckcondition=CWaterCmdFormat::watercheck_waterselling;
				if(sellloop<0) sellloop = 0;
				sellloop++;
			}
			else
			{
				if(sellloop >= 2)
				{
					//CDebugDlg::WriteDebug(_T("susosu selling complete!!"));
					watercmdcondition=CWaterCmdFormat::watercmd_normal;
					//다음 단계 UI 
// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
// 					ActiveDlg = dlgwateroutcomplete;
// 					dlgWater[dlgwateroutcomplete]->Show(SW_SHOW);
					SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwateroutcomplete, NULL);
					//메인 메뉴 복귀 타임 설정
					bWaterManuSet=TRUE;
					dwWaterManuSetTime=GetTickCount()+5000;
					//판매 완료 시점의 시간
					flushingtimehour = (oletime.GetHour()+1)%24;
					flushingtimeminute = oletime.GetMinute();
					sellloop = 0;
				}
				else
				{
					sellloop--;
					if(sellloop < -5)
					{
						sellloop = 0;
// 						dlgWater[ActiveDlg]->Show(SW_HIDE);
// 						ActiveDlg = dlgcontainerset;
// 						dlgWater[dlgcontainerset]->Show(SW_SHOW);
						SendMessage(hWnd, WM_DLGACTIVEMSG, dlgcontainerset, NULL);
						watercmdcondition=CardShare.waterquantityselect;
						//CDebugDlg::WriteDebug(_T("sell error"));
					}
				}
			}
		}break;
	case CWaterCmdFormat::watercmd_autodrain200:
	case CWaterCmdFormat::watercmd_autodrain240:
		{
			if(check&CWaterCmdFormat::watercheck_autodrain)
			{
				//CDebugDlg::WriteDebug(_T("autodrain....!!"));
				watercheckcondition=CWaterCmdFormat::watercheck_autodrain;
				//창이 띠워져 있지 않으면 창을 띠운다
				SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::maintenancing, NULL);
			}
			else
			{
				//CDebugDlg::WriteDebug(_T("autodrain complete!!"));
				watercmdcondition=CWaterCmdFormat::watercmd_normal;
				//drain 완료 시점의 시간
				//판매 완료 시점의 시간
				flushingtimehour = (oletime.GetHour()+1)%24;
				flushingtimeminute = oletime.GetMinute();
			}
		}break;
	case CWaterCmdFormat::watercmd_regularflushing:
		{
			if(check&CWaterCmdFormat::watercheck_regularflushing)
			{
				//CDebugDlg::WriteDebug(_T("1 hours regularflushing....!!"));
				watercheckcondition=CWaterCmdFormat::watercheck_regularflushing;
				//창이 띠워져 있지 않으면 창을 띠운다
				SendMessage(hWnd, WM_WATERERRORPOP, CErrorPopDlg::maintenancing, NULL);
			}
			else
			{
				//CDebugDlg::WriteDebug(_T("regularflushing complete!!"));
				watercmdcondition=CWaterCmdFormat::watercmd_normal;
				//reguarflushing 완료 시점의 시간
				//판매 완료 시점의 시간
				flushingtimehour = (oletime.GetHour()+1)%24;
				flushingtimeminute = oletime.GetMinute();
			}
		}break;
	case CWaterCmdFormat::watercmd_sellflushing:
		{
			if(check&CWaterCmdFormat::watercheck_sellflushing)
			{
				//CDebugDlg::WriteDebug(_T("sell before flushing....!!"));
				watercheckcondition=CWaterCmdFormat::watercheck_sellflushing;
				if(sellflushingloop<0) sellflushingloop=0;
				sellflushingloop++;
			}
			else
			{
				if(sellflushingloop >= 1)
				{
					//CDebugDlg::WriteDebug(_T("sell before flushing complete!!"));
					//다음 단계 UI 
// 					dlgWater[ActiveDlg]->Show(SW_HIDE);
// 					ActiveDlg = dlgcontainerset;
// 					dlgWater[dlgcontainerset]->Show(SW_SHOW);
					SendMessage(hWnd, WM_DLGACTIVEMSG, dlgcontainerset, NULL);
					watercmdcondition=CWaterCmdFormat::watercmd_wating;
					sellflushingloop = 0;
				}
				else
				{
					sellflushingloop--;
					if(sellflushingloop < -5)
					{
						//다음 단계 UI 
// 						dlgWater[ActiveDlg]->Show(SW_HIDE);
// 						ActiveDlg = dlgcontainerset;
// 						dlgWater[dlgcontainerset]->Show(SW_SHOW);
						SendMessage(hWnd, WM_DLGACTIVEMSG, dlgcontainerset, NULL);
						watercmdcondition=CWaterCmdFormat::watercmd_wating;
						sellflushingloop = 0;
						//CDebugDlg::WriteDebug(_T("sellflushing error"));
					}
				}
			}
		}break;
	case CWaterCmdFormat::watercmd_wating:
		{
			//CDebugDlg::WriteDebug(_T("watting !!!!"));
			if(check&CWaterCmdFormat::watercheck_sellflushing)
			{
// 				dlgWater[ActiveDlg]->Show(SW_HIDE);
// 				ActiveDlg = dlgwaterflushing;
// 				dlgWater[dlgwaterflushing]->Show(SW_SHOW);
				if(ActiveDlg!=dlgwaterflushing)
					SendMessage(hWnd, WM_DLGACTIVEMSG, dlgwaterflushing, NULL);
				watercmdcondition=CWaterCmdFormat::watercmd_sellflushing;
			}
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
// 	CString str = _T("PCB>> ");
// 	if(bsend==false)
// 		str = _T("PCB<< ");
// 	str += HCTypeChanger::byteToHexbyteValue(data, datalen);
	//CDebugDlg::WriteDebug(str.GetBuffer(0));
	return 0;
}