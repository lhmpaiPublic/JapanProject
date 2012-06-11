
#ifndef __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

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
	//생성 타임 가져오기
	virtual DWORD GetCreateTime()=0;
	//destory window
	virtual void DlgDestory()=0;
};

#endif //__DLGINTERFACE_74F736E25AB94b5dA789E4730F58F2A1_H__