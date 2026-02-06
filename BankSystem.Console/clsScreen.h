#pragma once
#include <iostream>
#include <string>
#include "Global.h"
#include "clsDate.h"
#include "clsUtil.h"
#include <iomanip> // ÷—Ê—Ì ·· ‰”Ìﬁ

using namespace std;


class clsScreen
{

protected:

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\t\t\t__________________________________________________________"; //  Ê”Ì⁄ «·Œÿ
        clsUtil::ResetColor();

        clsUtil::SetColor(clsUtil::enColor::Yellow);
        cout << "\n\n\t\t\t\t\t" << Title; // «·⁄‰Ê«‰ Ì»ﬁÏ ›Ì «·Ê”ÿ
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }

        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n\t\t\t__________________________________________________________\n\n";
        clsUtil::ResetColor();

        //  ÃÂÌ“ «·»Ì«‰« 
        clsDate Today = clsDate::GetSystemDate();
        string HijriDate = clsDate::DateToHijriString(Today);
        string GregorianDate = Today.DateToString();
        string CurrentTime = clsDate::GetSystemTimeString();
        // „⁄«·Ã… «”„ «·„” Œœ„ ≈–« ﬂ«‰ ›«—€«
        string UserName = CurrentUser.UserName;
        if (UserName == "") UserName = "System";

        cout << "\t\t\tUser: ";
        clsUtil::SetColor(clsUtil::enColor::Cyan);
        cout << left << setw(35) << UserName; // ÌÕÃ“ 15 Œ«‰… ··«”„
        clsUtil::ResetColor();

        cout << "Time: ";
        clsUtil::SetColor(clsUtil::enColor::Cyan);
        cout << CurrentTime << "\n";
        clsUtil::ResetColor();

        // «·”ÿ— «·À«‰Ì: «· «—ÌŒ «·„Ì·«œÌ + «· «—ÌŒ «·ÂÃ—Ì
        cout << "\t\t\tDate: ";
        clsUtil::SetColor(clsUtil::enColor::Cyan);
        cout << left << setw(35) << GregorianDate; // ÌÕÃ“ 15 Œ«‰… ·· «—ÌŒ
        clsUtil::ResetColor();

        cout << "Hijri: ";
        clsUtil::SetColor(clsUtil::enColor::Cyan);
        cout << HijriDate << "\n";
        clsUtil::ResetColor();

        // ---------------------------------------------------------
        cout << "\n"; // ”ÿ— ›«—€ ’€Ì— ··›’·
        clsUtil::SetColor(clsUtil::enColor::White);
        cout << "\t\t\t\t      Developed By: ";
        clsUtil::SetColor(clsUtil::enColor::Red);
        cout << "Abduljalil Al-Azazi"; // «”„ﬂ Ì·„⁄ »«·√Õ„—
        clsUtil::ResetColor();
        // ---------------------------------------------------------

        clsUtil::SetColor(clsUtil::enColor::Blue);
        cout << "\n\t\t\t__________________________________________________________\n\n";
        clsUtil::ResetColor();
    }

    static bool CheckAccessRights(clsUser::enPermissions Permission)
    {
        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            // —”«·… «·Œÿ√ œ«∆„« »«·√Õ„— ·· Õ–Ì—
            cout << "\t\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
            cout << "\n\t\t\t\t\t______________________________________\n\n";

            // Ê„Ì÷ √Ê ·Ê‰ √Õ„— ﬂ«„· ··‰’
            clsUtil::SetColor(clsUtil::enColor::Red);
            cout << "\n\t\t\t\t\t  [!] You do not have permission here.\n";
            clsUtil::ResetColor();

            return false;
        }
        else
        {
            return true;
        }
    }
};

