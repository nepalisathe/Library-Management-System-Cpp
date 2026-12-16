// student.cpp
// Definitions of the Student class declared in student.h

#include "student.h"
#include "utils.h"

#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

int Student::total_ = 0;                     // static members are defined once, outside the class
const int Student::MAX_BOOKS;
const int Student::CAPACITY;                 // the class only declared the value 200, this line gives it a home in memory

Student::Student() : batch_(0), sem_(0), year_(0) {
    // Person() runs first by itself: empty texts and Date() (no date)
}

//// A => BIT || B => BBS || C => BBA || D => +2 Science || E => +2 HM
string Student::programFromLetter(const string& letter) {
    return faculty_from_letter(letter);      // same A-E rule as the book shelves, written once in utils
}

//// STUDY YEAR FROM SEMESTER (BIT and BBA students)
int Student::yearFromSemester(int sem) {
    if (sem == 1 || sem == 2) return 1;
    if (sem == 3 || sem == 4) return 2;
    if (sem == 5 || sem == 6) return 3;
    return 4;
}

//// COUNT THE STUDENTS IN THE FILE (the screen messages are not here, the page that calls it shows them)
bool Student::countFromFile(const string& file) {
    total_ = 0;
    ifstream in(file.c_str());
    if (!in) {
        return false;                        // file is missing
    }
    Student s;
    while (in >> s) {                        // stops at the end, or at the first broken row (same as the old fscanf loop)
        total_++;
    }
    return true;
}

//// COUNT EXISTING STUDENTS IN THE BATCH & RETURN NEXT SEQUENCE NUMBER
int Student::nextSeq(int batch, const string& file) {
    ifstream in(file.c_str());
    if (!in) {
        return 1;
    }
    int count = 0;
    Student s;
    while (in >> s) {
        if (s.batch_ == batch) {
            count++;
        }
    }
    return count + 1;
}

//// BUILDS THE FORMATTED STUDENT ID FROM BATCH AND SEQUENCE:  KNA/025/001
void Student::generateId(const string& file) {
    int seq = nextSeq(batch_, file);
    ostringstream out;
    out << "KNA/" << setfill('0') << setw(3) << (batch_ % 100) << '/' << setw(3) << seq;
    id_ = out.str();
}

//// ADD THIS STUDENT AT THE END OF THE FILE
bool Student::appendToFile(const string& file) const {
    ofstream out(file.c_str(), ios::app);    // ios::app = "a" mode of fopen
    if (!out) {
        return false;
    }
    out << *this;                            // uses operator<< below
    return static_cast<bool>(out);           // false if the disk write failed
}

//// READ ONE ROW:  id|name|batch|program|sem|year|gender|phone|addr|dobYear|dobMth|dobDay
istream& operator>>(istream& in, Student& s) {
    string line;
    while (getline(in, line)) {              // skip empty lines, like the space in front of the old fscanf format did
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);     // a file saved with Windows line endings
        }
        if (line.find_first_not_of(" \t") != string::npos) {
            break;                           // found a row with something in it
        }
        line.clear();
    }
    if (line.empty()) {
        return in;                           // end of file: getline has already put "in" in the failed state
    }

    string batch, sem, year, dy, dm, dd;
    Student t;                               // work on a temporary so a broken row never half changes "s"
    istringstream row(line);
    getline(row, t.id_,      '|');
    getline(row, t.name_,    '|');
    getline(row, batch,      '|');
    getline(row, t.program_, '|');
    getline(row, sem,        '|');
    getline(row, year,       '|');
    getline(row, t.gender_,  '|');
    getline(row, t.phone_,   '|');
    getline(row, t.addr_,    '|');
    getline(row, dy,         '|');
    getline(row, dm,         '|');
    getline(row, dd);                        // the last field ends at the end of the line

    int b, se, yr, y, m, d;
    if (row.fail() ||
        !to_int(batch, b) || !to_int(sem, se) || !to_int(year, yr) ||
        !to_int(dy, y)    || !to_int(dm, m)   || !to_int(dd, d)) {
        in.clear(ios::failbit);              // missing field or a letter where a number should be.
                                             // clear(failbit) also drops eofbit, so the caller can tell
                                             // "broken row" (eof() is false) from "clean end of file" (eof() is true)
        return in;
    }

    t.batch_ = b;  t.sem_ = se;  t.year_ = yr;
    t.dob_ = Date(y, m, d);
    s = t;
    return in;
}

//// WRITE ONE ROW (same format the old fprintf used)
ostream& operator<<(ostream& out, const Student& s) {
    return out << s.id_ << '|' << s.name_ << '|' << s.batch_ << '|' << s.program_ << '|'
               << s.sem_ << '|' << s.year_ << '|' << s.gender_ << '|' << s.phone_ << '|'
               << s.addr_ << '|' << s.dob_.toFileText(false) << '\n';
}
