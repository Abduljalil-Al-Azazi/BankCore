#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>

using namespace std;

class clsUser : public clsPerson
{

private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;

	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkedForDelete = false;

	struct stLoinRegisterRecord;
	static stLoinRegisterRecord _ConvertLinetoRegisterRecord(string Line, string Seperator = "#//#")
	{
		vector <string> vRegisterRecord = clsString::Split(Line, Seperator);

		stLoinRegisterRecord LoinRegisterRecord;

		LoinRegisterRecord.DateTime = vRegisterRecord[0];
		LoinRegisterRecord.UserName = vRegisterRecord[1];
		LoinRegisterRecord.Password = clsUtil::DecryptText(vRegisterRecord[2]);
		LoinRegisterRecord.Permissions = stoi(vRegisterRecord[3]);

		return LoinRegisterRecord;

	}


	string _PrepareLogInRecord(string Seperator = "#//#")
	{
		string stUserRecord = "";

		stUserRecord += clsDate::GetSystemDateTimeString() + Seperator;
		stUserRecord += UserName + Seperator;
		//here we encypt store the encrypted Password not the real one.
		stUserRecord +=clsUtil::EncryptText(Password)+ Seperator;
		stUserRecord += to_string(Permissions);

		return stUserRecord;
	}


	static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
	{

		vector <string> vUserDate;
		vUserDate = clsString::Split(Line, Seperator);

		return clsUser(enMode::UpdateMode, vUserDate[0], vUserDate[1], vUserDate[2],
			vUserDate[3], vUserDate[4],clsUtil::DecryptText( vUserDate[5]), stoi(vUserDate[6]));
	}

	static string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#")
	{
		string stUserRecord = "";

		stUserRecord += User.FirstName + Seperator;
		stUserRecord += User.LastName + Seperator;
		stUserRecord += User.Email + Seperator;
		stUserRecord += User.Phone + Seperator;
		stUserRecord += User.UserName + Seperator;
		//here we encypt store the encrypted Password not the real one.
		stUserRecord += clsUtil::EncryptText(User.Password) + Seperator;
		stUserRecord += to_string(User.Permissions);

		return stUserRecord;
	}

	static vector <clsUser> _LoadUsersDataFromFile()
	{
		vector <clsUser> vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in); // Read Mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User= _ConvertLinetoUserObject(Line);
				vUsers.push_back(User);
			}

			MyFile.close();
		}

		return vUsers;
	}

	static void _SaveUsersDataToFile(vector <clsUser> vUsers)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out); //overwrite

		string DataLine;

		if (MyFile.is_open())
		{
			for (clsUser U : vUsers)
			{
				if (U.MarkedForDeleted() == false)
				{
					//we only write records that are not marked for delete.
					DataLine = _ConvertUserObjectToLine(U);
					MyFile << DataLine << endl;

				}
				
			}

			MyFile.close();
		}

	}

	void _Update()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.UserName == UserName)
			{
				U = *this;
				break;
			}
		}

		_SaveUsersDataToFile(_vUsers);
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));

	}

	void _AddDataLineToFile(string stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;

			MyFile.close();
		}
	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


public:

	
	enum enPermissions { 
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64, pShowLogRegister = 128
	};

	struct stLoinRegisterRecord
	{
		string DateTime;
		string UserName;
		string Password;
		int Permissions;
	};



	clsUser(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string UserName, string Password,
		int Permissions) :clsPerson(FirstName, LastName, Email, Phone)

	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
		
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}

	string GetUserName()
	{
		return _UserName;
	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	string GetPassword()
	{
		return _Password;
	}

	void SetPassword(string Password)
	{
		_Password = Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	int GetPermissions()
	{
		return _Permissions;
	}

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions))int Permissions;

	static clsUser Find(string UserName)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::in); //Read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.GetUserName() == UserName)
				{
					MyFile.close();
					return User;

				}
			}

			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	static clsUser Find(string UserName, string Password)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::in); //Read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.GetUserName() == UserName && User.GetPassword() == Password )
				{
					MyFile.close();
					return User;

				}
			}

			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserNameExists = 2 };
	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;
			}
		}

		case enMode::UpdateMode:
		{

			_Update();

			return enSaveResults::svSucceeded;

			break;
		}

		case enMode::AddNewMode:
		{

			if (clsUser::IsUserExist(_UserName))
			{
				return enSaveResults::svFaildUserNameExists;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

			break;
		}
		}
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User1 = clsUser::Find(UserName);
		return (!User1.IsEmpty());
	}

	bool Delete()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.GetUserName() == _UserName)
			{
				U._MarkedForDelete = true;
				break;
			}
		}

		_SaveUsersDataToFile(_vUsers);

		*this = _GetEmptyUserObject();

		return true;
	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->Permissions == enPermissions::eAll)
			return true;

		if ((Permission & this->Permissions) == Permission)
			return true;
		else
			return false;
	}

	 void RegisterLogIn()
	{
		 string stDataLine = _PrepareLogInRecord();
		 fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;

			MyFile.close();
		}
	}

	 static vector <stLoinRegisterRecord> GetLoginRegisterList()
	 {
		 vector <stLoinRegisterRecord> vLoinRegisterRecords;

		 fstream MyFile;
		 MyFile.open("LoginRegister.txt", ios::in);

		 if (MyFile.is_open())
		 {
			 string Line;
			 stLoinRegisterRecord LoinRegisterRecord;
			 while (getline(MyFile, Line))
			 {
				 LoinRegisterRecord = _ConvertLinetoRegisterRecord(Line);

				 vLoinRegisterRecords.push_back(LoinRegisterRecord);
			 }

			 MyFile.close();
		 }

		 return vLoinRegisterRecords;
	 }

	
};