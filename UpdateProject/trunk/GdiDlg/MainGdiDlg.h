
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


interface IImagingFactory;
interface IImage;

class CMainGdiDlg
{
	static enum UpdateFlage{
		updateflage_normal = 0x01,
		updateflage_update = 0x02,
		updateflage_waitting = 0x03,
		updateflage_excute = 0x04,
		updateflage_complete = 0x05
	};
	typedef struct _ExeBase
	{
		CString version;
		CString exe;
		CString exepath;
		CString webrooturl;
		CString webinfofile;
		CString downloadfolder;
		CString hostname;
		CString logurl;
		CString param;
		CString updatetime;
	}EXEBASE;
	EXEBASE ExeInfobase;
	//////////////////////////////////////////////////////////////////////////////////////////////

	CHttpApi httptest;

	CThread ProcCheckThread;
	//
	CThread UpdateThread;
	//
	static WORD updateflage;
	//////////////////////////////////////////////////////////////////////////////////////////////
	//------------ Process State Check ---------------------------//
	//COleDateTime execallTime;
	BOOL bProcExecute;
	BOOL bPostMessage;
	BOOL bUpdateExcute;

	//로컬 Update info 객체
	CMSXmlParser updatexmlinfo;
	//Web Update info 객체
	CMSXmlParser msxp;
	//Web Update clone하기 위한 객체
	CMSXmlParser xmlclone;

	HWND hWnd;
	UINT backimageid;
	CString backText;
	int updateint;

	//10분 단위로 페이지 호출(프로세서가 살아있는가를 체크)
	DWORD dwDidCheckTime;

	//Update를 일정한 시간 마다 접속한다
	DWORD dwUpdateCheckTime;

public:
	//컴퓨터 네임
	static CString PCName;
	//
	static CString ExeLocalPath;
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	
	//--------------------------------------------------------------
	//|
	//|
	//|
	//---------------------------------------------------------------
	//=================스래드 함수===========================//
	void ProcCheckLoopFunction();

	static DWORD WINAPI ProcCheckProcess(LPVOID lpArg);

	void UpdateLoopFunction();

	static DWORD WINAPI UpdateProcess(LPVOID lpArg);
	//======================================================//
	//			일반 함수
	//======================================================//
	//이미지 위에 텍스트 쓰기
	void DrawWhiteText(CDC* pDC);
	//컴퓨터 네임 가져오기
	BOOL GetLocalIPAddr();

	//////////////////////////////////////////////////////////////////////////////////////////////
	//------------ Web Update ---------------------------//
	//초기화
	BOOL initUpdate();
	//업데이트 파일을 재 로딩(업데이트 완료 시 정보파일이 업데이트 될 경우 생각)
	BOOL ReLoadUpdateFile();
	//정보 파일 체크 및 파일 다운로드
	//
	BOOL UpdateFileDownload();
	//
	BOOL FileDownload(CString downloadlist);

	//
	BOOL UpdateFile();
	//
	BOOL UpdateDeleteFile(CString updatelist);
	//
	BOOL UpdateAddFile(CString updatelist);
	//
	BOOL UpdateChangeFile(CString updatelist);

	//------------ Process State Check ---------------------------//
	//실행 DID 프로세서가 정상작동 상태 감시
	void FindProcess();
	//실행 DID 프로세서를 실행 시킨다
	BOOL ActiveExe(LPCTSTR ex);

	//=======================================================//
	//======================================================//
	//			변수
	//======================================================//
	//IImagingFactory* pImgFactory;

	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//클래스에 있는 객체 메모리 해제
	virtual void Release();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//배경 그리기 함수
	virtual BOOL EraseBkgnd(CDCHandle dc);
	//Dlg 그리기 함수
	virtual void DrawPaint();
	//Main dlg call message
	virtual BOOL MainDlgCallMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	//=======================================================//
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
