// activity.cpp
#include "activity.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdio>

using namespace std;

Activity::Activity() : hour_(0), minute_(0), bookNo_(0), copyNo_(0), fine_(0) {}

Activity Activity::now(const string& action, const string& memberId, int bookNo, int copyNo, int fine) {
    Activity a;
    a.on_       = Date::today();
    time_t t    = time(NULL);
    tm* local   = localtime(&t);
    if (local != NULL) {
        a.hour_   = local->tm_hour;
        a.minute_ = local->tm_min;
    }
    a.action_   = action;
    a.memberId_ = memberId;
    a.bookNo_   = bookNo;
    a.copyNo_   = copyNo;
    a.fine_     = fine;
    return a;
}

string Activity::whenText() const {
    char buf[8];
    sprintf(buf, " %02d:%02d", hour_, minute_);
    return on_.toScreenText() + buf;
}

bool Activity::appendToFile(const string& file) const {
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return false;
    }
    out << *this;
    return static_cast<bool>(out);
}

//// THE NEWEST ROWS: the whole file is read, only the last "maxRows" rows are kept
vector<Activity> Activity::loadNewest(int maxRows, const string& file) {
    vector<Activity> all;
    ifstream in(file.c_str());
    Activity a;
    while (in >> a) {                                  // a broken row stops the reading, the rows before it are still shown
        all.push_back(a);
    }
    if (maxRows >= 0 && static_cast<int>(all.size()) > maxRows) {
        all.erase(all.begin(), all.end() - maxRows);
    }
    return all;
}

istream& operator>>(istream& in, Activity& a) {
    string line;
    while (getline(in, line)) {                        // skip empty lines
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

    string part[10];
    istringstream row(line);
    for (int i = 0; i < 9; i++) {
        getline(row, part[i], '|');
    }
    getline(row, part[9]);

    int y, m, d, hh, mm, bookNo, copyNo, fine;
    if (row.fail() ||
        !to_int(part[0], y) || !to_int(part[1], m) || !to_int(part[2], d) ||
        !to_int(part[3], hh) || !to_int(part[4], mm) ||
        (part[5] != "ISSUE" && part[5] != "RETURN" && part[5] != "RENEW") ||
        !to_int(part[7], bookNo) || !to_int(part[8], copyNo) || !to_int(part[9], fine)) {
        in.clear(ios::failbit);
        return in;
    }
    Activity temp;
    temp.on_ = Date(y, m, d);
    temp.hour_ = hh;
    temp.minute_ = mm;
    temp.action_ = part[5];
    temp.memberId_ = part[6];
    temp.bookNo_ = bookNo;
    temp.copyNo_ = copyNo;
    temp.fine_ = fine;
    a = temp;
    return in;
}

ostream& operator<<(ostream& out, const Activity& a) {
    return out << a.on_.toFileText(true) << '|' << a.hour_ << '|' << a.minute_ << '|'
               << a.action_ << '|' << a.memberId_ << '|' << a.bookNo_ << '|' << a.copyNo_ << '|' << a.fine_ << '\n';
}
