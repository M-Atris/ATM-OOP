#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include <string>
#include "clsString.h"

class clsClient : public clsPerson
{

	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	short _TransactionID;

	static clsClient _GetEmptyClientObject()
	{
		return clsClient("", "", "", "", "", "", 0,0);
	}

	static clsClient  _ConvertClientRecoredToObject(string Line, string Seperetot = "#//#")
	{
		vector <string> vClDate;
		vClDate = clsString::Split(Line,Seperetot);
		return clsClient(vClDate[0], vClDate[1], vClDate[2], vClDate[3], vClDate[4], vClDate[5],stod(vClDate[6]),stoi(vClDate[7]));
	}

	static string _ConverClientObjectToRecorde(clsClient Client, string Seperetot = "#//#")
	{
		return Client.FirstName					+ Seperetot + 
			   Client.LastName					+ Seperetot +
			   Client.Email						+ Seperetot +
			   Client.Phone						+ Seperetot +
			   Client.AccountNumber				+ Seperetot + 
			   Client.PinCode					+ Seperetot + 
			   to_string(Client.AccountBalance) + Seperetot + 
			   to_string(Client.GetTransactionID());
	}

	static vector <clsClient>  _LoadClientsDateFromFile()
	{
		vector <clsClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsClient Client = _ConvertClientRecoredToObject(Line);
				vClients.push_back(Client);
			}
		}
		MyFile.close();
		return vClients;
	}

	static void _SaveClientDataToFile(vector <clsClient> vClients)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);
		if (MyFile.is_open())
		{
			for (clsClient C : vClients)
			{
				string Date = _ConverClientObjectToRecorde(C);
				MyFile << Date << endl;
			}
		}
		MyFile.close();
	}

	void _Save()
	{
		vector <clsClient> vClients = _LoadClientsDateFromFile();

		for (clsClient& C : vClients)
		{
			if (_AccountNumber == C.AccountNumber)
			{
				C = *this;
				break;
			}
		}
		_SaveClientDataToFile(vClients);
	}

public:

	clsClient(string FirstName,string LastName,string Email,string Phone,string AccountNumber,string PinCode,double AccountBalance,short TransactionID)
		    : clsPerson(FirstName, LastName, Email, Phone)
	{
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
		_TransactionID = TransactionID;
	}


	string GetAccountNumber()
	{
		return _AccountNumber;
	}
	string SetAccountNumber(string AccNum)
	{
		_AccountNumber = AccNum;
	}
	_declspec(property(get = GetAccountNumber, put = SetAccountNumber)) string AccountNumber;

	string GetPinCode()
	{
		return _PinCode;
	}
	string SetPinCode(string Pin)
	{
		_PinCode = Pin;
	}
	_declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	double GetAccountBalance()
	{
		return _AccountBalance;
	}
	double SetAccountBalance(double Balance)
	{
		_AccountBalance = Balance;
	}
	_declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double AccountBalance;

	short GetTransactionID()
	{
		return _TransactionID;
	}

	///////////////////////////////////////////////////////////////////////////////////////

	void AddTransactionID()
	{
		_TransactionID++;
		_Save();

	}

	bool IsEmpty()
	{
		return _AccountNumber == "";
	}

	void Deposit(double Amonut)
	{
		_AccountBalance += Amonut;
		_Save();
	}

	void Withdraw(double Amonut)
	{
		_AccountBalance -= Amonut;
		_Save();
	}

	static clsClient Find(string AccountNumber)
	{
		vector <clsClient> vClients = _LoadClientsDateFromFile();
		for (clsClient C : vClients)
		{
			if (AccountNumber == C.AccountNumber)
			{
				return C;
				break;
			}

		}
		return _GetEmptyClientObject();

	}

	static clsClient Find(string AccountNumber,string PinCode)
	{
		vector <clsClient> vClients = _LoadClientsDateFromFile();
		for (clsClient C : vClients)
		{
			if ((AccountNumber == C.AccountNumber) && (PinCode == C.PinCode))
			{
				return C;
				break;
			}

		}
		return _GetEmptyClientObject();

	}

	static bool IsExist(string AccountNumber)
	{
		clsClient C = Find(AccountNumber);
		return (!C.IsEmpty());
	}

	vector <clsClient> GetClietnsList()
	{
		return _LoadClientsDateFromFile();
	}
};

