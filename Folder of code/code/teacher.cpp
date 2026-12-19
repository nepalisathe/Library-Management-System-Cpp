// teacher.cpp
// Definitions of the Teacher class declared in teacher.h

#include "teacher.h"
#include "utils.h"

#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

int Teacher::total_ = 0;
const int Teacher::CAPACITY;
const int Teacher::MAX_BOOKS;

//// COUNT THE TEACHERS IN THE FILE (false if the file does not exist)
bool Teacher::countFromFile(const string& file) {
    total_ = 0;
    ifstream in(file.c_str());
    if (!in) {
        return false;
    }
    Teacher t;
    while (in >> t) {
        total_++;
    }
    return true;
}

//// BUILDS THE ID  KNA/T/001  FROM THE HIGHEST NUMBER ALREADY IN THE FILE
void Teacher::generateId(const string& file) {
    int highest = 0;
    ifstream in(file.c_str());
    Teacher t;
    while (in >> t) {
        int n = 0;
        if (to_int(t.id_.substr(6), n) && n > highest) {      // after "KNA/T/"
            highest = n;
        }
    }
    ostringstream out;
    out << "KNA/T/" << setfill('0') << setw(3) << (highest + 1);
    id_ = out.str();
}

//// ADD THIS TEACHER AT THE END OF THE FILE
bool Teacher::appendToFile(const string& file) const {
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return false;
    }
    out << *this;
    return static_cast<bool>(out);
}

//// READ ONE ROW (same rules as Student: blank lines skipped, a broken row leaves "in" failed but not at eof)
istream& operator>>(istream& in, Teacher& t) {
    string line;
    while (getline(in, line)) {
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

    string dy, dm, dd;
    Teacher tmp;
    istringstream row(line);
    getline(row, tmp.id_,         '|');
    getline(row, tmp.name_,       '|');
    getline(row, tmp.department_, '|');
    getline(row, tmp.gender_,     '|');
    getline(row, tmp.phone_,      '|');
    getline(row, tmp.addr_,       '|');
    getline(row, dy,              '|');
    getline(row, dm,              '|');
    getline(row, dd);

    int y, m, d;
    if (row.fail() || !to_int(dy, y) || !to_int(dm, m) || !to_int(dd, d) || !is_teacher_id(tmp.id_)) {
        in.clear(ios::failbit);
        return in;
    }
    tmp.dob_ = Date(y, m, d);
    t = tmp;
    return in;
}

//// WRITE ONE ROW
ostream& operator<<(ostream& out, const Teacher& t) {
    return out << t.id_ << '|' << t.name_ << '|' << t.department_ << '|' << t.gender_ << '|'
               << t.phone_ << '|' << t.addr_ << '|' << t.dob_.toFileText(false) << '\n';
}
