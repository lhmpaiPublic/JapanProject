
#ifndef __HCEXECUTER_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __HCEXECUTER_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class HCExecuter
{
public:
	//생성자
	HCExecuter(void);
	//소멸자
	~HCExecuter(void);
	//
	static BOOL RunProgram(LPCTSTR lpszImageName);
	//
	static BOOL IsProgram(LPCTSTR lpszImageName);
	//hwnd (윈도우 핸들로 실행파일 경로 이름 찾기)
	static CString getProcFullPath(HWND hwnd);
	//실행 시킨다
	static BOOL ActiveExe(LPCTSTR ex);
};
#endif// __HCEXECUTER_B7A15A9D01DC403996FC45F7F92F52D3_H__
