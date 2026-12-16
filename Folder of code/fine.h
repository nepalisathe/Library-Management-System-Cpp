// fine.h
// Fine = the rules of the late fine (what is due, how much) AND one row of fines.txt (a fine that was paid).
//
// RULES:  a student must bring a book back within ONE MONTH of the issue date (same day number, next month;
//         31 Jan + 1 month = last day of Feb). After that day the fine is Rs 1 for EVERY day. Max shown: Rs 9999.
//         Teachers never pay a fine.

#ifndef FINE_H
#define FINE_H

#include <string>
#include <iostream>
#include "date.h"
#include "book.h"

class Fine {
public:
    static const int PER_DAY    = 1;        // Rs for each late day
    static const int MAX_AMOUNT = 9999;     // the fine column has 4 digits

private:
    // ---- one paid fine = one row of fines.txt ----
    std::string memberId_;
    int  bookNo_;
    int  copyNo_;
    Date issuedOn_;                         // issue date of the copy at the time (the one the fine was counted from)
    Date paidOn_;
    int  daysLate_;
    int  amount_;

public:
    Fine();
    Fine(const std::string& memberId, int bookNo, int copyNo,
         const Date& issuedOn, const Date& paidOn, int daysLate, int amount);

    int getAmount() const { return amount_; }

    // ---- the rules (no object needed) ----
    static Date dueDate(const Date& issuedOn);                       // issue date + 1 month
    static int  daysLate(const Date& issuedOn, const Date& today);   // 0 while it is not late
    static int  amountFor(const Date& issuedOn, const Date& today);  // days late x Rs 1, never more than 9999
    static int  amountFor(const Copy& c, const Date& today);         // 0 if free, or held by a teacher
    static bool appliesTo(const std::string& memberId);              // false for teachers

    // ---- the file of paid fines ----
    bool appendToFile(const std::string& file = "fines.txt") const;                       // keeps this paid fine
    static int totalPaidBy(const std::string& memberId, const std::string& file = "fines.txt");   // all Rs paid so far

    friend std::istream& operator>>(std::istream& in, Fine& f);
    friend std::ostream& operator<<(std::ostream& out, const Fine& f);
};

#endif
