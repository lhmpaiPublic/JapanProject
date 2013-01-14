
#ifndef __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _GAFILESTREAM  GAFileStream
typedef vector<CString> vecFileStreamString;
class GAFileStream
{
public:
	//생성자
	GAFileStream(void);
	//소멸자
	~GAFileStream(void);
	static BOOL CreateLineReadFile(CString filename, vecFileStreamString& vecfile);
	static BOOL CreateLineWriteFile(CString filename, vecFileStreamString& vecfile);
	static BOOL CreateFEFFWriteFile(CString filename, LPTSTR file);
	static BOOL CreateReadFile(CString filename, BYTE* bytefile, DWORD& dwFileSize);
	static BOOL CreateWriteFile(CString filename, BYTE* bytefile, DWORD dwFileSize, DWORD dwMoveMethod=FILE_END);
	//특정 디렉토리 파일 목록
	static BOOL DirectoryFileFind(CString filename, vecFileStreamString& filelist);
	//암호화해서 저장
	static CString XOREncryper(CString packet, CString secretkey);
	//에러 파일 출력 전역함수
	static void ErrorWriteFile(CString ErrorString);


	//
	static BOOL FileMove(LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName);

	static BOOL FileDelete(LPCTSTR lpFileName);

	static BOOL FileExist(LPCTSTR lpPathName);

	static BOOL FolderExist(LPCTSTR lpPathName);

	static BOOL FolderMake(LPCTSTR lpPathName);
	//
	static CString PathStripPath(CString& lpPathName);
	//
	static LPTSTR PathAppend(LPTSTR pszPath,LPCTSTR pMore, int MaxPathlen=MAX_PATH);
	//
	static LPTSTR PathCombine(LPTSTR pszDest, LPCTSTR pszDir, LPCTSTR pszFile, int MaxDestlen=MAX_PATH);
};
#endif// __GAFILESTREAM_B7A15A9D01DC403996FC45F7F92F52D3_H__
