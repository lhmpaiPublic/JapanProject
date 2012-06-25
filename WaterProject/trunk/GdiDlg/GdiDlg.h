
#ifndef __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//UI 호출 설정값
static enum DlgKind{
	//loop null
	dlgnull=0x00,
	//water
	dlgcarddetect=0x01,
	dlgcontainersetcarddetect=0x02,
	dlgcontainerset=0x03,
	dlgmanuselect=0x04,	
	dlgpointidentify=0x05,	
	dlgwateroutcomplete=0x06,
	dlgwaterout=0x07,
	dlgwaterquantityselect=0x08,
	//charge dlg
	dlgchargeselectmenu=0x11,
	dlgpointcheckcardcharge=0x12,
	dlgpointcheckcarddetect=0x13,
	dlgrollbackchargeidentity=0x14,
	dlgcancelpointidentity=0x15,
	dlgchargeidentitycarddetect=0x16,
	dlgchargecancelcomplete=0x17,
	dlgpointpurchaseidentity=0x18,
	dlguserididentity=0x19,
	dlgchargepurchasepoint=0x20,
	dlgchargetotalpoint=0x21,
	dlgwaterflushing=0x22,
	dlgchargecancelcarddetect=0x23,
	//manager dlg
	dlgmanagermain=0x31,
	dlgmanagersettingselect=0x32,
	dlgmanageridchange=0x33,
	dlgmanagerbusinesscodechange=0x34
};

//초기 메뉴 선택 창
#include "ManuSelectDlg.h"
//카드 접촉 메시지 창
#include "CardDetectDlg.h"
//용기 장착 후 카드 접촉
#include "ContainerSetCardDetectDlg.h"
//포인트확인 창
#include "PointIdentifyDlg.h"
//물 양 선택 창
#include "WaterQuantitySelectDlg.h"
//용기 세팅
#include "ContainerSetDlg.h"
//출수중
#include "WaterOutDlg.h"
//출수 완료
#include "WaterOutCompleteDlg.h"
//에러 출력 pop dlg
#include "ErrorPopDlg.h"
//charge dlg
//charge 선택메뉴 창
#include "../ChargeDlg/ChargeSelectManuDlg.h"
//포인트확인 후 충전
#include "../ChargeDlg/PointcheckCardChargeDlg.h"
//포인트확인 후 카드 접촉
#include "../ChargeDlg/PointcheckCardDetectDlg.h"
//charge rollback 확인 , 취소
#include "../ChargeDlg/RollbackChargeidentityDlg.h"
//charge 취소 확인 창
#include "../ChargeDlg/CancelPointidentityDlg.h"
//charge 확인 카드 접촉
#include "../ChargeDlg/ChargeidentityCardDetectDlg.h"
//충전 취소 완료
#include "../ChargeDlg/ChargeCancelCompleteDlg.h"
//충전 구매 확인 창
#include "../ChargeDlg/PointPurchaseidentityDlg.h"
//충전 ID 확인 창
#include "../ChargeDlg/UserIdidentityDlg.h"
//구매 충전 포인트 확인
#include "../ChargeDlg/ChargePurchasePointDlg.h"
//구매 충전 토탈 포인트 확인
#include "../ChargeDlg/ChargeTotalPointDlg.h"
//충전 전체 취소 확인 창
#include "../ChargeDlg/AllCancelInquireDlg.h"
//충전 에러 출력 창
#include "../ChargeDlg/ChargeErrorPopDlg.h"
//water Flow 추가 부분
//판매 전 flushing으로 꼭지의 이미질 제거 후 판매 기능
#include "WaterFlushingDlg.h"
//충전 취소 카드 접촉 분리
#include "../ChargeDlg/ChargeCancelCardDetectDlg.h"

//관리자모드
//관리자모드 세팅 첫창(id 입력 확인)
#include "../ManagerMode/ManagerMainDlg.h"
//
#include "../ManagerMode/ManagerSettingSelectDlg.h"
//
#include "../ManagerMode/ManagerIdChangeDlg.h"
//
#include "../ManagerMode/ManagerBusinessCodeChangeDlg.h"

//
//총괄 창
#include "MainGdiDlg.h"

#endif //__GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__