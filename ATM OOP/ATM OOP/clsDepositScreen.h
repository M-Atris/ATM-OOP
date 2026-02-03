#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "clsInputValidation.h"
#include "CurrentClient.h"
#include "ATMBalance.h"
#include "clsReceipt.h"


class clsDepositScreen : protected clsScreen
{

	

	static void _Deposit()
	{
		double Amount = clsInputValidation::ReadPositiveNumber<double>();
		

		if (clsInputValidation::YesOrNo("\nConfirm Deposit ? [Y/N] : "))
		{
			cout << clsUtility::ColorTextBlock(clsUtility::enWHITE, clsUtility::enGREEN, "\nDeposit of ", "$" + to_string(Amount), " completed successfully.\n");

			cout << "\nBalance before deposit : " <<  clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance))<< endl;
			CurrentClint.Deposit(Amount);
			ATM_Balance += Amount;
			cout << "\nBalance Aftre deposit : " << clsUtility::ColorText(clsUtility::enGREEN, "$" + to_string(CurrentClint.AccountBalance)) << endl;
			CurrentClint.AddTransactionID();
			_Receipt(Amount,"Deposit",true);
			clsReceipt Rr(CurrentClint.AccountNumber,CurrentClint.FullName(),clsDate::GetDate(),clsTime::Time(),Amount,CurrentClint.AccountBalance,"Deposit",true,CurrentClint.GetTransactionID());

		}
		else
		{
			cout << clsUtility::ColorTextBlock(clsUtility::enWHITE, clsUtility::enRED, "\nDeposit of ", "$" + to_string(Amount), " cancelled!!.\n");
			CurrentClint.AddTransactionID();
			_Receipt(Amount, "Deposit", false);
			clsReceipt Rr(CurrentClint.AccountNumber, CurrentClint.FullName(), clsDate::GetDate(), clsTime::Time(), Amount, CurrentClint.AccountBalance, "Deposit", false, CurrentClint.GetTransactionID());

		}


	}



public:
	static void ShowDepositScreen()
	{
		do
		{
			system("cls");
			_DrawScreenHeader("Deposit Screen");
			
			cout << "Enter a Positive Deposit Amount : ";
			_Deposit();

		} while (clsInputValidation::YesOrNo("\nDo you want to perform another deposit? (Y/N) : "));
	}

};

