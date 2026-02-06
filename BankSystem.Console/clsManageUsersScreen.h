#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
#include <iomanip>

using namespace std;

class clsManageUsersScreen : protected clsScreen
{

private:
   
    enum enManageUsersMenueOptions {
        eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
        eUpdateUser = 4, eFindUser = 5,eLoginRegister = 6, eMainMenue = 7
      
    };

    static short ReadManageUsersMenueOption()
    {
        clsUtil::SetColor(clsUtil::enColor::Green);
       
        cout << setw(30) << left << "" << "Choose what do you want to do? [1 to 7]? ";
        clsUtil::ResetColor();
        short Choice = clsInputValidate::ReadNumberBetween(1, 7, "Enter Number between 1 to 7? ");
      
        return Choice;
       
    }

    // 3. œ«·… «·⁄Êœ… ·Â–Â «·ﬁ«∆„…
    static void _GoBackToManageUsersMenue()
    {
        clsUtil::SetColor(clsUtil::enColor::Red);
        
        cout << "\n\nPress any key to go back to Manage Users Menue...";
        system("pause>0");
        clsUtil::ResetColor();
        ShowManageUsersMenue();
    }

    // 4. «·œÊ«· «·ÊÂ„Ì… ··‘«‘«  «·›—⁄Ì… (Stubs)
    // (›ﬁÿ «Ã⁄·Â«  ÿ»⁄ Ã„·… „À·: "Screen Will Be Here")
    static void _ShowListUsersScreen()
    {
        //cout << "\nList Users Screen will Be Here.\n";

        clsListUsersScreen::ShowUsersList();
       
    }

    static void _ShowAddNewUserScreen()
    {
        //cout << "\nAdd New User Screen will Be Here.\n";

        clsAddNewUserScreen::ShowAddNewUserScreen();
    }

    static void _ShowDeleteUserScreen()
    {
        //cout << "\nDelete User Screen will Be Here.\n";
        clsDeleteUserScreen::ShowDleleteUserScreen();
    }

    static void _ShowUpdateUserScreen()
    {
        //cout << "\nUpdate User Screen will Be Here.\n";

        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen()
    {
        //cout << "\nFind User Screen will Be Here.\n";

        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _ShowLoginRegisterScreen()
    {
        cout << "\nLogin Register Screen Will Be Here.\n";
    }

    // 5. œ«·…  ‰›Ì– «·ŒÌ«— (Switch Case Logic)
    static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {
        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListUsers:
        {
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eAddNewUser:
        {
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eDeleteUser:
        {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eUpdateUser:
        {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindUser:
        {
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eLoginRegister:
        {
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }

        }
       
    }

public:

    // 6. Ê«ÃÂ… «·⁄—÷ «·—∆Ì”Ì…
    static void ShowManageUsersMenue()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
        {
            return;// this will exit the function and it will not continue
        }
        system("cls");
        _DrawScreenHeader("Manage Users Screen");

        cout << setw(30) << left << "" << "===========================================\n";
        cout << setw(30) << left << "" << "\t\t  Manage Users Menue\n";
        cout << setw(30) << left << "" << "===========================================\n";
        cout << setw(30) << left << "" << "\t[1] List Users.\n";
        cout << setw(30) << left << "" << "\t[2] Add New User.\n";
        cout << setw(30) << left << "" << "\t[3] Delete User.\n";
        cout << setw(30) << left << "" << "\t[4] Update User.\n";
        cout << setw(30) << left << "" << "\t[5] Find User.\n";
        cout << setw(30) << left << "" << "\t[6] Login Register.\n";
        cout << setw(30) << left << "" << "\t[7] Main Menue.\n";
        cout << setw(30) << left << "" << "===========================================\n";

        _PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
        
    }

};