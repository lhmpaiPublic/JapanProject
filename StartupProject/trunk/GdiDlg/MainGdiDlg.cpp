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
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
hWnd(NULL)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::Release()
{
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
}
//--------------------------------------------------------------
//|
//|Dlg 배경 그리기 함수
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::EraseBkgnd(CDCHandle dc)
{
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Dlg 그리기 함수
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawPaint()
{
	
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
	
}
