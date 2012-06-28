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
	SetWindowPos(hWnd, NULL, 0, 0, 0, 0, 0);
	PostMessage(hWnd, WM_MAINDLGCALLMSG, 0, 0);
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
//--------------------------------------------------------------
//|
//| Main dlg call message
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::MainDlgCallMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL b = TRUE;
	switch (uMsg)
	{
	case WM_MAINDLGCALLMSG:
		{
			if(ActiveExe(_T("\\NandFlash\\Water\\JapanWater.exe")))
				_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
			else
				_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\error.wav"));
			WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
			PostMessage(hWnd, WM_COMMAND, wparam, 0);
		}
		break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ActiveExe(LPCTSTR ex)
{
	static PROCESS_INFORMATION pi;
	DWORD dwCreationFlags = 0;
	BOOL b=CreateProcess(ex, _T(""), NULL, NULL, FALSE, dwCreationFlags, NULL,NULL, NULL, &pi);
	if(b) 
	{
		WaitForSingleObject(pi.hProcess, 2000);
		if(pi.hProcess)
			CloseHandle( pi.hProcess );
		if(pi.hThread)
			CloseHandle( pi.hThread );
		return TRUE;
	}			
	return FALSE;
}