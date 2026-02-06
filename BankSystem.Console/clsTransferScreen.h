#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "Global.h"


class clsTransferScreen:protected clsScreen
{

private:
	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card: ";
		cout << "\n_______________________";
		cout << "\nFull Name    : " << Client.FullName();
		cout << "\nAcc. Number  : " << Client.AccountNumber();
		cout << "\nBalance      : " << Client.AccountBalance;
		cout << "\n_________________________\n";
	}

	static string _ReadAccountNumber(string Text="")
	{
		string AccountNumber;
		cout << "\nPlease Enter Account Number to Transfer "<< Text <<": ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nPlease Enter Account Number to Transfer " << Text << ": ";
			AccountNumber = clsInputValidate::ReadString();

		}

		return AccountNumber;

	}

	static float _ReadAmount(clsBankClient Client)
	{
		float Amount;
		cout << "\nEnter Transfer Amount? ";
		Amount = clsInputValidate::ReadNumber <float> ();

		while (Amount > Client.AccountBalance)
		{
			cout << "\nAmount Exceeds the available Balance, ";
			cout << "Enter Transfer Amount? ";
			Amount = clsInputValidate::ReadNumber <float> ();
		}

		return Amount;

	}

public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader("Transfer Screen");


		string AccountFrom = _ReadAccountNumber("From");
		clsBankClient SourceClient = clsBankClient::Find(AccountFrom);
		_PrintClientCard(SourceClient);

		string AccountTo = _ReadAccountNumber("To");

		while (AccountTo == AccountFrom)
		{
			cout << "\nOperation failed! You cannot transfer to the same account.";
			AccountTo = _ReadAccountNumber("To");
		}

		clsBankClient DestinationClient = clsBankClient::Find(AccountTo);
		_PrintClientCard(DestinationClient);

		float Amount = _ReadAmount(SourceClient);

		char Answer = 'n';
		cout << "\nAre you sure you want to perform thes operation? y/n? ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
			{
				cout << "\nTransfer done successfully\n";
			}
			else
			{
				cout << "\nTransfer Faild \n";
			}
		}

		_PrintClientCard(SourceClient);
		_PrintClientCard(DestinationClient);
		
	}
};

