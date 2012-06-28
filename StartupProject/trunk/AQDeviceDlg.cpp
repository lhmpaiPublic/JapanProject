
// AQDeviceDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "AQDevice.h"
#include "AQDeviceDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CString SamCmdListString[]=
{
	"5F8AC2D2DC870D71091C6A02595F999B"
};
// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CAQDeviceDlg 대화 상자




CAQDeviceDlg::CAQDeviceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAQDeviceDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAQDeviceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_POLLINGTYPE, m_PollingType);
	DDX_Control(pDX, IDC_COMBO_POLLINGREADERKIND, m_PollingReaderKind);
	DDX_Control(pDX, IDC_LIST1, m_DataPrint);
	DDX_Control(pDX, IDC_COMBO_PARAMETER, m_getParametervalue);
}

BEGIN_MESSAGE_MAP(CAQDeviceDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUT_POLLINGSTART, &CAQDeviceDlg::OnBnClickedButPollingstart)
	ON_BN_CLICKED(IDC_BUT_POLLINGSTOP, &CAQDeviceDlg::OnBnClickedButPollingstop)
	ON_BN_CLICKED(IDC_BUT_NDEFDATAWRITE, &CAQDeviceDlg::OnBnClickedButNdefdatawrite)
	ON_BN_CLICKED(IDC_BUT_SAMCOUNT, &CAQDeviceDlg::OnBnClickedButSamcount)
	ON_BN_CLICKED(IDC_BUT_AQSAMAUTH, &CAQDeviceDlg::OnBnClickedButAqsamauth)
	ON_BN_CLICKED(IDC_BUT_GETPARAMETER, &CAQDeviceDlg::OnBnClickedButGetparameter)
END_MESSAGE_MAP()


// CAQDeviceDlg 메시지 처리기

BOOL CAQDeviceDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	bAQStart = AQDevice.initAQNFC(this);

	switch(bAQStart)
	{
	case CAQCmdFormat::Any_Ok:
		{
			DebugWrite(_T("NFC Ok"));
			char versionbuff[20];
			int versionlen = 20;
			memset(&versionbuff[0], 0, 20);
			AQDevice.AQDeviceVersion((byte*)&versionbuff[0], versionlen);
			CString str;
			str.Format("버전:%s",versionbuff);
			SetWindowText(str);
		}
		break;
	case CAQCmdFormat::Any_E_NotNfcOpen:
		{
			DebugWrite(_T("NFC Open Error"));
		}
		break;
	case CAQCmdFormat::Any_E_NotSerialPort:
		{
			DebugWrite(_T("Serial Potr Error"));
		}
		break;
	}

	m_PollingType.SetItemHeight(-1,25);
	m_PollingType.AddString("Reader Mode");
	m_PollingType.AddString("P2p Mode");
	m_PollingType.AddString("Card Mode");
	m_PollingType.SetCurSel(0);

	m_PollingReaderKind.SetItemHeight(-1,25);
	m_PollingReaderKind.AddString("Reader_TypeA");
	m_PollingReaderKind.AddString("Reader_TypeB");
	m_PollingReaderKind.AddString("Reader_Felica212");
	m_PollingReaderKind.AddString("Reader_Felica424");
	m_PollingReaderKind.AddString("Reader_Iso15693");
	m_PollingReaderKind.SetCurSel(0);

	m_getParametervalue.SetItemHeight(-1,25);
	m_getParametervalue.AddString("getparametercmdreader_typea_dataratemax");
	m_getParametervalue.AddString("getparametercmdreader_typea_uid");
	m_getParametervalue.AddString("getparametercmdreader_typea_sak");
	m_getParametervalue.AddString("getparametercmdreader_typea_atqa");
	m_getParametervalue.AddString("getparametercmdreader_typea_aplicationdata");
	m_getParametervalue.AddString("getparametercmdreader_typea_fwisfgt");
	m_getParametervalue.AddString("getparametercmdreader_typeb_higherlayerresponse");
	m_getParametervalue.AddString("getparametercmdreader_typeb_afi");
	m_getParametervalue.AddString("getparametercmdreader_typeb_pup");
	m_getParametervalue.AddString("getparametercmdreader_typeb_applicationdata");
	m_getParametervalue.AddString("getparametercmdreader_typeb_higherlayerdata");
	m_getParametervalue.AddString("getparametercmdreader_pelica_systemcode");
	m_getParametervalue.AddString("getparametercmdreader_pelica_polreqsyscode");
	m_getParametervalue.AddString("getparametercmdreader_pelica_currentidm");
	m_getParametervalue.AddString("getparametercmdreader_pelica_currentpmm");
	m_getParametervalue.SetCurSel(0);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CAQDeviceDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CAQDeviceDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CAQDeviceDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CAQDeviceDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bAQStart==CAQCmdFormat::Any_Ok)
		AQDevice.ReleaseInstance();
}

