#ifndef __WINCEINI_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WINCEINI_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WINCE
class CWinceIni{
	CWinceIni();
	~CWinceIni();
	static DWORD GetPrivateProfileString(LPCTSTR lpAppName, LPCTSTR lpKeyName, LPCTSTR lpDefault, LPTSTR lpReturnedString, DWORD nSize, LPCTSTR lpFileName);
	static BOOL WritePrivateProfileString(LPCTSTR lpAppName, LPCTSTR lpKeyName, LPCTSTR lpString, LPCTSTR lpFileName);
};

#endif //WINCE
#endif //__WINCEINI_B7A15A9D01DC403996FC45F7F92F52D3_H__