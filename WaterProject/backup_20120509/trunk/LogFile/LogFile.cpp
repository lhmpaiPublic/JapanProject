#include "stdafx.h"


//--------------------------------------------------------------
//|
//|持失切
//|
//---------------------------------------------------------------
CLogFile::CLogFile(void)
{
}
//--------------------------------------------------------------
//|
//|社瑚切
//|
//---------------------------------------------------------------
CLogFile::~CLogFile(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::LogFileOpen()
{
	//
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime;
	memset(&filename,NULL, sizeof(filename));
	strtime.Format(_T("%02d%02d%02d"),dateTime.GetYear(),dateTime.GetMonth(), dateTime.GetDay());
	_stprintf_s(filename, MAX_PATH, _T("\\NandFlash\\Water\\LogFiles\\card_log%s.txt"), strtime);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		CloseHandle(hFile); hFile=INVALID_HANDLE_VALUE;
	}
	hFile = CreateFile(filename,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz==0)
		{
			WORD wd = 0xFEFF;
			WriteFile(hFile, &wd, sizeof(WORD),&dwWritten,NULL);
		}
		SetFilePointer(hFile, 0,NULL, FILE_END);
	}
	return TRUE; 
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::LogFileClose()
{
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		CloseHandle(hFile); hFile=INVALID_HANDLE_VALUE;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::FileWrite(const byte *szData, int szDatalen)
{
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		BYTE file[4098];
		DWORD filelen=4098;
		memset(file,0,filelen);
		GAFileStream::CreateReadFile(_T("\\NandFlash\\JapanWater\\CardlogSample.txt"), &file[0], filelen);
		GAFileStream::CreateWriteFile(_T("\\NandFlash\\JapanWater\\CopyCardlogSample.txt"), &file[0], filelen);
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::GetLogSampleFile(byte *szData, int& szDatalen)
{
	
	return TRUE;
}