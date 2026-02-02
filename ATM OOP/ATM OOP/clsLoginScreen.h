#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "clsMainMenuScreen.h"
#include "ATMBalance.h"

class clsLoginScreen : protected clsScreen
{
	static bool _Login()
	{
		string AccountNumber, PinCode;
		short LoginFaildCount = 3;

		while(LoginFaildCount > 0)
		{
			cout << "Enter AccountNumber : ";
			AccountNumber = clsInputValidation::ReadString();

			cout << "Enter PinCode : ";
			PinCode = clsInputValidation::ReadString();

			CurrentClint = clsClient::Find(AccountNumber, PinCode);

			if (!CurrentClint.IsEmpty())
				break;

				LoginFaildCount--;
				cout << clsUtility::ColorText(clsUtility::enRED, "Invalid AccountNumber/PinCode\n");
				cout << clsUtility::ColorText(clsUtility::enRED, "You have " + to_string(LoginFaildCount) + " Trials to login.\n\n\n");
			
		}

		if(LoginFaildCount != 0)
		{
			cout << clsUtility::ColorText(clsUtility::enGREEN, "Login\n");
			clsMainMenuScreen::ShowMainMenuScreen();
			return true;
		}

		cout << clsUtility::ColorText(clsUtility::enRED, "Your are locked after 3 trials. Program will now exit\n");
		exit(0);
		return false;

	}

	static int SetATM_Balance()
	{
		srand((unsigned)time(0));
		return (clsUtility::RandomNumber(200, 4000)) * 5;

	}

public:

	static void ShowLoginScreen()
	{
		ATM_Balance = SetATM_Balance();
		while(true)
		{
			system("cls");
			_DrawScreenHeader("\t\tLogin Screen");
			_Login();
		}
	}


};

