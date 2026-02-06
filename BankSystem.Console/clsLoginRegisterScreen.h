
#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>


class clsLoginRegisterScreen : protected clsScreen
{
private:
	static void _PrintLoginRegisterRecordLine(clsUser::stLoinRegisterRecord  RegisterRecord)
	{
		cout << setw(8) << left << "" << "| " << setw(40) << left << RegisterRecord.DateTime;
		cout << "| " << setw(20) << left << RegisterRecord.UserName;
		cout << "| " << setw(12) << left << RegisterRecord.Password;
		cout << "| " << setw(12) << left << RegisterRecord.Permissions;
		
	}

public:

	static void ShowLoginRegisterScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pShowLogRegister))
		{
			return;
		}

		vector <clsUser::stLoinRegisterRecord> vRegisterRecord = clsUser::GetLoginRegisterList();
		string Title = "\t Login Register List Screen";
		string SubTitle = "\t    (" + to_string(vRegisterRecord.size()) + ") Record(s).";

		_DrawScreenHeader(Title, SubTitle);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(40) << "Date/Time";
		cout << "| " << left << setw(20) << "Username";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(12) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (vRegisterRecord.size() == 0)
			cout << "\t\t\t\tNo Users Available In The System!";
		else
		{
			for (clsUser::stLoinRegisterRecord& U : vRegisterRecord)
			{
				_PrintLoginRegisterRecordLine(U);
				cout << endl;
			}
		}

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}


};

