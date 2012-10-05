// UpdateProcess.cpp : main source file for UpdateProcess.exe
//

#include "stdafx.h"
#include "MainDlg.h"

CAppModule _Module;

int Run(LPTSTR /*lpstrCmdLine*/ = NULL, int nCmdShow = SW_SHOWNORMAL)
{
	CMessageLoop theLoop;
	_Module.AddMessageLoop(&theLoop);

	CMainDlg dlgMain;

	if(dlgMain.Create(NULL) == NULL)
	{
		ATLTRACE(_T("Main dialog creation failed!\n"));
		return 0;
	}

	dlgMain.ShowWindow(nCmdShow);

	int nRet = theLoop.Run();

	_Module.RemoveMessageLoop();
	return nRet;
}

int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPTSTR lpstrCmdLine, int nCmdShow)
{
	// Mutex 생성
	HANDLE hMutexOneInstance =
		::CreateMutex(NULL, TRUE, _T("UpdateProcessMutex"));

	int nRet;
	// 만약 이미 만들어져 있다면 Instance가 이미 존재함
	if(::GetLastError() == ERROR_ALREADY_EXISTS)
	{
		return 0;
	}
	else
	{
		HRESULT hRes = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
		ATLASSERT(SUCCEEDED(hRes));

		// Calling AtlInitCommonControls is not necessary to utilize picture,
		// static text, edit box, group box, button, check box, radio button, 
		// combo box, list box, or the horizontal and vertical scroll bars.
		// Calling AtlInitCommonControls with 0 is required to utilize the spin, 
		// progress, slider, list, tree, and tab controls.
		// Adding the ICC_DATE_CLASSES flag is required to initialize the 
		// date time picker and month calendar controls.
		// Add additional flags to support additoinal controls not mentioned above.
		AtlInitCommonControls(ICC_DATE_CLASSES);

		hRes = _Module.Init(NULL, hInstance);
		ATLASSERT(SUCCEEDED(hRes));

		nRet = Run(lpstrCmdLine, nCmdShow);

		_Module.Term();
		::CoUninitialize();
	}
	if(hMutexOneInstance)
		::ReleaseMutex(hMutexOneInstance);
	return nRet;
}
