#pragma once
#include <iostream>
#include "clsClient.h"
#include "clsScreen.h"
#include "clsUtility.h"
#include "clsCheckBalanceScreen.h"
#include "clsDepositScreen.h"
#include "clsQuickWithdrawScreen.h"
#include "clsNormalWithdrawScreen.h"

class clsMainMenuScreen : protected clsScreen
{

    enum enMainMenuOptions {
        eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3,
        echeckBalance = 4, eLogout = 5};

    static short _ReadMianMenuOption()
    {
        cout << "Choose what do you want " << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "1,5", "] : ");
        short Choice = clsInputValidation::ReadNumberBetween<short>(1, 5);
        return Choice;
    }

    static  void _GoBackToMainMenue()
    {
        cout << "\nPress any key to go back to Main Menue...\n";
        system("pause>0");
    }


    static void _QuickWithdraw()
    {
        clsQuickWithdrawScreen::ShowQuickWithdrawScreen();
    }

    static void _NormalWithdraw()
    {
        clsNormalWithdrawScreen::ShowNormalWithdrawScreen();
    }

    static void _Deposit()
    {
        clsDepositScreen::ShowDepositScreen();


    }

    static void _CheckBalance()
    {
        clsCheckBalanceScreen::ShowCheckBalanceScreen();
    }


    static bool _PerformMainMenuOptions(enMainMenuOptions Options)
    {
        switch (Options)
        {
        case clsMainMenuScreen::eQuickWithdraw:
            _QuickWithdraw();
            break;
        case clsMainMenuScreen::eNormalWithdraw:
            _NormalWithdraw();
            break;
        case clsMainMenuScreen::eDeposit:
            _Deposit();
            break;
        case clsMainMenuScreen::echeckBalance:
            _CheckBalance();
            break;
        case clsMainMenuScreen::eLogout:
            return false;
        default:
            break;
        }

        if (Options != eLogout)
            _GoBackToMainMenue();
        return true;
    }


public:

	static void ShowMainMenuScreen()
	{
        do
        {
            system("cls");
            _DrawScreenHeader("\t\tATM Main Screen\n");

            cout << "\n\n";
            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", string(118, '='), "|");
            cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", string(118, '='), "|");


            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "1", "]");
            cout << " Quick Withdraw.\n";

            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "2", "]");
            cout << " Normal Withdraw.\n";

            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "3", "]");
            cout << " Deposit.\n";

            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "4", "]");
            cout << " check Balance.\n";

            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "[", "5", "]");
            cout << " Logout.\n";

            cout << clsUtility::ColorTextBlock(clsUtility::enBLUE, clsUtility::enMAGENTA, "|", string(118, '='), "|") << endl;

        } while (_PerformMainMenuOptions(enMainMenuOptions(_ReadMianMenuOption())));

        }
	



};

