// date.cpp
// Definitions of the Date class declared in date.h

#include "date.h"

#include <ctime>        // time(), localtime()
#include <cstdlib>      // atoi()
#include <sstream>      // ostringstream
#include <iomanip>      // setw, setfill

using namespace std;

Date::Date(int year, int mth, int day)
    : year_(year), mth_(mth), day_(day) {
    // the part after ':' is the initializer list, it fills the members directly
}

//// TAKES TODAY'S DATE FROM THE COMPUTER (replaces get_year_mth_day)
Date Date::today() {
    time_t t = time(NULL);
    tm* now = localtime(&t);
    return Date(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
}

//// BUILDS A DATE FROM THE THREE TEXT PIECES READ FROM A FILE ROW
Date Date::fromText(const string& year, const string& mth, const string& day) {
    return Date(atoi(year.c_str()), atoi(mth.c_str()), atoi(day.c_str()));
}

//// LEAP YEAR: every 4th year, except full centuries, except every 400th year
bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

//// HOW MANY DAYS HAS THIS MONTH
int Date::daysInMonth(int year, int mth) {
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mth == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[mth - 1];
}

//// "ONE MONTH LATER": 2026/07/05 -> 2026/08/05 ,  2026/01/31 -> 2026/02/28 ,  2026/12/15 -> 2027/01/15
Date Date::addMonths(int count) const {
    int total = year_ * 12 + (mth_ - 1) + count;     // months counted from year 0
    int y = total / 12;
    int m = total % 12 + 1;
    int d = day_;
    int last = daysInMonth(y, m);
    if (d > last) {
        d = last;                                    // 31 Jan + 1 month has no 31 Feb, so use the last day
    }
    return Date(y, m, d);
}

//// DAYS FROM 1970/01/01 (the well known "days from civil" way, correct for every leap year)
int Date::dayNumber() const {
    int y = year_ - (mth_ <= 2 ? 1 : 0);
    int era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - era * 400;
    int doy = (153 * (mth_ + (mth_ > 2 ? -3 : 9)) + 2) / 5 + day_ - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int Date::daysBetween(const Date& from, const Date& to) {
    return to.dayNumber() - from.dayNumber();
}

//// FOR THE SCREEN:  2082/05/08
string Date::toScreenText() const {
    ostringstream out;
    out << setfill('0') << setw(4) << year_ << '/'
        << setw(2) << mth_ << '/'
        << setw(2) << day_;
    return out.str();
}

//// FOR THE FILES:  year|mth|day  (padded or not, to match your old fprintf formats)
string Date::toFileText(bool padded) const {
    ostringstream out;
    if (padded) {
        out << setfill('0') << setw(4) << year_ << '|'
            << setw(2) << mth_ << '|'
            << setw(2) << day_;
    } else {
        out << year_ << '|' << mth_ << '|' << day_;
    }
    return out.str();
}

ostream& operator<<(ostream& out, const Date& d) {
    return out << d.toScreenText();
}
