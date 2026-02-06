#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "Global.h"
#include "clsUtil.h"
#include "clsMainScreen.h"


class clsLoginScreen : protected clsScreen
{

private:


	static bool _Login()
	{
		bool LoginFaild = false;
		short FailedLoginCount = 0;

		string Username, Password;

		do
		{
			if (LoginFaild)
			{
				FailedLoginCount++;
				clsUtil::SetColor(clsUtil::enColor::Red); 
				cout << "\n\aInvlaid Username/Password!\n";
				cout << "You have " <<(3 - FailedLoginCount)
					<< " Trials to Login\n\n";
				clsUtil::ResetColor(); 
			}

			if (FailedLoginCount == 3)
			{
				clsUtil::SetColor(clsUtil::enColor::Red);
				cout << "\n\aYou are Locked after 3 failed trials\n";
				clsUtil::ResetColor(); 
				return false;

			}

			clsUtil::SetColor(clsUtil::enColor::Green);
			cout << "Plaese Enter Username? ";
			clsUtil::ResetColor();
			cin >> Username;

			clsUtil::SetColor(clsUtil::enColor::Green);
			cout << "Plaese Enter Password? ";
			clsUtil::ResetColor();
			cin >> Password;
			 

			CurrentUser = clsUser::Find(Username, Password);

			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		return true;
	}

public:

	

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("Main Menue");
		return (_Login());
	}
	
};

