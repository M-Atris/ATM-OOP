#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "clsInputValidation.h"
#include "CurrentClient.h"
#include "ATMBalance.h"
#include "clsReceipt.h"


class clsQuickWithdrawScreen : protected clsScreen
{

	enum enWithDrawOptions {
		e20 = 1, e50 = 2, e100 = 3,
		e200 = 4, e400 = 5 , e600 = 6, e800 = 7,e1000 = 8,eExit = 9
	};

	static short _ReadOption()
	{
		cout << "Choose withdrawal amount or Exit:" << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "1,9", "] : ");
		short Choice = clsInputValidation::ReadNumberBetween<short>(1, 9);
		return Choice;
	}

	static void _QuickWithdrawChoices()
	{

		cout << "\n\n";
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", ">") << clsUtility::ColorTextBlock(clsUtility::enMAGENTA, clsUtility::enBLUE, string(37,'-'), "|") << endl;

		cout << clsUtility::ColorText(clsUtility::enBLUE, "|");
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "\t[", "1", "]");
		cout << " 20          ";
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "2", "]");
		cout << " 50         " <<clsUtility::ColorText(clsUtility::enBLUE, "|") << endl;


		cout << clsUtility::ColorText(clsUtility::enBLUE, "|");
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "\t[", "3", "]");
		cout << " 100 \t";
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "4", "]");
		cout << " 200        " << clsUtility::ColorText(clsUtility::enBLUE, "|") << endl;

		cout << clsUtility::ColorText(clsUtility::enBLUE, "|");
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "\t[", "5", "]");
		cout << " 400 \t";
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "6", "]");
		cout << " 600        " << clsUtility::ColorText(clsUtility::enBLUE, "|") << endl;

		cout << clsUtility::ColorText(clsUtility::enBLUE, "|");
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "\t[", "7", "]");
		cout << " 800 \t";
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "8", "]");
		cout << " 1000       " << clsUtility::ColorText(clsUtility::enBLUE, "|") << endl;

		cout << clsUtility::ColorText(clsUtility::enBLUE, "|");
		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "\t      [", "9", "]");
		cout << " Exit                 " <<clsUtility::ColorText(clsUtility::enBLUE, "|") << endl;

		cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", ">") << clsUtility::ColorTextBlock(clsUtility::enMAGENTA, clsUtility::enBLUE, string(37, '-'), "|") << endl;
		cout << "Your Balance Is : " << clsUtility::ColorText(clsUtility::enGREEN, "$ " + to_string(CurrentClint.AccountBalance)) << endl;

	}

	static void _PerformWithdraw(enWithDrawOptions Option)
	{
		int Amounts[] = { 0,20,50,100,200,400,600,800,1000 };
		_Results(Amounts[static_cast<int>(Option)]);

	}

	static void _Results(int Amount)
	{
		CurrentClint.AddTransactionID();

		if(ATM_Balance >= Amount)
		{
			if (CurrentClint.AccountBalance >= Amount)
			{
				cout << clsUtility::ColorTextBlock(clsUtility::enWHITE, clsUtility::enGREEN, "\nWirhdraw of ", "$" + to_string(Amount), " completed successfully.\n");

				cout << "\nBalance before Wirhdraw : " << clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance)) << endl;
				CurrentClint.Withdraw(Amount);
				ATM_Balance -= Amount;
				cout << "\nBalance Aftre Wirhdraw : " << clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance)) << endl;
				_Receipt(Amount, "Quick Wirhdraw", true);
				clsReceipt Rr(CurrentClint.AccountNumber, CurrentClint.FullName(), clsDate::GetDate(), clsTime::Time(), Amount, CurrentClint.AccountBalance, "Quick Wirhdraw", true, CurrentClint.GetTransactionID());

				return;
			}
			else
				cout << clsUtility::ColorText(clsUtility::enRED, "Your Balance Out of Cash. Withdrawal canceled.\n");

		}
		else
		{
			cout << clsUtility::ColorText(clsUtility::enRED, "ATM Out of Cash. Withdrawal canceled.\n");

			

		}
		_Receipt(Amount, "Quick Wirhdraw", false);
		clsReceipt Rr(CurrentClint.AccountNumber, CurrentClint.FullName(), clsDate::GetDate(), clsTime::Time(), Amount, CurrentClint.AccountBalance, "Quick Wirhdraw", false, CurrentClint.GetTransactionID());

	}

	static void _Withdraw()
	{

		short Choise = _ReadOption();

		if(Choise != 9)
		{
			if (clsInputValidation::YesOrNo("\nConfirm Withdraw ? [Y/N] : "))
			{
				_PerformWithdraw(enWithDrawOptions(Choise));
					
			}
			else
				cout << clsUtility::ColorText(clsUtility::enRED, "Withdrawal canceled.");
		}


	}


public:
	static void ShowQuickWithdrawScreen()
	{
		do
		{
			system("cls");
			_DrawScreenHeader("\t\tQuick Withdraw");

			_QuickWithdrawChoices();
			_Withdraw();

		} while (clsInputValidation::YesOrNo("\nDo you want to perform another Withdraw? (Y/N) : "));
	}




};

