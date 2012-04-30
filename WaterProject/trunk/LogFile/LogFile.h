#ifndef __LOGFILES_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __LOGFILES_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CLogFile
{
	//파일 출력
	HANDLE hFile;
	//파일이름
	TCHAR filename[MAX_PATH];
	BYTE LogSample[BUFFSIZE_512];
	DWORD LogSamplelen;
public:
	//생성자
	CLogFile(void);
	//소멸자
	~CLogFile(void);
	BOOL LogFileOpen();
	BOOL LogFileClose();
	//
	BOOL FileWrite(const byte *szData, int szDatalen);
	//
	BOOL GetLogSampleFile(byte *szData, int& szDatalen);
};

#endif //__LOGFILES_B7A15A9D01DC403996FC45F7F92F52D3_H__