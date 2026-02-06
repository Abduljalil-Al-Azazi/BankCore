#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsUtil.h"

class clsUpdateCurrencyRateScreen : protected clsScreen
{

private:

    static void _PrintCurrency(clsCurrency Currency)
    {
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

    static string _ReadCurrencyCode()
    {
        cout << "\nPlease Enter Currency Code : ";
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

        return CurrencyCode;
    }

    static float _ReadRate()
    {
        cout << "\nEnter New Rate: ";
        clsUtil::SetColor(clsUtil::enColor::Yellow); // áæä ÇáÅÏÎÇá

        float NewRate = 0;

        while (true)
        {
            NewRate = clsInputValidate::ReadNumber <float> ();

            if (NewRate <= 0)
            {
                clsUtil::SetColor(clsUtil::enColor::Red);
                cout << "\nRate cannot be 0 or negative! Enter a valid Rate: ";
                clsUtil::SetColor(clsUtil::enColor::Yellow); // ÅÚÇÏÉ Çááæä ÇáÃÕÝÑ ááãÍÇæáÉ ÇáÊÇáíÉ
            }
            else
            {
                break;
            }
        }

        clsUtil::ResetColor(); // ÊÕÍíÍ ãßÇä ÇáÑíÓÊ
        return NewRate;
    }

    static void _UpdateCurrencyRate(clsCurrency& Currency, float NewRate)
    {
        // åÐå ÇáÏÇáÉ ÝÞØ ÊäÝÐ ÇáÊÍÏíË¡ ÇáÞÑÇÁÉ ÊãÊ Ýí ÇáÎÇÑÌ
        Currency.UpdateRate(NewRate);
    }

    static void _PrintComparison(clsCurrency Currency, float NewRate)
    {
        // ÏÇáÉ ÌãÇáíÉ ááãÞÇÑäÉ
        cout << "\nUpdate Confirmation:";
        cout << "\n_________________";
        cout << "\nOld Rate: " << Currency.Rate();
        cout << "\nNew Rate: " << NewRate;
        cout << "\n_________________\n";
    }

public:

    static void ShowUpdateCurrencyRateScreen()
    {
        system("cls");

        _DrawScreenHeader("\tUpdate Currency Screen");

        string CurrencyCode = _ReadCurrencyCode();
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);

        
        float NewRate = _ReadRate();

        
        _PrintComparison(Currency, NewRate);

       
        cout << "\nAre you sure you want to perform this update? y/n? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            
            _UpdateCurrencyRate(Currency, NewRate);

            clsUtil::SetColor(clsUtil::enColor::Green);
            cout << "\nCurrency Rate Updated Successfully :-)\n";
            clsUtil::ResetColor();

            _PrintCurrency(Currency); 
        }
        else
        {
            
            clsUtil::SetColor(clsUtil::enColor::Red);
            cout << "\nUpdate Cancelled. Rate remains: " << Currency.Rate() << "\n";
            clsUtil::ResetColor();
        }
    }
};