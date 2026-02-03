#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsDate.h"
#include "clsTime.h"
#include "ATMBalance.h"
#include "CurrentClient.h"

class clsReceipt
{

	string _AccountNumber;
	string _ClientName;
	string _Date;
	string _Time;
	int _Amount;
	double _Balance;
	string _OpType;
	bool _IsSuccess;
	short _TransactionID;



	static bool IsSuccessFromRecorde(string Line)
	{
		return Line == "1" ;
	}

	static clsReceipt  _ConvertReceiptRecoredToObject(string Line, string Seperetot = "#//#")
	{
		vector <string> vRecDate;
		vRecDate = clsString::Split(Line, Seperetot);
		return clsReceipt(vRecDate[0], vRecDate[1], vRecDate[2], vRecDate[3], stoi(vRecDate[4]), stod(vRecDate[5]), vRecDate[6], IsSuccessFromRecorde(vRecDate[7]), stoi(vRecDate[8]));
	}

	static string _ConverReceiptObjectToRecorde(clsReceipt Receipt, string Seperetot = "#//#")
	{
		return   Receipt._AccountNumber + Seperetot +
			Receipt._ClientName + Seperetot +
			Receipt._Date + Seperetot +
			Receipt._Time + Seperetot +
			to_string(Receipt._Amount) + Seperetot +
			to_string(Receipt._Balance) + Seperetot +
			Receipt._OpType + Seperetot +
			to_string(Receipt._IsSuccess) + Seperetot +
			to_string(Receipt._TransactionID);
	}

	static vector <clsReceipt>  _LoadReceiptsDateFromFile()
	{
		vector <clsReceipt> vReceipts;
		fstream MyFile;
		MyFile.open("ReceiptsLogs.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsReceipt Receipt = _ConvertReceiptRecoredToObject(Line);
				vReceipts.push_back(Receipt);
			}
		}
		MyFile.close();
		return vReceipts;
	}

	void _Save()
	{
		fstream Myfile;
		Myfile.open("ReceiptsLogs.txt", ios::app);

		if (Myfile.is_open())
		{
			string DataLine;
			DataLine = _ConverReceiptObjectToRecorde(*this);
			Myfile << DataLine << endl;
			Myfile.close();
		}

	}


public:

	clsReceipt(string AccountNumber, string ClientName, string Date, string Time, int Amount, double Balance, string OpType, bool IsSuccess, short TransactionID)
		:_AccountNumber(AccountNumber), _ClientName(ClientName), _Date(Date), _Time(Time), _Amount(Amount), _Balance(Balance), _OpType(OpType), _IsSuccess(IsSuccess) , _TransactionID(TransactionID)
	{
		_Save();
	}






};

