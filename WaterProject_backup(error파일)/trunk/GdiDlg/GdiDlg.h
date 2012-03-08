
#ifndef __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#define  WM_BUTTONLICKMSG WM_USER+10

//UI 호출 설정값
static enum ButState{
	dlgcarddetect_screenrightcardreader=0x00,
	dlgcontainersetcarddetect_containerprepare=0x01,
	dlgcontainerset_containerset=0x02,
	dlgmanuselect_buttontouch=0x03,	
	dlgpointidentify_pointfind_continuouslybuy=0x04,	
	dlgwateroutcomplete_wateroutcomplet=0x05,
	dlgwaterout_waterout=0x06,
	dlgwaterquantityselect_buyquantityselect=0x07,	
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
//총괄 창
#include "MainGdiDlg.h"

#endif //__GDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__