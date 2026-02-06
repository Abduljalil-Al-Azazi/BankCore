#pragma once
#include <iostream>
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <cctype>


class clsCurrencyCalculatorScreen :protected clsScreen
{

private:

    static void _PrintCurrency(clsCurrency Currency,string Title="Convert From")
    {
        cout << "\n" << Title << ": \n";

        cout << "\n";
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "_________________________________________\n";
        clsUtil::SetColor(clsUtil::enColor::White);
        cout << setw(13) << "" << "Currency Card";
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n_________________________________________\n";
        clsUtil::ResetColor();

        cout << "\n   Country    : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.Country();
        clsUtil::ResetColor();

        cout << "\n   Code       : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.CurrencyCode();
        clsUtil::ResetColor();

        cout << "\n   Name       : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.CurrencyName();
        clsUtil::ResetColor();

        cout << "\n   Rate(1$) = : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.Rate();
        clsUtil::ResetColor();

        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n_________________________________________\n";
        clsUtil::ResetColor();
    }

    static clsCurrency _GetCurrency(string CurrencyNum)
    {
        cout << "\nPlease Enter "<< CurrencyNum << " Code : ";
        string CurrencyCode = "";

        clsUtil::SetColor(clsUtil::enColor::Yellow);
        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            clsUtil::SetColor(clsUtil::enColor::Red);
            cout << "\nCurrency is not found, choose another one: ";
            clsUtil::SetColor(clsUtil::enColor::Yellow);
            CurrencyCode = clsInputValidate::ReadString();
        }
        clsUtil::ResetColor();

        return clsCurrency::FindByCode(CurrencyCode);
    }

    static float _ReadAmount()
    {
        cout << "\nEnter Amount to Exchange: ";
        clsUtil::SetColor(clsUtil::enColor::Yellow); // áæä ÇáÅÏÎÇá

        float Amount = 0;

        while (true)
        {
            Amount = clsInputValidate::ReadNumber <float> ();

            if (Amount <= 0)
            {
                clsUtil::SetColor(clsUtil::enColor::Red);
                cout << "\nAmount cannot be 0 or negative! Enter a valid Amount: ";
                clsUtil::SetColor(clsUtil::enColor::Yellow); // ÅÚÇÏÉ Çááæä ÇáÃÕÝÑ ááãÍÇæáÉ ÇáÊÇáíÉ
            }
            else
            {
                break;
            }
        }

        clsUtil::ResetColor(); // ÊÕÍíÍ ãßÇä ÇáÑíÓÊ
        return Amount;
    }

   
    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        float AmountInUSD = Currency1.ConvertToUSD(Amount);

        cout << "\nConvert From: \n";
        _PrintCurrency(Currency1, "Convert From");

        cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = "
            << AmountInUSD << " USD \n";

        if (Currency2.CurrencyCode() == "USD")
        {
            return;
        }


        float AmountInCurrrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);

        cout << "\nConverting From USD To: \n";
    
        _PrintCurrency(Currency2,"To");

        cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = "
            << AmountInCurrrency2 <<" " << Currency2.CurrencyCode() << endl;
    }


    static void _ShowResults()
    {
        clsCurrency CurrencyForm = _GetCurrency("Currency1");
        clsCurrency CurrencyTo = _GetCurrency("Currency2");

        while (!CurrencyForm.CanConvert(CurrencyTo))
        {
            system("cls");

            cout << clsCurrency::GetConversionError(CurrencyForm, CurrencyTo) << endl;
            CurrencyForm = _GetCurrency("Currency1");
            CurrencyTo = _GetCurrency("Currency2");
        }

        float Amount = _ReadAmount();

        _PrintCalculationsResults(Amount, CurrencyForm, CurrencyTo);

    }

public:

    static void ShowCurrencyCalculatorScreen()
    {
       

        char RepeatOperation = 'n';

        do
        {
            system("cls");
            _DrawScreenHeader("  Currency Calculator Screen");
            _ShowResults();

            cout << "\nDo you Want to perform another calculation? (y/n) ? ";
            cin >> RepeatOperation;

        } while (tolower(RepeatOperation) == 'y');
    }



};

