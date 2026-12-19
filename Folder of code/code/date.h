// date.h
// Date class: one year/month/day value. Replaces struct date_of_birth and get_year_mth_day().
// It is used for a student's birth date and for the date a book copy was issued.

#ifndef DATE_H
#define DATE_H

#include <string>
#include <iostream>

class Date {
private:
    int year_;
    int mth_;
    int day_;

public:
    // Date()            -> 0000/00/00, the "no date" value (what an AVAILABLE copy stores)
    // Date(2060, 5, 8)  -> a real date
    Date(int year = 0, int mth = 0, int day = 0);

    static Date today();                       // today's date from the computer clock
    static Date fromText(const std::string& year,
                         const std::string& mth,
                         const std::string& day);   // builds a Date from the 3 text pieces of a file row

    int getYear() const { return year_; }
    int getMth()  const { return mth_;  }
    int getDay()  const { return day_;  }
    bool isSet()  const { return year_ != 0; }       // false for the "no date" value

    // ---- calendar maths (needed by the fine rules) ----
    static bool isLeapYear(int year);
    static int  daysInMonth(int year, int mth);            // 28, 29, 30 or 31
    Date addMonths(int count) const;                       // same day number, cut to the last day of a shorter month
    int  dayNumber() const;                                // days counted from 1970/01/01 (only used to subtract two dates)
    static int daysBetween(const Date& from, const Date& to);   // to - from, negative if "to" is the earlier date

    std::string toScreenText() const;                // "2082/05/08"  (always padded, same as %04d/%02d/%02d)
    std::string toFileText(bool padded = false) const;
                                                     // padded = false -> "2055|9|19"   (student.txt)
                                                     // padded = true  -> "2026|07|05"  (bk_00X.txt)
};

// lets you write:  cout << someDate;
std::ostream& operator<<(std::ostream& out, const Date& d);

#endif
