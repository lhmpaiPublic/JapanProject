
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
GAFileStream::GAFileStream(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
GAFileStream::~GAFileStream(void)
{
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateLineReadFile(CString filename, vecFileStreamString& vecfile)
{
	TCHAR buf[MAX_PATH];
	int len;
	FILE* fp;
	_tfopen_s(&fp, filename, _T("rt"));
	if(fp)
	{
		 while (TRUE)
		 {
			 memset(buf, 0, sizeof(buf));
			 _fgetts(buf, MAX_PATH, fp);
			 len = _tcslen(buf);
			 if(len==0) break;
			 if(buf[len-2]=='\r')
			 {
				 buf[len-2]='\0';
			 }
			 else if(buf[len-1]=='\n')
			 {
				buf[len-1]='\0';
			 }
			 else
			 {
				 buf[len]='\0';
			 }
			 vecfile.push_back(buf);
		 }
		 fclose(fp);
		 return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateLineWriteFile(CString filename, vecFileStreamString& vecfile)
{
	FILE* fp;
	_tfopen_s(&fp, filename, _T("wt"));
	if(fp)
	{
		for (int i=0; i<(int)vecfile.size();i++)
		{
			if(vecfile[i].GetLength())
			{
				_fputts(vecfile[i].GetBuffer(vecfile[i].GetLength()),fp);
				_fputts(_T("\r\n"),fp);
			}
		}
		fclose(fp);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
#define GA_CRLP_CODE _T("\r\n")
BOOL GAFileStream::CreateFEFFWriteFile(CString filename, LPTSTR file)
{
	HANDLE hFile;
	hFile = CreateFile(filename.GetBuffer(filename.GetLength()),GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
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
		else
		{
			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, FILE_END);
			WriteFile(hFile, GA_CRLP_CODE, _tcslen(GA_CRLP_CODE)*sizeof(TCHAR),&dwWritten,NULL);
		}
		WriteFile(hFile, file, _tcslen(file)*sizeof(TCHAR),&dwWritten,NULL);
		CloseHandle(hFile);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateReadFile(CString filename, BYTE* bytefile, DWORD& dwFileSize)
{
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), filename);
	HANDLE hFile;
	hFile = CreateFile(fullpath,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwRead;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
		//bytefile = new BYTE[dwfilesz+1];
		ReadFile(hFile, bytefile, dwfilesz ,&dwRead,NULL);
		CloseHandle(hFile);
		if(dwfilesz==dwRead)
		{
			dwFileSize=dwRead;	return TRUE;
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL GAFileStream::CreateWriteFile(CString filename, BYTE* bytefile, DWORD dwFileSize, DWORD dwMoveMethod)
{
	TCHAR fullpath[MAX_PATH];
	memset(&fullpath[0], 0, MAX_PATH);
	_stprintf_s(fullpath,MAX_PATH ,_T("%s"), filename);
	HANDLE hFile;
	hFile = CreateFile(fullpath,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if(hFile!=INVALID_HANDLE_VALUE)
	{
		DWORD dwWritten;
		DWORD dwfilesz = GetFileSize(hFile, NULL);
 		if(dwfilesz)
 		{
 			DWORD dwfilepointer = SetFilePointer(hFile, 0, NULL, dwMoveMethod);
 		}
		WriteFile(hFile, bytefile, dwFileSize,&dwWritten,NULL);
		CloseHandle(hFile);
		if(dwFileSize==dwWritten)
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
BOOL GAFileStream::DirectoryFileFind(CString filename, vecFileStreamString& filelist)
{
	HANDLE hFile;
	WIN32_FIND_DATA FindData;
	hFile = FindFirstFile(filename+_T("\\*.*"), &FindData);
	if(hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}
	do 
	{
		filelist.push_back(filename+_T("\\")+FindData.cFileName);
	} while (FindNextFile(hFile, &FindData));
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
CString GAFileStream::XOREncryper(CString packet, CString secretkey)
{
	CString encryp=_T("");
	for(int i = 0, k=0; i < packet.GetLength(); i++)
	{
		encryp+=(char)(packet.GetAt(i)^secretkey.GetAt(k));
		if(++k>secretkey.GetLength())
			k = 0;
	}
	return encryp;
}

//--------------------------------------------------------------
//|
//|에러 파일 출력 전역함수
//|
//---------------------------------------------------------------
void GAFileStream::ErrorWriteFile(CString ErrorString)
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	CString strtime=_T("");
	strtime.Format(_T("%s>> 날짜 : %d-%02d-%02d, 시간 : %02d시 %02d분 %02d초\r\n"),ErrorString, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond());
	GAFileStream::CreateWriteFile(MyName+_T(".log"),(BYTE*)strtime.GetBuffer(0), strtime.GetLength(), FILE_END);
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileMove(LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName)
{
	if(FileExist(lpExistingFileName) && FileExist(lpNewFileName))
	{
		DeleteFile(lpNewFileName);
	}
	return MoveFile(lpExistingFileName, lpNewFileName);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileDelete(LPCTSTR lpFileName)
{
	if(FileExist(lpFileName))
	{
		return DeleteFile(lpFileName);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//파일이 존재하는지 여부를 검사
//|
//---------------------------------------------------------------

BOOL GAFileStream::FileExist(LPCTSTR lpPathName)
{
	if(lpPathName == NULL)
		return FALSE;
	DWORD attr = ::GetFileAttributes(lpPathName);
	if(attr != 0xFFFFFFFFL)
	{
		return ((attr & FILE_ATTRIBUTE_DIRECTORY)==0);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//폴더가 존재하는지 여부를 검사
//|
//---------------------------------------------------------------

BOOL GAFileStream::FolderExist(LPCTSTR lpPathName)
{
	if(lpPathName == NULL)
		return FALSE;
	DWORD attr = ::GetFileAttributes(lpPathName);
	if(attr != 0xFFFFFFFFL)
	{
		return ((attr & FILE_ATTRIBUTE_DIRECTORY)!=0);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//폴더생성
//|
//---------------------------------------------------------------
BOOL GAFileStream::FolderMake(LPCTSTR lpPathName)
{
	if(FolderExist(lpPathName)==FALSE)
	{
		return CreateDirectory(lpPathName,NULL);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|//
//|
//---------------------------------------------------------------
CString GAFileStream::PathStripPath(CString& lpPathName)
{
	CString str = lpPathName;
	int pos = str.ReverseFind(_T('\\'));
	if(pos>0)
	{
		lpPathName = str.Mid(pos+1);
	}
	return lpPathName; 
}
//--------------------------------------------------------------
//|
//|//
//|
//---------------------------------------------------------------
LPTSTR GAFileStream::PathAppend(LPTSTR pszPath, LPCTSTR pMore, int MaxPathlen)
{
	int len = _tcslen(pszPath);
	if(len>0 && pszPath[len-1]==_T('\\'))
	{
		_tcscpy_s(&pszPath[len], MaxPathlen-len, pMore);	
	}
	else if(len>0)
	{
		pszPath[len]=_T('\\');
		_tcscpy_s(&pszPath[len+1], MaxPathlen-(len+1), pMore);	
	}
	else
	{
		memset(&pszPath[0], 0, MaxPathlen*sizeof(TCHAR));
		_tcscpy_s(&pszPath[0], MaxPathlen, pMore);	
	}
	return pszPath; 
}
//--------------------------------------------------------------
//|
//|//
//|
//---------------------------------------------------------------
LPTSTR GAFileStream::PathCombine(LPTSTR pszDest, LPCTSTR pszDir, LPCTSTR pszFile, int MaxDestlen)
{
	int dirlen =  _tcslen(pszDir);
	int filelen =  _tcslen(pszFile);
	memset(&pszDest[0], 0, MaxDestlen*sizeof(TCHAR));
	if(dirlen>0 && pszDir[dirlen-1]==_T('\\'))
	{
		_tcscpy_s(&pszDest[0], MaxDestlen, pszDir);	
		_tcscpy_s(&pszDest[dirlen], MaxDestlen-dirlen, pszFile);	
	}
	else if(dirlen>0)
	{
		_tcscpy_s(&pszDest[0], MaxDestlen, pszDir);	
		pszDest[dirlen]=_T('\\');
		_tcscpy_s(&pszDest[dirlen+1], MaxDestlen-(dirlen+1), pszFile);	
	}
	else  if(filelen>0)
	{
		_tcscpy_s(&pszDest[0], MaxDestlen, pszFile);	
	}
	return pszDest; 
}