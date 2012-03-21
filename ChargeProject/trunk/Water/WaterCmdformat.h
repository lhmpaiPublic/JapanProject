
#ifndef __WATERCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __WATERCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//공용 데이터
//카드 read공유 데이터
#define MAX_CARDDATA 3
#define MAXLEN_CRADDATA 16

class CWaterCmdFormat
{
public:
	//생성자
	CWaterCmdFormat(void);
	//소멸자
	~CWaterCmdFormat(void);
	//통신을 보내는 쪽 Address
	static enum WateAddress{
		address_pc = 0x53,
		address_pcb = 0x5A,
	};
	//시리얼 통신 규약 값 정의
	static enum SeriaForamt{
		stx_format = 0x02,
		etx_format = 0x03,
		cr_format = 0x0D
	};
	//PC에서 보내는 Command 값
	static enum WaterCmd{
		watercmd_sellon = 0x4F,
		watercmd_selloff = 0x46,
		watercmd_watercheck = 0x50,
		watercmd_watererrorcheck = 0x80,
		watercmd_corkcheck = 0x90
	};
	// 50에 대한 PCB 응답값
	static enum WaterCheck{
		water_ready = 0x51,
		water_readycomplete = 0x52,
		water_run = 0x53,
		water_error = 0x54,
		water_none=0xFF
	};
	//80에 대한 PCB 응답값
	static enum WaterErrorCheck{
		sensererror_error = 0x81,
		watererror_low = 0x82,
		watererror_mid = 0x84,
		watererror_high = 0x88,
	};
	//Error 정의
	static enum WaterErrorCode{
		Any_Ok =  0x00,
		Any_Timeout = 0x01,
		Any_E_NotSerialPort = 0x02,
		Any_E_None=0xFF
	};
	//카드 read 종류(시리얼번호, 사용가능포인트, 날짜)
	static enum CardDataKind{
		//0 블록
		carddata_serial=0x00,
		//1 블록
		carddata_point=0x01,
		//2 블록
		carddata_date=0x02
	};
	//카드 접촉할 때 왜 했는지 알기 위한 flage
	static enum CardDetectFlage{
		//아무것도 아닌상태에서 카드 접촉
		carddetectflage_none=0x00,
		//charge pointcheck card detect
		carddetectflage_pointcheckcarddetect=0x01,
		//charge 확인 detect
		carddetectflage_chargeidentity=0x02,
		//충전 취소 detect
		carddetectflage_cancelpointidentity=0x03,
		//250ml 물 구매
		carddetectflage_water250mlbuy=0x04,
		//500ml 물 구매
		carddetectflage_water500mlbuy=0x05,
		//water purchase point check detect
		carddetectflage_waterpurchasepointcheck=0x06
	};
	static enum FlowFlage{
		//FLOW 진행 상태 파악
		flowflage_none = 0x00,
		flowflage_water = 0x01,
		flowflage_charge = 0x02
	};
};
//전체 공용 데이터
struct SharData{
};
extern SharData GlobalShare;

struct CardSharData{
	//카드 detect UI에서 UI가 HIDE에서 초기화됨
	CWaterCmdFormat::CardDetectFlage detecflage;
	//카드를 접촉을 했을 때 충전, 물판매, 잔액확인 FLOW 상태 저장
	//Charge Select, Water Menu Select 시 초기화
	CWaterCmdFormat::FlowFlage flowflage;
	CString cardserialnumber;
	CString cardpoint;
	CString usecount;
	CString expiredate;
	CString beforedate;
	byte cardlowedata[MAX_CARDDATA][MAXLEN_CRADDATA];

};
extern CardSharData CardShare;
struct WaterPurchaseShareData{
	CWaterCmdFormat::WaterCheck watercheckflage;
};
extern WaterPurchaseShareData WaterShare;
struct ChargePurchaseShareData{
	LONG64 PurchaseMoney;
	LONG64 BeforePoint;
	LONG64 PurchasePoint;
	LONG64 TotalPoint;
};
extern ChargePurchaseShareData ChargeShare;
#endif //__WATERCMDFORMAT_74F736E25AB94b5dA789E4730F58F2A1_H__

