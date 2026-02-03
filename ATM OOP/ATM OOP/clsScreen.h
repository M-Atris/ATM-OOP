#pragma once
#include <iostream>
#include "clsUtility.h"
#include "clsInputValidation.h"
#include "clsDate.h"
#include "clsClient.h"
#include "CurrentClient.h"
#include "ATMBalance.h"
#include <iomanip>
#include "clsTime.h"

using namespace std;

class clsScreen
{
private:
    static string _PrintDate()
    {
        clsDate Date;
        return Date.DateToString();
    }

    static string _ATM_Balance()
    {
        return to_string(ATM_Balance);
    }

    static string _PrintCurrentClientName()
    {
        return CurrentClint.FullName();
    }

    static string _PrintCurrentAccountNumber()
    {
        return CurrentClint.AccountNumber;
    }

    static string _Statuse(bool St)
    {
        if (St)
            return "Success";

        return "Failed";
    }

protected:

    static void _Print(clsClient Client)
    {
        cout << "\n\n\n" << clsUtility::ColorTextBlock(clsUtility::enRED, clsUtility::enYELLOW, "|", string(21, '-'), "|");
        cout << clsUtility::ColorText(clsUtility::enYELLOW, "\n>") << "     Client Card";
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      FirstName  : " << Client.FirstName;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      LastName   : " << Client.LastName;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Fullname   : " << Client.FullName();
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Email      : " << Client.Email;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Phone      : " << Client.Phone;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Acc.Number : " << Client.AccountNumber;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Password   : " << Client.PinCode;
        cout << clsUtility::ColorText(clsUtility::enRED, "\n|") << "      Balance    : " << Client.AccountBalance;
        cout << "\n" << clsUtility::ColorTextBlock(clsUtility::enRED, clsUtility::enYELLOW, "|", string(21, '-'), "|\n\n");
    }

    static void _PrintClientSummary(clsClient Client)
    {
        cout << "\n\n\n" << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", string(21, '-'), "|");
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, "\n>") << "     Client Card";
        cout << clsUtility::ColorText(clsUtility::enBLUE, "\n|") << "      Fullname   : " << Client.FullName();
        cout << clsUtility::ColorText(clsUtility::enBLUE, "\n|") << "      Acc.Number : " << Client.AccountNumber;
        cout << clsUtility::ColorText(clsUtility::enBLUE, "\n|") << "      Balance    : " << Client.AccountBalance;
        cout << "\n" << clsUtility::ColorTextBlock(clsUtility::enRED, clsUtility::enMAGENTA, "|", string(21, '-'), "|\n\n");
    }

    static void _Receipt(int Amount, string Type,bool Suc)
    {
        cout << clsUtility::ColorTextBlock(clsUtility::enBLUE,clsUtility::enMAGENTA , "|", string(40, '-'), "|") << endl;
        cout << "\t\tATM Receipt\n";
        cout << clsUtility::ColorTextBlock(clsUtility::enBLUE,clsUtility::enMAGENTA , "|", string(40, '-'), "|") << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Account Number    : " << _PrintCurrentAccountNumber() << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Client            : " << _PrintCurrentClientName() << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Date              : " << _PrintDate() << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Time              : " << clsTime::Time() << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Amount            : " <<  Amount << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Balance           : " <<  CurrentClint.AccountBalance << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Type              : " <<  Type << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Status            : " << _Statuse(Suc) << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << "Transaction ID    : " << CurrentClint.GetTransactionID() << endl;
        cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", string(40, '-'), "|") << endl << endl;
    }


	static void _DrawScreenHeader(string Title, string SubTitle = "",clsUtility::enColor Color = clsUtility::enBLUE, clsUtility::enColor Color2 = clsUtility::enMAGENTA)
	{
        cout << clsUtility::ColorTextBlock(Color, Color2, "|", string(118, '-'), "|") << endl;
        cout << "                                        " << Title <<  endl;
        
        if (SubTitle != "")
        {
            cout << "\t\t\t\t\t\t  " << SubTitle << endl;
        }
        cout << clsUtility::ColorTextBlock(Color, Color2, "|", string(118, '-'), "|") << endl;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << left << setw(45) << "Client : " + _PrintCurrentClientName();
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << left << setw(50) << "Date : " + _PrintDate() ;
        cout << clsUtility::ColorText(clsUtility::enMAGENTA, ">") << left << setw(45) << "ATM Balance : " + clsUtility::ColorText(clsUtility::enGREEN, _ATM_Balance()) << endl;
        cout << clsUtility::ColorTextBlock(Color, Color2, "|", string(118, '-'), "|") << endl;

	}

};