DWORD WINAPI CAQDeviceDlg::ReaderEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->ReaderEventMessage(readkind, eventdata, eventdatalen);
}
//byte FelicaData[]={0x00, 0xFF, 0xFF, 0x01, 0x00};
byte FelicaData[]={0xFF, 0x00, 0x06, 0x00, 0xFF, 0xFF, 0x01, 0x00};
DWORD  CAQDeviceDlg::ReaderEventMessage(CAQCmdFormat::AQEventReaderKind readkind, byte* eventdata, int eventdatalen)
{
	switch(readkind)
	{
	case CAQCmdFormat::TargetDiscovered:
		{
			DebugWrite(_T("Card Detect"));
			CAQCmdFormat::ReaderModeDiscovered targettype = (CAQCmdFormat::ReaderModeDiscovered)eventdata[0];
			switch(targettype)
			{
			case CAQCmdFormat::TypeA:
				{
				}break;
			case CAQCmdFormat::MifareEtcTag:
				{
				}break;
			case CAQCmdFormat::Mifare1k4k:
				{
										
				}break;
			case CAQCmdFormat::TypeB:
				{

				}break;
			case CAQCmdFormat::Felica:
				{
					CString cmdData;
					int recvlen=MAX_COMMANDDATA;
					byte cmdRecvData[MAX_COMMANDDATA];
					DebugWrite(_T("Felica Card Detect"));
					//CAQCmdFormat::AQErrorCode error = AQDevice.FELICACmdResp(CAQCmdFormat::felicacmd_cmd, FelicaData, 5, &cmdRecvData[0], recvlen);
					CAQCmdFormat::AQErrorCode error = AQDevice.FELICACmdResp(CAQCmdFormat::felicacmd_raw, FelicaData, 8, &cmdRecvData[0], recvlen);
					if(error==CAQCmdFormat::Any_Ok)
					{
						CString str;
						str.Format("Resp Data : %s", byteToHexbyteValue(cmdRecvData, recvlen));
						DebugWrite(str);
					}
					else
					{
						DebugWrite(_T("Felicafaile"));
					}
				}break;
			case CAQCmdFormat::Iso15693:
				{
					
				}break;
			}
		}break;
	case CAQCmdFormat::TargetEventLost:
		{
			DebugWrite(_T("Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::P2pEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->P2pEventMessage(p2pkind, eventdata, eventdatalen);
}
DWORD  CAQDeviceDlg::P2pEventMessage(CAQCmdFormat::AQEventP2PKind p2pkind, byte* eventdata, int eventdatalen)
{
	switch(p2pkind)
	{
	case CAQCmdFormat::NfcActivated:
		{
			DebugWrite(_T("NfcActivated"));
		}break;
	case CAQCmdFormat::NfcDeactivated:
		{
			DebugWrite(_T("NfcDeactivated"));
		}break;
	case CAQCmdFormat::NfcReciveData:
		{
			DebugWrite(_T("P2p Data Recive"));
		}break;
	case CAQCmdFormat::NfcNppData:
		{
			DebugWrite(_T("NfcNppData Mode"));
		}break;
	case CAQCmdFormat::Llcp_Activated:
		{
			DebugWrite(_T("P2p Card Detect"));
		}break;
	case CAQCmdFormat::Llcp_DeActivated:
		{
			DebugWrite(_T("P2p Card Lost"));
		}break;
	}
	return 0;
}
DWORD WINAPI CAQDeviceDlg::CardEventFunc(LPVOID lpThreadParameter, CAQCmdFormat::AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	CAQDeviceDlg* mdlg = (CAQDeviceDlg*)lpThreadParameter;
	return mdlg->CardEventMessage(cardkind, eventdata, eventdatalen);
}
int countsam = 0;
DWORD  CAQDeviceDlg::CardEventMessage(CAQCmdFormat::AQEventCardKind cardkind, byte* eventdata, int eventdatalen)
{
	switch(cardkind)
	{
	case CAQCmdFormat::FieldOn:
		{
			DebugWrite(_T("Card Detect"));
		}break;
	case CAQCmdFormat::CardDeactivated:
		{
			DebugWrite(_T("CardDeactivated"));
		}break;
	case CAQCmdFormat::CardActivated:
		{
			DebugWrite(_T("CardActivated"));
		}break;
	case CAQCmdFormat::FieldOff:
		{
			DebugWrite(_T("Card Lost"));
		}break;
	case CAQCmdFormat::Transaction:
		{
			DebugWrite(_T("Card data Transfer Complet"));
		}break;
	}
	return 0;
}
void CAQDeviceDlg::OnBnClickedButPollingstart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(bAQStart!=CAQCmdFormat::Any_Ok)
		return;
	switch(m_PollingType.GetCurSel())
	{
		//card mode
	case 0:
		{
			//Call back Function Setting
			CAQCmdFormat::AQPollingReaderType ReaderType;
			switch(m_PollingReaderKind.GetCurSel())
			{
			case 0: ReaderType = CAQCmdFormat::Reader_TypeA;
				break;
			case 1: ReaderType = CAQCmdFormat::Reader_TypeB;
				break;
			case 2: 
			case 3:ReaderType =(CAQCmdFormat::AQPollingReaderType) (CAQCmdFormat::Reader_Felica212|CAQCmdFormat::Reader_Felica424);
				break;
			case 4: ReaderType = CAQCmdFormat::Reader_Iso15693;
				break;
			}
			if(AQDevice.SetNFCReaderMode(ReaderEventFunc, ReaderType)==CAQCmdFormat::Any_Ok)
			{
				DebugWrite(_T("Reader Mode Start Ok"));
			}
		}
		break;
		//p2p mode
	case 1:
		{
			//Call back Function Setting
			if(AQDevice.SetNFCP2PMode(P2pEventFunc)==CAQCmdFormat::Any_Ok)
			{
				DebugWrite(_T("P2p Mode Start Ok"));
				////P2p Receive Call back Func NfcReciveData
				//AQDevice.NPPServer;
				////P2p Send 
				//AQDevice.NPPClient;
			}
		}
		break;
	case 2:
		{
			//Call back Function Setting
			if(AQDevice.SetNFCCardMode(CardEventFunc)==CAQCmdFormat::Any_Ok)
			{
				DebugWrite(_T("Card Mode Start Ok"));
				//Card Mode Ok
				////Ndef data Write kind Function
				//AQDevice.NDEFDataWrite;
			}
		}
		break;
	}
	
}

void CAQDeviceDlg::OnBnClickedButPollingstop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AQDevice.PollingStop();
	DebugWrite(_T("Mode Stop"));
}

void CAQDeviceDlg::OnBnClickedButNdefdatawrite()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString googleuri = "http://www.google.co.kr";
	//AQDevice.NDEFDataWrite((byte*)googleuri.GetBuffer(), googleuri.GetLength());
	CAQCmdFormat::AQErrorCode error = AQDevice.ActiveUriDataWrite(CAQCmdFormat::header_full, (byte*)googleuri.GetBuffer() , googleuri.GetLength());
	switch(error)
	{
	case CAQCmdFormat::Any_Ok:DebugWrite(_T("write ok"));
		break;
	case CAQCmdFormat::Any_E_SamCount:DebugWrite(_T("Sam Count!!"));
		break;
	case CAQCmdFormat::Any_E_SamExpired:DebugWrite(_T("Sam Expired!!"));
		break;
	case CAQCmdFormat::Any_E_SamLicense:DebugWrite(_T("Sam License!!"));
		break;
	case CAQCmdFormat::Any_E_SamInvalid:DebugWrite(_T("Sam Invalid!!"));
		break;
	case CAQCmdFormat::Any_E_SamEmpty:DebugWrite(_T("Sam Empty!!"));
		break;
	case CAQCmdFormat::Any_E_SamInvalidLicense:DebugWrite(_T("Sam License Invalid!!"));
		break;
	}
}
void CAQDeviceDlg::OnBnClickedButSamcount()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int samcount=0;
	CAQCmdFormat::AQErrorCode error = AQDevice.GetSamCount(1, samcount);
	CString str;
	str.Format("SAM Count : %X", (DWORD)samcount);
	DebugWrite(str);
}

