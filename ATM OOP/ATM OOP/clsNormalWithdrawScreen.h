#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "clsInputValidation.h"
#include "CurrentClient.h"
#include "ATMBalance.h"
#include "clsReceipt.h"



class clsNormalWithdrawScreen : protected clsScreen
{
	static bool _IsMultiple(int Amount)
	{
		return(Amount % 5) == 0;
	}

	static void _Withdraw()
	{
		int Amount = 0;
		short FailedCount = 3;
		cout << "Enter an amount multiple of 5's : ";
		while(FailedCount != 0)
		{
			Amount = clsInputValidation::ReadPositiveNumber<int>();
			if (_IsMultiple(Amount))
				break;
			FailedCount--;
			cout << clsUtility::ColorText(clsUtility::enRED, "Amount must be multiple of 5. Attempts left: " + to_string(FailedCount) + "\n");
		}

		if (FailedCount != 0 )
		{
			CurrentClint.AddTransactionID();
			if(ATM_Balance >= Amount)
			{
				if (clsInputValidation::YesOrNo("\nConfirm Withdraw ? [Y/N] : "))
				{
					if (CurrentClint.AccountBalance >= Amount)
					{
						cout << clsUtility::ColorTextBlock(clsUtility::enWHITE, clsUtility::enGREEN, "\nWirhdraw of ", "$" + to_string(Amount), " completed successfully.\n");

						cout << "\nBalance before Wirhdraw : " << clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance)) << endl;
						CurrentClint.Withdraw(Amount);
						ATM_Balance -= Amount;
						cout << "\nBalance Aftre Wirhdraw : " << clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance)) << endl;
						_Receipt(Amount, "Normal Wirhdraw", true);
						clsReceipt Rr(CurrentClint.AccountNumber, CurrentClint.FullName(), clsDate::GetDate(), clsTime::Time(), Amount, CurrentClint.AccountBalance, "Normal Wirhdraw", true, CurrentClint.GetTransactionID());

						return;
					}
					else
						cout << clsUtility::ColorText(clsUtility::enRED, "Your Balance Out of Cash. Withdrawal canceled.\n");
				}
				else
					cout << clsUtility::ColorText(clsUtility::enRED, "Withdrawal canceled.\n");
			}
			else
			{
				cout << clsUtility::ColorText(clsUtility::enRED, "ATM Out of Cash. Withdrawal canceled.\n");

			}
			clsReceipt Rr(CurrentClint.AccountNumber, CurrentClint.FullName(), clsDate::GetDate(), clsTime::Time(), Amount, CurrentClint.AccountBalance, "Normal Wirhdraw", false, CurrentClint.GetTransactionID());
			_Receipt(Amount, "Normal Wirhdraw", false);

		}
		else
			cout << clsUtility::ColorText(clsUtility::enRED, "\nYou tried 3 times. Operation blocked.");


	}


public:
	static void ShowNormalWithdrawScreen()
	{
		do
		{
			system("cls");
			_DrawScreenHeader("\t  Normal Withdraw");

			_Withdraw();

		} while (clsInputValidation::YesOrNo("\nDo you want to perform another Withdraw? (Y/N) : "));
	}


};

