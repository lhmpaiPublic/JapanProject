
#include "stdafx.h"
#include "WinceIni.h"

#ifdef WINCE

//
CWinceIni::CWinceIni()
{

}
//
CWinceIni::~CWinceIni()
{

}

                                                                                                         //스트링받을 버퍼, <= size
DWORD CWinceIni::GetPrivateProfileString(LPCTSTR lpAppName, LPCTSTR lpKeyName, CString& keydata,  LPCTSTR lpFileName)
{
	TCHAR ch;
	bool search = true;
	bool find = false;
	int state = 0;
	int idx = 0;
	TCHAR lpReturnedString[MAX_PATH];
	memset(&lpReturnedString, 0, MAX_PATH);
	FILE* fp;
	errno_t err = _tfopen_s(&fp, lpFileName, _T("rt"));

	if (fp == NULL)
		search = false;

	while (search && 1 == _ftscanf_s(fp, _T("%c"), &ch))
	{
		switch (state)
		{
		case 0:	// 첫글자
			if (ch == _T(';'))
				state = 10;	// 주석 넘기기
			else if (ch == _T('['))
			{
				idx = 0;
				lpReturnedString[0] = 0;
				state = 20;	// AppName 비교
			}
			break;

		case 10:
			if (ch == _T('\n'))
				state = 0;
			break;

		case 20:
			if (ch == _T(']'))
			{
				lpReturnedString[idx++] = 0;
				if (_tcscmp(lpReturnedString, lpAppName) == 0)
				{
					idx = 0;
					lpReturnedString[0] = 0;
					state = 30;
				}
				else
					state = 10;
			}
			else
				lpReturnedString[idx++] = ch;
			break;

		case 30:
			if (ch == _T('\n'))
				state = 31;
			break;
		case 31:
			if (ch == _T('['))
				search = false;
			else if (ch == _T(';'))
				state = 30;
			else
			{
				idx = 0;
				lpReturnedString[idx++] = ch;
				state = 32;
			}
			break;
		case 32:
			if (ch == _T('='))
			{
				lpReturnedString[idx++] = 0;
				if (_tcscmp(lpReturnedString, lpKeyName) == 0)
				{
					idx = 0;
					lpReturnedString[0] = 0;
					state = 40;
				}
				else
					state = 30;
			}
			else
				lpReturnedString[idx++] = ch;
			break;

		case 40:
			if (ch == _T('\n'))
			{
				lpReturnedString[idx++] = 0;
				search = false;
				find = true;
			}
			else
				lpReturnedString[idx++] = ch;
			break;
		}
	}
	if (find)
	{
		keydata = lpReturnedString;
	}
	if (fp != NULL)
		fclose(fp);

	return _tcslen(lpReturnedString);
}

BOOL CWinceIni::WritePrivateProfileString(LPCTSTR lpAppName, LPCTSTR lpKeyName, LPCTSTR lpString, LPCTSTR lpFileName)
{
	CString out;
	CString str;
	TCHAR ch;
	bool search = true;
	bool app = false;
	bool find = false;
	int state = 0;
	int idx = 0;
	FILE* fp;
	errno_t err = _tfopen_s(&fp, lpFileName, _T("wt"));

	if (fp == NULL)
		search = false;
	else
	{
		while (1 == _ftscanf_s(fp, _T("%c"), &ch))
			out += ch;
		fclose(fp);
	}

	for (int i = 0; search && i < out.GetLength(); i++)
	{
		ch = out[i];

		switch (state)
		{
		case 0:	// 첫글자
			if (ch == _T(';'))
				state = 10;	// 주석 넘기기
			else if (ch == _T('['))
			{
				idx = 0;
				str = _T("");
				state = 20;       // AppName 비교
			}
			break;

		case 10:
			if (ch == _T('\n'))
				state = 0;
			break;

		case 20:
			if (ch == _T(']'))
			{
				if (str.Compare(lpAppName) == 0)
				{
					idx = 0;
					str = _T("");
					state = 30;
					app = true;
				}
				else
					state = 10;
			}
			else
				str += ch;
			break;

		case 30:	// AppName이 일치한 후
			if (ch == _T('\n'))
				state = 31;
			break;
		case 31:
			if (ch == _T('['))
			{	// 다른 AppName이 시작한다면 여기에 삽입
				str.Format(_T("%s=%s\n"), lpKeyName, lpString);
				out.Insert(i, str);
				search = false;
				find = true;
			}
			else if (ch == _T(';'))
				state = 30;
			else
			{
				idx = 0;
				str += ch;
				state = 32;
			}
			break;
		case 32:
			if (ch == _T('='))
			{
				if (str.Compare(lpKeyName) == 0)
				{
					idx = 0;
					str = _T("");
					state = 40;
				}
				else
				{
					str = _T("");
					state = 30;
				}
			}
			else
				str += ch;
			break;

		case 40: // KeyName이 일치한 후
			if (ch == _T('\n'))
			{
				out.Delete(i - str.GetLength(), str.GetLength());
				out.Insert(i - str.GetLength(), lpString);
				search = false;
				find = true;
			}
			else
				str += ch;
			break;
		}
	}

	if (!find) // AppName도KeyName도찾지못했다면
	{
		if (out.GetLength() > 0)
		{
			ch = out[out.GetLength()-1];
			if (ch != _T('\n'))
				out += _T('\n');
		}
		if (!app)
		{
			str.Format(_T("[%s]\n"), lpAppName);
			out += str;
		}
		str.Format(_T("%s=%s\n"), lpKeyName, lpString);
		out += str;
	}

	err = _tfopen_s(&fp, lpFileName, _T("wt"));
	if (fp == NULL)
		return FALSE;

	_ftprintf(fp, out);
	fclose(fp);

	return TRUE;
}

#endif //WINCE