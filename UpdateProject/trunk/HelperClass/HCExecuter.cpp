
#include "stdAfx.h"
#include "HCExecuter.h"
#include <TlHelp32.h>
#pragma comment(lib, "toolhelp.lib")
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
HCExecuter::HCExecuter(void)
{

}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
HCExecuter::~HCExecuter(void)
{
}
//--------------------------------------------------------------
//|
//|Run 실행 프르그램
//|
//---------------------------------------------------------------
BOOL HCExecuter::RunProgram(LPCTSTR lpszImageName)
{
	UpdateProcessINFO si;	
	PROCESS_INFORMATION pi;
	ZeroMemory( &si, sizeof(si) );
	si.cb = sizeof(si);
	ZeroMemory( &pi, sizeof(pi) );

	if( !CreateProcess( lpszImageName, 
		NULL,		// Command line. 
		NULL,		// Process handle not inheritable. 
		NULL,		// Thread handle not inheritable. 
		FALSE,		// Set handle inheritance to FALSE. 
		0,		// No creation flags. 
		NULL,		// Use parent's environment block. 
		NULL,		// Use parent's starting directory. 
		&si,		// Pointer to UpdateProcessINFO structure.
		&pi )		// Pointer to PROCESS_INFORMATION structure.
		) return 0;
	else	return 1;
}
//--------------------------------------------------------------
//|
//|실행 파일이 있는가 검사
//|
//---------------------------------------------------------------
BOOL HCExecuter::IsProgram(LPCTSTR lpszImageName)
{
	HANDLE hFile=NULL;
	unsigned int Result = TRUE;
	hFile = CreateFile(lpszImageName, 
		GENERIC_READ, 
		NULL, NULL, 
		OPEN_EXISTING, 
		NULL, 
		NULL);
	if(hFile == INVALID_HANDLE_VALUE)	Result = FALSE;
	CloseHandle(hFile);
	return Result;
}
CString HCExecuter::getProcFullPath(HWND hwnd)
{
	ULONG  pid = 0;   

	GetWindowThreadProcessId(hwnd, &pid);   // 핸들로 프로세스 아이디를 구합니다.
	if (pid == 0)   
		return "";   

	TCHAR filename[MAX_PATH];   
	PROCESSENTRY32 pe;   
	pe.dwSize=sizeof(PROCESSENTRY32);   
	HANDLE hSnapshot = CreateToolhelp32Snapshot ( TH32CS_SNAPPROCESS, 0 );   // 실행 중인 모든 프로세스의 스냅샷

	if (Process32First( hSnapshot, &pe ))   
	{   
		HMODULE hProcess = (HMODULE) OpenProcess( PROCESS_ALL_ACCESS, 0, pid);   // 프로세서 아이디로 핸들을 구하고
		if (hProcess)   
		{   
			TCHAR szPath[MAX_PATH];
			ZeroMemory(szPath, sizeof(szPath));

			// wince 경우
			GetModuleFileName(hProcess, szPath, MAX_PATH);  // 이렇게 하면 됩니다.

			// win32 경우
			// 이 함수를 사용하기 위해서는 'Psapi.h'라는 헤더, psapi.lib 을 추가해주어야 한다.
			//GetModuleFileNameEx(hProcess, NULL, szPath, MAX_PATH); 

			_tcscpy_s(filename, sizeof(filename),szPath);   
		}   
	} 
	return filename;
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL HCExecuter::ActiveExe(LPCTSTR ex)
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