
#ifndef __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

////전체 공용 데이터
//struct SharData{
//	CString cardpoint;
//	CString chargepoint;
//	CString chargemoney;
//	CString balancepoint;
//};
//extern SharData GlobalShare;
//
////공용 데이터
////카드 read공유 데이터
//#define MAX_CARDDATA 3
//#define MAXLEN_CRADDATA 16
//enum CardDataKind{
//	carddata_serial=0x00,
//	carddata_point=0x01,
//	carddata_date=0x02
//};
//enum CardDetectFlage{
//	//아무것도 아닌상태에서 카드 접촉
//	carddetectflage_none=0x00,
//	//pointcheck card detect
//	carddetectflage_pointcheckcarddetect=0x01,
//	//charge 확인 detect
//	carddetectflage_chargeidentity=0x02,
//	//충전 취소 detect
//	carddetectflage_cancelpointidentity=0x03,
//	//250ml 물 구매
//	carddetectflage_water250mlbuy=0x04,
//	//500ml 물 구매
//	carddetectflage_water500mlbuy=0x05
//};
//struct CardSharData{
//	CardDetectFlage detecflage;
//	byte serial[MAX_CARDDATA][MAXLEN_CRADDATA];
//};
//extern CardSharData CardShare;
//struct WaterPurchaseSharData{
//
//};
//--------------------------------------------------------------
//|
//|IOutput 인터페이스
//|
//---------------------------------------------------------------
interface IMainGdiDlg
{
	//Dlg 소멸자
	virtual ~IMainGdiDlg(){};
	//Dlg Show
	virtual void Show(int nCmdShow, int _startImage=0)=0;
	//이미지 선택
	virtual void ImageChange(int _ImageNum)=0;
	//배경 애니메이션
	virtual void DrawAnimation()=0;
};

#endif //__DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__