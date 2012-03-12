
#ifndef __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//UI 호출 설정값
static enum DlgKind{
	dlgcarddetect=0x00,
	dlgcontainersetcarddetect=0x01,
	dlgcontainerset=0x02,
	dlgmanuselect=0x03,	
	dlgpointidentify=0x04,	
	dlgwateroutcomplete=0x05,
	dlgwaterout=0x06,
	dlgwaterquantityselect=0x07,
	//charge dlg
	dlgchargeselectmenu=0x08,
	dlgpointcheckcardcharge=0x09,
	dlgpointcheckcarddetect=0x10,
	dlgrollbackchargeidentity=0x11,
	dlgcancelpointidentity=0x12,
	dlgchargeidentitycarddetect=0x13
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
//
#include "../ChargeDlg/CancelPointidentityDlg.h"
//
#include "../ChargeDlg/ChargeidentityCardDetectDlg.h"
//총괄 창
#include "MainGdiDlg.h"

#endif //__GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__