#ifndef __LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CLogFile
{
	BYTE file[BUFFSIZE_1024];
	DWORD filelen;
	//파일 출력
	HANDLE hFile;
	//파일이름
	TCHAR filename[MAX_PATH];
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
	BOOL GetLogSampleFile();
	//
	BOOL SampleLogUpdate();
};

#endif //__LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__