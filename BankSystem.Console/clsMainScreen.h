#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeMainScreen.h"
#include <iomanip>
#include "Global.h"


// ❌ [تصحيح خطأ]: تم إيقاف هذا السطر لمنع الاعتماد الدائري (Circular Dependency)
// #include "clsLoginScreen.h"


using namespace std;

class clsMainScreen :protected clsScreen
{


private:
    enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, eLoginRegister = 8 , eCurrencyExchangeMin = 9, eExit = 10
    };

    static short _ReadMainMenueOption()
    {
        clsUtil::SetColor(clsUtil::enColor::Green);
       
        cout << setw(30) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        clsUtil::ResetColor();
        short Choice = clsInputValidate::ReadNumberBetween(1, 10, "Enter Number between 1 to 10? ");
        return Choice;

        
    }

    static  void _GoBackToMainMenue()
    {
        clsUtil::SetColor(clsUtil::enColor::Red);

        cout << setw(30) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        clsUtil::ResetColor();
        system("pause>0");
        ShowMainMenue();
    }

    static void _ShowAllClientsScreen()
    {
       // cout << "\nClient List Screen Will be here...\n";

        clsClientListScreen::ShowClientsList();
    }

    static void _ShowAddNewClientsScreen()
    {
        //cout << "\nAdd New Client Screen Will be here...\n";

        clsAddNewClientScreen::ShowAddNewClientScreen();

    }

    static void _ShowDeleteClientScreen()
    {
       // cout << "\nDelete Client Screen Will be here...\n";

        clsDeleteClientScreen::ShowDeleteClientScreen();

    }

    static void _ShowUpdateClientScreen()
    {
       // cout << "\nUpdate Client Screen Will be here...\n";

        clsUpdateClientScreen::ShowUpdateClientScreen();

    }

    static void _ShowFindClientScreen()
    {
       // cout << "\nFind Client Screen Will be here...\n";

        clsFindClientScreen::ShowFindClientScreen();

    }

    static void _ShowTransactionsMenue()
    {
        //cout << "\nTransactions Menue Will be here...\n";

        clsTransactionsScreen::ShowTransactionsMenue();

    }

    static void _ShowManageUsersMenue()
    {
        //cout << "\nUsers Menue Will be here...\n";

        clsManageUsersScreen::ShowManageUsersMenue();

    }

    static void _ShowLoginRegisterScreen()
    {
        //cout << "\nShow Login Register";
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

   /* static void _ShowEndScreen()
    {
        cout << "\nEnd Screen Will be here...\n";

    }*/

    static void _Logout()
    {
        // 1. تصفير المستخدم الحالي
        CurrentUser = clsUser::Find("", "");

        //then it will go back to main function.

        // 2. العودة للمين (بشكل تلقائي عند انتهاء الدالة)

        /* ============== [ مرجع للخطأ الشائع ] ==============
        ❌ الكود التالي يسبب خطأ قاتل (Fatal Error):

        clsLoginScreen::ShowLoginScreen();

        السبب:
        1. Stack Overflow:
           (Login -> Main -> Logout -> Login -> Main...)
           دخول في حلقة لا نهائية من الاستدعاءات تملا الذاكرة وتفجر البرنامج.

        2. Circular Dependency:
           الملفات تعتمد على بعضها (Login يحتاج Main و Main يحتاج Login)
           مما يمنع المترجم (Compiler) من العمل.

        ✅ الحل الصحيح:
        ترك هذه الدالة تنتهي، وسيقوم ملف main.cpp بإعادة فتح شاشة الدخول
        من خلال حلقة while(true).
        ==================================================
        */
    }

    static void _ShowCurrencyExchangeMinScreen()
    {
       // cout << "\nCurrency Exchange Min Screen\n";

        clsCurrencyExchangeMainScreen::ShowCurrenciesMenue();
    }


    static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainMenueOptions::eListClients:
        {
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenueOptions::eAddNewClient:
        {
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;

        }
           
        case enMainMenueOptions::eDeleteClient:
        {
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        }
           
        case enMainMenueOptions::eUpdateClient:
        {
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        }

        case enMainMenueOptions::eFindClient:
        {
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        }

        case enMainMenueOptions::eShowTransactionsMenue:
        {
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;

        }

        case enMainMenueOptions::eManageUsers:
        {
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;

        }
           
        case enMainMenueOptions::eLoginRegister:
        {
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenue();
            break;
        }

        case enMainMenueOptions::eCurrencyExchangeMin:
        {
            system("cls");
            _ShowCurrencyExchangeMinScreen();
            _GoBackToMainMenue();
            break;
        }

        case enMainMenueOptions::eExit:
        {
            system("cls");
            _Logout();
            //_ShowEndScreen();
            //Login();

            break;

        }
        
        }

    }



public:


    static void ShowMainMenue()
    {

        system("cls");
        _DrawScreenHeader(" Main Screen");

        cout << setw(30) << left << "" << "===========================================\n";
        cout << setw(30) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(30) << left << "" << "===========================================\n";
        cout << setw(30) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(30) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(30) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(30) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(30) << left << "" << "\t[5] Find Client.\n";
        cout << setw(30) << left << "" << "\t[6] Transactions.\n";
        cout << setw(30) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(30) << left << "" << "\t[8] Login Register.\n";
        cout << setw(30) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(30) << left << "" << "\t[10] Logout.\n";
        cout << setw(30) << left << "" << "===========================================\n";

        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }

};

