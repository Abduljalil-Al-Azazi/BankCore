
#include <iostream>
#include "clsLoginScreen.h"

int main()
{
    // حلقة لا نهائية (Infinite Loop)
    while (true)
    {
       
        if (!clsLoginScreen::ShowLoginScreen())
        {
            break; 
        }
    }

    return 0;
}

