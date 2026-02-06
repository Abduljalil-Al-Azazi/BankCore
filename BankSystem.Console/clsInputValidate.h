#pragma once

#include <iostream>
#include <string>
#include <limits>
#include <type_traits>

#include "clsString.h"
#include "clsDate.h"

using namespace std;

/*
    clsInputValidate
    ----------------
    Utility class responsible for:
    - Reading user input safely from std::cin
    - Validating numeric ranges
    - Validating dates

    IMPORTANT:
    This class intentionally mixes input + validation for learning purposes.
    In production systems, these responsibilities should be separated.
*/
class clsInputValidate
{

public:

    /*
        IsNumberBetween<T>
        ------------------
        Generic validation function that checks whether a numeric value
        lies within a given inclusive range [From, To].

        Why template?
        - To avoid duplicating the same logic for int, double, float, etc.
        - Works for any numeric type that supports comparison operators.

        Contract:
        - T must support >= and <= operators.
        - This function performs validation only (no input, no output).
    */
    template <typename T>
    static bool IsNumberBetween(T Number, T From, T To)
    {
        return (Number >= From && Number <= To);
    }

    /*
        IsDateBetween
        -------------
        Specialized validation for dates.

        Why NOT template?
        - Date comparison is domain-specific.
        - Dates do not follow generic numeric comparison rules.
        - Explicit logic is clearer and safer than forcing templates here.

        Handles both cases:
        - From <= Date <= To
        - To   <= Date <= From
    */
    static bool IsDateBetween(const clsDate& Date,
        const clsDate& From,
        const clsDate& To)
    {
        // Case 1: Date is between From and To
        if ((clsDate::IsDate1AfterDate2(Date, From) ||
            clsDate::IsDate1EqualDate2(Date, From)) &&
            (clsDate::IsDate1BeforeDate2(Date, To) ||
                clsDate::IsDate1EqualDate2(Date, To)))
        {
            return true;
        }

        // Case 2: Date is between To and From (reversed range)
        if ((clsDate::IsDate1AfterDate2(Date, To) ||
            clsDate::IsDate1EqualDate2(Date, To)) &&
            (clsDate::IsDate1BeforeDate2(Date, From) ||
                clsDate::IsDate1EqualDate2(Date, From)))
        {
            return true;
        }

        return false;
    }

    /*
        ReadNumber<T>
        -------------
        Safely reads a numeric value from std::cin.

        Key design decisions:
        - Uses templates to support different numeric types.
        - Uses static_assert to enforce a compile-time contract.
        - Re-prompts the user until valid input is entered.

        Why static_assert?
        - Prevents misuse with non-numeric types (e.g., string, clsDate).
        - Fails early at compile time with a clear error message.
        - Avoids cryptic template errors inside operator>>.
    */
    template <typename T>
    static T ReadNumber(string ErrorMessage = "Invalid number, enter again:\n")
    {
        // Compile-time restriction: only numeric types are allowed
        static_assert(std::is_arithmetic_v<T>,
            "ReadNumber<T> supports numeric types only");

        T Number;

        while (!(cin >> Number))
        {
            // Clear error flags (failbit, badbit)
            cin.clear();

            // Discard invalid input from the buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << ErrorMessage;
        }

        return Number;
    }

    /*
        ReadNumberBetween<T>
        --------------------
        Reads a numeric value and ensures it falls within a valid range.

        Design principles:
        - Reuses ReadNumber<T> (single responsibility).
        - Separates input reading from range validation.
        - Keeps logic simple and readable.

        Flow:
        1) Read a valid number.
        2) Validate it against the given range.
        3) Repeat until valid.
    */
    template <typename T>
    static T ReadNumberBetween(T From,
        T To,
        string ErrorMessage = "Number is not within range, enter again:\n")
    {
        T Number = ReadNumber<T>();

        while (!IsNumberBetween(Number, From, To))
        {
            cout << ErrorMessage;
            Number = ReadNumber<T>();
        }

        return Number;
    }

    /*
        IsValidDate
        -----------
        Thin wrapper around clsDate validation.

        Why keep this wrapper?
        - Improves readability at call sites.
        - Keeps date-related validation grouped in one utility class.
    */
    static bool IsValidDate(const clsDate& Date)
    {
        return clsDate::IsValidDate(Date);
    }

    /*
        ReadString
        ----------
        Safely reads a full line from std::cin, including spaces.

        Uses std::ws to:
        - Consume any leftover whitespace/newlines in the input buffer.
        - Prevent skipped input after numeric reads.
    */
    static string ReadString()
    {
        string S1;
        getline(cin >> ws, S1);
        return S1;
    }
};



