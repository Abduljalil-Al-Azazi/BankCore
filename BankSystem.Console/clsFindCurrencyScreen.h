#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include <iomanip>

class clsFindCurrencyScreen : protected clsScreen
{
private:
    enum enFindBy { ByCode = 1, ByCountry = 2 };

    static void _PrintCurrency(clsCurrency Currency)
    {
        // —”„ —√” «·»ÿ«ﬁ…
        cout << "\n";
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "_________________________________________\n";
        clsUtil::SetColor(clsUtil::enColor::White); // «·⁄‰Ê«‰ »«·√»Ì÷
        cout << setw(13) << "" << "Currency Card";
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n_________________________________________\n";
        clsUtil::ResetColor();

        // ÿ»«⁄… «·»Ì«‰«  » ‰”Ìﬁ «·ÃœÊ· (Label »«·Ì”«— Value »«·Ì„Ì‰)
        // 1. «·œÊ·…
        cout << "\n   Country    : ";
        clsUtil::SetColor(clsUtil::enColor::Green); // «·ﬁÌ„… »«·√Œ÷—
        cout << Currency.Country();
        clsUtil::ResetColor();

        // 2. «·ﬂÊœ
        cout << "\n   Code       : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.CurrencyCode();
        clsUtil::ResetColor();

        // 3. «·«”„
        cout << "\n   Name       : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.CurrencyName();
        clsUtil::ResetColor();

        // 4. «·”⁄—
        cout << "\n   Rate(1$) = : ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << Currency.Rate();
        clsUtil::ResetColor();

        // ≈€·«ﬁ «·»ÿ«ﬁ…
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n_________________________________________\n";
        clsUtil::ResetColor();
    }

    static short _ReadFindByOption()
    {
        cout << "\nFind By: ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << "[1] Code ";
        clsUtil::SetColor(clsUtil::enColor::White);
        cout << " or ";
        clsUtil::SetColor(clsUtil::enColor::Green);
        cout << " [2] Country ";
        clsUtil::SetColor(clsUtil::enColor::White);
        cout << " ? ";

        clsUtil::ResetColor();
        short Choice = clsInputValidate::ReadNumberBetween(1, 2, "Enter Number between 1 to 2? ");
        return Choice;
    }

    static string _ReadSearchKeyword(string Message)
    {
        clsUtil::SetColor(clsUtil::enColor::White); // «·”ƒ«· »«·√»Ì÷
        cout << "\nPlease Enter " << Message << ": ";

        clsUtil::SetColor(clsUtil::enColor::Yellow); // ≈œŒ«· «·„” Œœ„ »«·√’›— ·ÌﬂÊ‰ „„Ì“«
        string SearchKeyword = clsInputValidate::ReadString();
        clsUtil::ResetColor();

        return SearchKeyword;
    }

    static clsCurrency _PerformFindBy(enFindBy FindByOption)
    {
        switch (FindByOption)
        {
        case enFindBy::ByCode:
        {
            string CurrencyCode = _ReadSearchKeyword("Currency Code");
            return clsCurrency::FindByCode(CurrencyCode);
        }

        case enFindBy::ByCountry:
        {
            string CountryName = _ReadSearchKeyword("Country Name");
            return clsCurrency::FindByCountry(CountryName);
        }

        default:
            return clsCurrency::FindByCode("");
        }
    }

    static void _ShowResults(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\n";
            clsUtil::SetColor(clsUtil::enColor::Green); // —”«·… ‰Ã«Õ
            cout << "Currency Found :-)\n";
            clsUtil::ResetColor();

            _PrintCurrency(Currency);
        }
        else
        {
            cout << "\n";
            clsUtil::SetColor(clsUtil::enColor::Red); // —”«·… Œÿ√
            cout << "Currency Was Not Found :-(\n";
            clsUtil::ResetColor();
        }
    }

  

public:
    static void ShowFindCurrencyScreen()
    {
        // «·ÂÌœ— ”Ì√Œ– √·Ê«‰Â  ·ﬁ«∆Ì« „‰ œ«·… _DrawScreenHeader «· Ì ’„„‰«Â« ”«»ﬁ«
        _DrawScreenHeader("\t  Find Currency Screen");

        enFindBy FindByOption = (enFindBy)_ReadFindByOption();

        clsCurrency Currency = _PerformFindBy(FindByOption);

        _ShowResults(Currency);
    }
};