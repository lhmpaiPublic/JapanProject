#ifndef __LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CLogFile
{
	BYTE SampleLogfile[BUFFSIZE_1024];
	DWORD SampleLogfilelen;
public:
	enum LogHeaderPoint{
		header_samplepoint = 0x0020,
		header_startsign = 0x0001,
		header_terminalcode = 0x020A,
		header_recordnumber = 0x0D06,
		header_terminalversion = 0x140A
	};
	enum LogDataPoint{
		data_samplepoint = 0x208D,
		data_usedate = 0x000C,
		data_membershipnumber = 0x0D0C,
		data_servicecode = 0x1A06,
		data_amountsale = 0x2108,
		data_pointsale = 0x2A06,
		data_pointbea = 0x3106,
		data_pointrecovery = 0x3806,
		data_pointspecial = 0x3F06,
		data_pointnew = 0x4606,
		data_pointaccumulated = 0x4D07,
		data_pointexchange = 0x5506,
		data_frequencyuse = 0x5C05,
		data_previoususedate = 0x6206,
		data_validdate = 0x6906,
		data_accumulatedsale = 0x7006,
		data_taxdiscriminate = 0x7701,
		data_correctiondiscriminamte = 0x7901,
		data_dealdiscriminate = 0x7B01,
		data_renewalperioddiscriminate = 0x7D01,
		data_rankdiscriminate = 0x7F01,
		data_membercontrastdiscriminate = 0x8101,
		data_namecontrastdiscriminate = 0x8301,
		data_recordnumber = 0x8506
	};
	//持失切
	CLogFile(void);
	//社瑚切
	~CLogFile(void);
	//
	BOOL FileWrite(HANDLE hFile, const byte *szData, int szDatalen, DWORD dwMoveMethod);
	//
	BOOL initLogFile();
	//
	BOOL SampleLogUpdate(BOOL bReset=FALSE);
	//
	BOOL WaterSaleLogWrite(int Usepoint);
	//
	BOOL ChargeLogWrite(int Chargepoint, BOOL bCharge=TRUE);

};

#endif //__LOGFILE_B7A15A9D01DC403996FC45F7F92F52D3_H__