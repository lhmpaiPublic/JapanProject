
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


interface IImagingFactory;
interface IImage;

class CMainGdiDlg
{
	//정수기 커멘드 상태 저장
	CWaterCmdFormat::WaterCmd watercmdcondition;
	//정수기 상태 체크 cmd
	CWaterCmdFormat::WaterCheck watercheckcondition;
	//
	CCardDetectDlg carddetectdlg;
	//
	CContainerSetCardDetectDlg containersetcarddetectdlg;
	//
	CContainerSetDlg containsetdlg;
	//
	CManuSelectDlg manuselectdlg;
	//
	CPointIdentifyDlg pointidentfidlg;
	//
	CWaterOutCompleteDlg wateroutcompletdlg;
	//
	CWaterOutDlg wateroutdlg;
	//
	CWaterQuantitySelectDlg waterquantitydlg;
	//charge charge
	//
	CChargeSelectManuDlg chargeselectmanudlg;
	//
	CPointcheckCardChargeDlg pointcheckcardchargedlg;
	//
	CPointcheckCardDetectDlg pointcheckcarddetectdlg;
	//
	CRollbackChargeidentityDlg rollbackchargeidentitydlg;
	//
	CCancelPointidentityDlg cancelpointidentitydlg;
	//
	CChargeidentityCardDetectDlg chargeidentitycarddetectdlg;
	//
	CChargeCancelCompleteDlg chargecancelcompletedlg;
	//
	CPointPurchaseidentityDlg pointpurchaseidentitydlg;
	//
	CUserIdidentityDlg userididentitydlg;
	//
	CChargePurchasePointDlg chargepurchasepointdlg;
	//
	CChargeTotalPointDlg chargetotalpointdlg;
	//추카 
	//flushing 기능
	CWaterFlushingDlg waterflushingdlg;
	//charge cancel 카드 detect
	CChargeCancelCardDetectDlg chargecancelcarddetectdlg;

	//관리자모드
	CManagerMainDlg managermaindlg;
	CManagerIdChangeDlg manageridchangedlg;
	CManagerSettingSelectDlg managersettingselectdlg;
	CManagerBusinessCodeChangeDlg managerbusinesscodechangedlg;

	//에러 창 UI
	CErrorPopDlg* dlgError;
	//충전 에러장 UI
	CChargeErrorPopDlg* dlgChargeError;
	//충전 전체 취소 확인 창
	CAllCancelInquireDlg* chargeallcancel;
	//dlg 생성
	typedef CAtlMap<DlgKind,IMainGdiDlg*> MyDlg;
	typedef CAtlMap<DlgKind,IMainGdiDlg*>::CPair* MyDlgPair;
	MyDlg dlgWater;
	//활성화 Dlg 저장
	DlgKind ActiveDlg; 
	//close
	CSuperButton WaterClose;
	//메모리 DC
	CMemDC* m_memDC;
	//배경 이미지
	CBitmapHandle backimage;
	//Rgn
	//CRgnHandle m_hRgn;

	typedef vector<IImage*> MODEIMAGE;
	typedef vector<CString> vecApudString;

	CWaterCmd WaterCtrl;

	CAQdeviceCmd cardTtrl;
	//Atype Call back func
	static DWORD WINAPI AtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen);
	DWORD CMainGdiDlg::AtypEventMessage(byte* eventdata, int eventdatalen);
	//Mtype Call back func
	static DWORD WINAPI MtypEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen);
	DWORD CMainGdiDlg::MtypEventMessage(byte* eventdata, int eventdatalen);
	//disconnect Call back func
	static DWORD WINAPI DisConnectEventMessageCall(LPVOID lpThreadParameter, byte* eventdata, int eventdatalen);
	DWORD CMainGdiDlg::DisConnectEventMessage(byte* eventdata, int eventdatalen);

	//water 콜백
	static DWORD WINAPI WaterEventFunc(LPVOID lpThreadParameter, byte check);
	//클래스 함수 호출
	DWORD  WaterEventMessage(byte check);
	//디버그 콜백
	static DWORD WINAPI DebugFunc(LPVOID lpThreadParameter, byte* data, int datalen, bool bsend);
	//클래스 함수 호출
	DWORD  DebugMessage(byte* data, int datalen, bool bsend);
	//물판매 선택 복귀 타임
	BOOL bWaterManuSet;
	DWORD dwWaterManuSetTime;
	//Serial 통신 체크
	DWORD SerialCheckTime;
	//
	COleDateTime oletime;
	//1hour flushing
	int flushingtimehour;
	int flushingtimeminute;
	//판매 flushing와 sell 시에 판단 flage
	int sellloop;
	int sellflushingloop;

	//로그파일 클래스
	CLogFile logfile;
public:
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	//=================스래드 함수===========================//
	//======================================================//
	//			스래드변수
	//======================================================//
	CThread  maingdithread;
	MODEIMAGE modeimage;
	//======================================================//
	//			스래드함수
	//======================================================//
	void ThreadMakeObject();
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	void MainThreadFunc();

	//=======================================================//
	//			컨트롤 변수
	//======================================================//

	//=======================================================//
	//			변수 선언
	//======================================================//
	HWND hWnd;
	//======================================================//
	//			인터페이스 객체 선언
	//======================================================//
	//======================================================//
	//			인터페이스 포인터 
	//======================================================//

	//======================================================//
	//			일반 함수
	//======================================================//
	void DrawWhiteText(CDC* pDC, CRect textrc, CString text);
	//=======================================================//
	//======================================================//
	//			변수
	//======================================================//
	//IImagingFactory* pImgFactory;

	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//클래스에 있는 객체 메모리 해제
	virtual void Release();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//배경 그리기 함수
	virtual BOOL EraseBkgnd(CDCHandle dc);
	//Dlg 그리기 함수
	virtual void DrawPaint();
	//버튼 클릭 메시지(버튼 클릭 전체)
	virtual BOOL ButtonClickedMessage(UINT uNotifyCode, int nID);
	//charge button click message
	virtual BOOL ChargeButtonClickedMessage(UINT uNotifyCode, int nID);
	//manager mode button click message
	virtual BOOL ManagerModeButtonClickedMessage(UINT uNotifyCode, int nID);
	//
	virtual BOOL WaterErrorPopMessage(UINT uNotifyCode, WPARAM wParam);
	//
	virtual BOOL ChargeErrorPopMessage(UINT uNotifyCode, WPARAM wParam);
	//
	virtual BOOL DlgActiveMessage(UINT uNotifyCode, WPARAM wParam);
	//=======================================================//
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
