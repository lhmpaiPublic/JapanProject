#include "stdafx.h"


//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CLogFile::CLogFile(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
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
BOOL CLogFile::FileWrite(HANDLE hFile, const byte *szData, int szDatalen, DWORD dwMoveMethod)
{
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		if(dwfilesz)
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, dwMoveMethod);
		}
		WriteFile(hFile, szData, szDatalen,&dwWritten,NULL);
		if(szDatalen==dwWritten)
		{
			return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define LOGCOUNTPOINT_HEADER 13
#define LOGCOUNTPOINT_DATA   165
#define LOGCOUNT_LEN 6
#define LOGCOUNT_MAXBUF 7
BOOL CLogFile::SampleLogUpdate(BOOL bReset)
{
	byte LogCount[LOGCOUNT_MAXBUF];
	LONG64 LogCountlong=0;
	memset(LogCount,0,LOGCOUNT_MAXBUF);
	memcpy( &LogCount[0], &SampleLogfile[LOGCOUNTPOINT_HEADER], LOGCOUNT_LEN);
	HCTypeChanger::stringtolong64(LogCount, LogCountlong);
	if(bReset || ++LogCountlong==99999)
	{
		LogCountlong=1;
	}
	//
	char LogValue[MAX_PATH];
	memset(&LogValue[0], 0, MAX_PATH);
	sprintf_s(LogValue, MAX_PATH, "%06d", LogCountlong);
	memcpy(&SampleLogfile[LOGCOUNTPOINT_HEADER], &LogValue[0],  LOGCOUNT_LEN);
	memcpy(&SampleLogfile[LOGCOUNTPOINT_DATA], &LogValue[0],  LOGCOUNT_LEN);
	GAFileStream::CreateWriteFile(_T("\\NandFlash\\Water\\CardlogSample.txt"), &SampleLogfile[0], SampleLogfilelen, FILE_BEGIN);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::initLogFile()
{
	GAFileStream::IsExitFolder("\\NandFlash\\Water\\LogFiles");
	SampleLogfilelen=BUFFSIZE_1024;
	memset(SampleLogfile,0,SampleLogfilelen);
	if(GAFileStream::CreateReadFile(_T("\\NandFlash\\Water\\CardlogSample.txt"), &SampleLogfile[0], SampleLogfilelen))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::WaterSaleLogWrite(int Usepoint)
{
	//
	COleDateTime dateTime;
	CString filename=_T("");
	dateTime = COleDateTime::GetCurrentTime();
// 	{
// 		vecFileStreamString logfilelist;
// 		GAFileStream::DirectoryFileFind(_T("\\NandFlash\\Water\\LogFiles"), logfilelist);
// 		CString CompareLogfile;
// 		CompareLogfile.Format(_T("\\NandFlash\\Water\\LogFiles\\card_log%02d%02d%02d"),dateTime.GetYear()-2000,dateTime.GetMonth(), dateTime.GetDay());
// 		for(int i = 0; i < (int)logfilelist.size(); i++)
// 		{
// 			CString tempstr = logfilelist[i].Left(CompareLogfile.GetLength());
// 			if(CompareLogfile.Compare(logfilelist[i].Left(CompareLogfile.GetLength()))==0)
// 			{
// 				filename = logfilelist[i]; break;
// 			}
// 		}
// 	}
	//파일이름
	if(filename.Compare(_T(""))==0)
	{
		filename.Format(_T("\\NandFlash\\Water\\LogFiles\\card_log%02d%02d%02d%02d%02d%02d.txt"),
			dateTime.GetYear()-2000,dateTime.GetMonth(), dateTime.GetDay(),dateTime.GetHour(), 
			dateTime.GetMinute(), dateTime.GetSecond());
		//SampleLogUpdate(TRUE);
	}

	HANDLE hFile;
	hFile = CreateFile(filename,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);

	//byte LogHeader[MAX_PATH];
	byte LogData[MAX_PATH];
	//memset(LogHeader,0,MAX_PATH);
	memset(LogData,0,MAX_PATH);
	//memcpy(&LogHeader[0], &SampleLogfile[HIBYTE(header_samplepoint)],  LOBYTE(header_samplepoint));
	memcpy(&LogData[0], &SampleLogfile[HIBYTE(data_samplepoint)],  LOBYTE(data_samplepoint));

	//Header 갱신
	//FileWrite(hFile, LogHeader, LOBYTE(header_samplepoint), FILE_BEGIN);

	char logdata[MAX_PATH];
	//카드를 사용한 날자 시간
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%d%02d%02d%02d%02d%02d", dateTime.GetYear()-2000,dateTime.GetMonth(),
		dateTime.GetDay(), dateTime.GetHour(),dateTime.GetMinute(), dateTime.GetSecond());
	memcpy(&LogData[HIBYTE(data_usedate)], &logdata[0],  LOBYTE(data_usedate));
	//카드 번호
	char carddata[MAX_PATH];
	memset(&carddata[0], 0, MAX_PATH);
	int len = WideCharToMultiByte( CP_ACP, 0, CardShare.cardserialnumber, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.cardserialnumber, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s00", &carddata[6]);
	memcpy(&LogData[HIBYTE(data_membershipnumber)], &logdata[0],  LOBYTE(data_membershipnumber));

	//카드 토탈 포인트
	LONG64 long64carddata;
	HCTypeChanger::stringtolong64(CardShare.cardpoint, long64carddata);
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%07d", long64carddata);
	memcpy(&LogData[HIBYTE(data_pointaccumulated)], &logdata[0],  LOBYTE(data_pointaccumulated));

	//사용 포인트
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%06d", Usepoint);
	memcpy(&LogData[HIBYTE(data_pointexchange)], &logdata[0],  LOBYTE(data_pointexchange));

	//카드 사용 카운트
	HCTypeChanger::stringtolong64(CardShare.usecount, long64carddata);
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%05d", long64carddata);
	memcpy(&LogData[HIBYTE(data_frequencyuse)], &logdata[0],  LOBYTE(data_frequencyuse));

	//전회 사용일
	memset(&carddata[0], 0, MAX_PATH);
	len = WideCharToMultiByte( CP_ACP, 0, CardShare.beforedate, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.beforedate, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s", &carddata[2]);
	memcpy(&LogData[HIBYTE(data_previoususedate)], &logdata[0],  LOBYTE(data_previoususedate));

	//유효기간
	memset(&carddata[0], 0, MAX_PATH);
	len = WideCharToMultiByte( CP_ACP, 0, CardShare.expiredate, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.expiredate, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s", &carddata[2]);
	memcpy(&LogData[HIBYTE(data_validdate)], &logdata[0],  LOBYTE(data_validdate));

	//충전, 급수, 충전취소 구분 값
	LogData[HIBYTE(data_dealdiscriminate)]= '2';
	//data 추가
	FileWrite(hFile, LogData, LOBYTE(data_samplepoint), FILE_END);
	CloseHandle(hFile);

	SampleLogUpdate();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CLogFile::ChargeLogWrite(int Chargepoint, BOOL bCharge)
{
	//
	COleDateTime dateTime;
	CString filename=_T("");
	dateTime = COleDateTime::GetCurrentTime();
// 	{
// 		vecFileStreamString logfilelist;
// 		GAFileStream::DirectoryFileFind(_T("\\NandFlash\\Water\\LogFiles"), logfilelist);
// 		CString CompareLogfile;
// 		CompareLogfile.Format(_T("\\NandFlash\\Water\\LogFiles\\card_log%02d%02d%02d"),dateTime.GetYear()-2000,dateTime.GetMonth(), dateTime.GetDay());
// 		for(int i = 0; i < (int)logfilelist.size(); i++)
// 		{
// 			CString tempstr = logfilelist[i].Left(CompareLogfile.GetLength());
// 			if(CompareLogfile.Compare(logfilelist[i].Left(CompareLogfile.GetLength()))==0)
// 			{
// 				filename = logfilelist[i]; break;
// 			}
// 		}
// 	}
	//파일이름
	if(filename.Compare(_T(""))==0)
	{
		filename.Format(_T("\\NandFlash\\Water\\LogFiles\\card_log%02d%02d%02d%02d%02d%02d.txt"),
			dateTime.GetYear()-2000,dateTime.GetMonth(), dateTime.GetDay(),dateTime.GetHour(), 
			dateTime.GetMinute(), dateTime.GetSecond());
		//SampleLogUpdate(TRUE);
	}

	HANDLE hFile;
	hFile = CreateFile(filename,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);

	//byte LogHeader[MAX_PATH];
	byte LogData[MAX_PATH];
	//memset(LogHeader,0,MAX_PATH);
	memset(LogData,0,MAX_PATH);
	//memcpy(&LogHeader[0], &SampleLogfile[HIBYTE(header_samplepoint)],  LOBYTE(header_samplepoint));
	memcpy(&LogData[0], &SampleLogfile[HIBYTE(data_samplepoint)],  LOBYTE(data_samplepoint));

	//Header 갱신
	//FileWrite(hFile, LogHeader, LOBYTE(header_samplepoint), FILE_BEGIN);

	char logdata[MAX_PATH];
	//카드를 사용한 날자 시간
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%d%02d%02d%02d%02d%02d", dateTime.GetYear()-2000,dateTime.GetMonth(),
		dateTime.GetDay(), dateTime.GetHour(),dateTime.GetMinute(), dateTime.GetSecond());
	memcpy(&LogData[HIBYTE(data_usedate)], &logdata[0],  LOBYTE(data_usedate));
	//카드 번호
	char carddata[MAX_PATH];
	memset(&carddata[0], 0, MAX_PATH);
	int len = WideCharToMultiByte( CP_ACP, 0, CardShare.cardserialnumber, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.cardserialnumber, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s00", &carddata[6]);
	memcpy(&LogData[HIBYTE(data_membershipnumber)], &logdata[0],  LOBYTE(data_membershipnumber));

	//카드 토탈 포인트
	LONG64 long64carddata;
	HCTypeChanger::stringtolong64(CardShare.cardpoint, long64carddata);
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%07d", long64carddata);
	memcpy(&LogData[HIBYTE(data_pointaccumulated)], &logdata[0],  LOBYTE(data_pointaccumulated));

	//충전 포인트(매상 금액)
	memset(&logdata[0], 0, MAX_PATH);
	if(bCharge)
		sprintf_s(logdata, MAX_PATH, "+%07d", Chargepoint);
	else
		sprintf_s(logdata, MAX_PATH, "-%07d", Chargepoint);
	memcpy(&LogData[HIBYTE(data_amountsale)], &logdata[0],  LOBYTE(data_amountsale));

	//충전 포인트(매상 포인트)
	memset(&logdata[0], 0, MAX_PATH);
	if(bCharge)
		sprintf_s(logdata, MAX_PATH, "+%05d", Chargepoint);
	else
		sprintf_s(logdata, MAX_PATH, "-%05d", Chargepoint);
	memcpy(&LogData[HIBYTE(data_pointsale)], &logdata[0],  LOBYTE(data_pointsale));

	//카드 사용 카운트
	HCTypeChanger::stringtolong64(CardShare.usecount, long64carddata);
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%05d", long64carddata);
	memcpy(&LogData[HIBYTE(data_frequencyuse)], &logdata[0],  LOBYTE(data_frequencyuse));

	//전회 사용일
	memset(&carddata[0], 0, MAX_PATH);
	len = WideCharToMultiByte( CP_ACP, 0, CardShare.beforedate, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.beforedate, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s", &carddata[2]);
	memcpy(&LogData[HIBYTE(data_previoususedate)], &logdata[0],  LOBYTE(data_previoususedate));

	//유효기간
	memset(&carddata[0], 0, MAX_PATH);
	len = WideCharToMultiByte( CP_ACP, 0, CardShare.expiredate, -1, NULL, 0, NULL, NULL );     
	WideCharToMultiByte( CP_ACP, 0, CardShare.expiredate, -1, carddata, len, NULL, NULL ); 
	memset(&logdata[0], 0, MAX_PATH);
	sprintf_s(logdata, MAX_PATH, "%s", &carddata[2]);
	memcpy(&LogData[HIBYTE(data_validdate)], &logdata[0],  LOBYTE(data_validdate));

	//충전, 급수, 충전취소 구분 값
	if(bCharge)
		LogData[HIBYTE(data_dealdiscriminate)]= '1';
	else
		LogData[HIBYTE(data_dealdiscriminate)]= '3';
	//data 추가
	FileWrite(hFile, LogData, LOBYTE(data_samplepoint), FILE_END);
	CloseHandle(hFile);

	SampleLogUpdate();
	return TRUE;
}
