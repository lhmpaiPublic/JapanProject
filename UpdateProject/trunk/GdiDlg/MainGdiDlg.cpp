#include "stdAfx.h"
#include "../xml/MSXmlParser.h"
#include "MainGdiDlg.h"
#include <imaging.h>

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
//스래드 타임아웃
#define THREAD_LOOPTIME 1000

//실행파일 경로
CString CMainGdiDlg::ExeLocalPath=_T("");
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

			BOOL b = FALSE;
			TCHAR ModuleName[MAX_PATH];
			memset(&ModuleName[0], 0, MAX_PATH*sizeof(TCHAR));
			GetModuleFileName(NULL, &ModuleName[0], MAX_PATH);
			TCHAR* point = _tcsrchr(ModuleName, _T('.'));
			_tcscpy_s(point, MAX_PATH - _tcslen(ModuleName), _T("_info.txt"));
			vecFileStreamString ExeInfo;
			if(GAFileStream::CreateLineReadFile(ModuleName, ExeInfo))
			{
				point = _tcsrchr(ModuleName, _T('\\'));
				_tcscpy_s(point, MAX_PATH - _tcslen(ModuleName), _T("\\\0"));

				vector<CString> posToken;
				HCTypeChanger::Tokenize(ExeInfo[0].GetBuffer(0), posToken);
				for (int i = 0; i < (int)posToken.size(); i++)
				{
					ExeLocalPath = _T("");
					ExeLocalPath = ModuleName+posToken[i];
					b = HCExecuter::ActiveExe(ExeLocalPath);
					if(b)
					{
						_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\button.wav"));
					}
					else
					{
						_GASOUND::SoundPlay(_T("\\NandFlash\\Water\\error.wav"));
					}
					Sleep(1000);
				}
			}
			WPARAM wparam = MAKEWPARAM(IDOK,IDOK);
			PostMessage(hWnd, WM_COMMAND, wparam, 0);
		}
		break;
	}
	return b;
}