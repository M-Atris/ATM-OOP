#pragma once
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "CurrentClient.h"


class clsCheckBalanceScreen : protected clsScreen
{

public:

	static void ShowCheckBalanceScreen()
	{
		system("cls");
		_DrawScreenHeader("\tCheck Balance Screen");

		cout << "Your Balance is : " << clsUtility::ColorText(clsUtility::enGREEN, "$ ") << CurrentClint.AccountBalance << endl;
	}



};

