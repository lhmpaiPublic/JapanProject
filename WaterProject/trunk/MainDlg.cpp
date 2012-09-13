// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MainDlg.h"
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}

BOOL CMainDlg::OnIdle()
{
	return FALSE;
}

LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	ShowCursor(FALSE);
	// center the dialog on the screen
	CenterWindow();

	//CDebugDlg::GetDebug();
	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);

	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);

	UIAddChildWindowContainer(m_hWnd);
	//메인 초기화 함수
	maingdi.initDlg(m_hWnd);
	//CDebugDlg::WriteDebug(_T("S"));
	return TRUE;
}
//--------------------------------------------------------------
//|
//|객체 소멸 함수
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	pLoop->RemoveIdleHandler(this);
	//=============================================
	//  MainGid Class 객체 파괴함수
	//=============================================
	maingdi.Release();
	//|=============================================
	//|디버그 출력 창을 제일 나중에 종료한다
	//|==================================================
	CDebugDlg::ReleaseDebug();
	if(TaskbarShow != SW_SHOW)
	{
		// Hide the task bar
		CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
		if(pTaskBar && ::IsWindow(pTaskBar))
		{
			TaskbarShow = SW_SHOW;
			pTaskBar.ShowWindow(SW_SHOW);
		}
	}
	return 0;
}
LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	CloseDialog(wID);
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CMainDlg::OnEraseBkgnd(CDCHandle dc)
{
	return maingdi.EraseBkgnd(dc);
}
//--------------------------------------------------------------
//|
//|그리기 함수
//|
//---------------------------------------------------------------
void CMainDlg::OnPaint(CDCHandle dc)
{
	// 여기서 뭔가를 실제로 그려준다.
	maingdi.DrawPaint();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.ButtonClickedMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnChargeButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.ChargeButtonClickedMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnManagerModeButtonClickedEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.ManagerModeButtonClickedMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnDlgActiveMsgEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.DlgActiveMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnWaterErrorPopEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.WaterErrorPopMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnChargeErrorPopEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(maingdi.ChargeErrorPopMessage(uMsg,wParam)==FALSE)
		SetMsgHandled(FALSE);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|Task bar Set Event
//|
//---------------------------------------------------------------
LRESULT CMainDlg::OnTaskbarSetEvent(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	switch (wParam)
	{
	case 0:
		{
			switch (TaskbarShow)
			{
			case SW_HIDE:
				{
					// Hide the task bar
					CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
					if(pTaskBar && ::IsWindow(pTaskBar))
					{
						TaskbarShow = SW_SHOW;
						pTaskBar.ShowWindow(TaskbarShow);
					}
				}
				break;
			case SW_SHOW:
				{
					// Hide the task bar
					CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
					if(pTaskBar && ::IsWindow(pTaskBar))
					{
						TaskbarShow = SW_HIDE;
						pTaskBar.ShowWindow(TaskbarShow);
					}
				}
				break;
			}
		}break;
	case 1:
		{
			if(TaskbarShow != SW_HIDE)
			{
				// Hide the task bar
				CWindow pTaskBar = ::FindWindow(_T("HHTaskBar"), _T(""));
				if(pTaskBar && ::IsWindow(pTaskBar))
				{
					TaskbarShow = SW_HIDE;
					pTaskBar.ShowWindow(SW_HIDE);
				}
			}
		}break;
	}
	return S_OK;
}