void CAQDeviceDlg::OnBnClickedButAqsamauth()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString cmdData;
	int cmdBytelen=MAX_PATH;
	int recvlen=MAX_PATH;
	byte cmdByteData[MAX_PATH];
	byte cmdRecvData[MAX_PATH];
	CAQCmdFormat::AQErrorCode error = AQDevice.AQAuthSamInit(cmdRecvData, recvlen);
	if(error==CAQCmdFormat::Any_Ok)
	{
		CString str;
		str.Format("Resp Data : %s", byteToHexbyteValue(cmdRecvData, recvlen));
		DebugWrite(str);
		cmdBytelen = ChangeHexCord(SamCmdListString[0], &cmdByteData[0], cmdBytelen);
		CAQCmdFormat::AQErrorCode error = AQDevice.AQAuthVerify(&cmdByteData[0], cmdBytelen, cmdRecvData, recvlen);
		if(error==CAQCmdFormat::Any_Ok)
		{
			str="";
			str.Format("Resp Data : %s", byteToHexbyteValue(cmdRecvData, recvlen));
			DebugWrite(str);
		}
	}
}
static char hexChar[] = {
	0x30 , 0x31 , 0x32 , 0x33 ,
	0x34 , 0x35 , 0x36 , 0x37 ,
	0x38 , 0x39 , 0x41 , 0x42 ,
	0x43 , 0x44 , 0x45 , 0x46 
};
CString CAQDeviceDlg::byteToHexbyteValue(byte* data, int len) 
{
	CString hex="";
	for (int i = 0, h = 0; i < len; i++, h+=2) {
		hex += hexChar[(data[i]&0xF0)>>4];
		hex += hexChar[(data[i]&0x0F)];
	}
	return hex;
}
//--------------------------------------------------------------
//|
//|스트링2바이트의값을 BYTE핵사 값으로 변환한다
//|
//---------------------------------------------------------------
int  CAQDeviceDlg::ChangeHexCord(CString data, BYTE* hex, int maxlen)
{
	memset(hex, 0, maxlen);
	int dwtransLen=data.GetLength()/2;
	for(int i = 0 ; i < dwtransLen ; i++ )
	{
		hex[i] = (((BYTE)data.GetAt(i*2)) & 0x0F) << 4;

		if( (BYTE)data.GetAt(i*2) > 0x39 )
			hex[i] += 0x90;

		hex[i] |= ((BYTE)data.GetAt(i*2+1)) & 0x0F;

		if( (BYTE)data.GetAt(i*2+1) > 0x39 )
			hex[i] += 0x09;
	}
	return dwtransLen;
}
//--------------------------------------------------------------
//|
//|디버그 출력
//|
//---------------------------------------------------------------
void  CAQDeviceDlg::DebugWrite(CString data)
{
	m_DataPrint.AddString(data);
	int count = m_DataPrint.GetCount();
	m_DataPrint.SetCurSel(m_DataPrint.GetCount()-1);
}
void CAQDeviceDlg::OnBnClickedButGetparameter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString str;
	int recvlen=MAX_PATH;
	byte cmdRecvData[MAX_PATH];
	CAQCmdFormat::GetParameterCmdType param;
	switch (m_getParametervalue.GetCurSel())
	{
	case 0: param = CAQCmdFormat::getparametercmdreader_typea_dataratemax; break;
	case 1: param = CAQCmdFormat::getparametercmdreader_typea_uid; break;
	case 2: param = CAQCmdFormat::getparametercmdreader_typea_sak; break;
	case 3: param = CAQCmdFormat::getparametercmdreader_typea_atqa; break;
	case 4: param = CAQCmdFormat::getparametercmdreader_typea_aplicationdata; break;
	case 5: param = CAQCmdFormat::getparametercmdreader_typea_fwisfgt; break;
	case 6: param = CAQCmdFormat::getparametercmdreader_typeb_pup; break;
	case 7: param = CAQCmdFormat::getparametercmdreader_typeb_applicationdata; break;
	case 8: param = CAQCmdFormat::getparametercmdreader_typeb_higherlayerdata; break;
	case 9: param = CAQCmdFormat::getparametercmdreader_pelica_systemcode; break;
	case 10: param = CAQCmdFormat::getparametercmdreader_pelica_polreqsyscode; break;
	case 11: param = CAQCmdFormat::getparametercmdreader_pelica_currentidm; break;
	case 12: param = CAQCmdFormat::getparametercmdreader_pelica_currentpmm; break;
	}
	CAQCmdFormat::AQErrorCode error = AQDevice.GetParameter(param, cmdRecvData, recvlen);
	if(error==CAQCmdFormat::Any_Ok)
	{
		str="";
		str.Format("Resp Data : %s", byteToHexbyteValue(cmdRecvData, recvlen));
		DebugWrite(str);
	}
}
