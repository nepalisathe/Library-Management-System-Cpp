// fine.cpp
// Definitions of the Fine class declared in fine.h

#include "fine.h"
#include "utils.h"

#include <fstream>
#include <sstream>

using namespace std;

const int Fine::PER_DAY;
const int Fine::MAX_AMOUNT;

Fine::Fine() : bookNo_(0), copyNo_(0), daysLate_(0), amount_(0) {
}

Fine::Fine(const string& memberId, int bookNo, int copyNo,
           const Date& issuedOn, const Date& paidOn, int daysLate, int amount)
    : memberId_(memberId), bookNo_(bookNo), copyNo_(copyNo),
      issuedOn_(issuedOn), paidOn_(paidOn), daysLate_(daysLate), amount_(amount) {
}

//// THE LAST DAY THE BOOK CAN COME BACK FOR FREE
Date Fine::dueDate(const Date& issuedOn) {
    return issuedOn.addMonths(1);
}

//// HOW MANY DAYS AFTER THE DUE DATE IS "today" ? (0 on the due date itself and before it)
int Fine::daysLate(const Date& issuedOn, const Date& today) {
    if (!issuedOn.isSet()) {
        return 0;                              // a copy with no date can not be late
    }
    int days = Date::daysBetween(dueDate(issuedOn), today);
    return (days > 0) ? days : 0;
}

int Fine::amountFor(const Date& issuedOn, const Date& today) {
    int amount = daysLate(issuedOn, today) * PER_DAY;
    return (amount > MAX_AMOUNT) ? MAX_AMOUNT : amount;
}

//// THE FINE OF ONE COPY TODAY: only an ISSUED copy that a student holds can have one
int Fine::amountFor(const Copy& c, const Date& today) {
    if (c.isAvailable() || !appliesTo(c.getIsWith())) {
        return 0;
    }
    return amountFor(c.getIssuedOn(), today);
}

bool Fine::appliesTo(const string& memberId) {
    return !is_teacher_id(memberId);
}

//// ONE ROW:  memberId|bookNo|copyNo|issuedYear|mth|day|paidYear|mth|day|daysLate|amount
bool Fine::appendToFile(const string& file) const {
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return false;
    }
    out << *this;
    return static_cast<bool>(out);
}

int Fine::totalPaidBy(const string& memberId, const string& file) {
    ifstream in(file.c_str());
    int total = 0;
    Fine f;
    while (in >> f) {
        if (f.memberId_ == memberId) {
            total += f.amount_;
        }
    }
    return total;
}

istream& operator>>(istream& in, Fine& f) {
    string line;
    while (getline(in, line)) {                       // skip empty lines
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.find_first_not_of(" \t") != string::npos) {
            break;
        }
        line.clear();
    }
    if (line.empty()) {
        return in;
    }

    string part[11];
    istringstream row(line);
    for (int i = 0; i < 10; i++) {
        getline(row, part[i], '|');
    }
    getline(row, part[10]);

    int bookNo, copyNo, iy, im, id, py, pm, pd, days, amount;
    if (row.fail() ||
        !to_int(part[1], bookNo) || !to_int(part[2], copyNo) ||
        !to_int(part[3], iy) || !to_int(part[4], im) || !to_int(part[5], id) ||
        !to_int(part[6], py) || !to_int(part[7], pm) || !to_int(part[8], pd) ||
        !to_int(part[9], days) || !to_int(part[10], amount)) {
        in.clear(ios::failbit);
        return in;
    }
    f = Fine(part[0], bookNo, copyNo, Date(iy, im, id), Date(py, pm, pd), days, amount);
    return in;
}

ostream& operator<<(ostream& out, const Fine& f) {
    return out << f.memberId_ << '|' << f.bookNo_ << '|' << f.copyNo_ << '|'
               << f.issuedOn_.toFileText(true) << '|' << f.paidOn_.toFileText(true) << '|'
               << f.daysLate_ << '|' << f.amount_ << '\n';
}
