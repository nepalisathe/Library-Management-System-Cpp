// book.cpp
// Definitions of Copy and Book declared in book.h

#include "book.h"
#include "utils.h"
#include "fine.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>        // remove, rename

using namespace std;

int Book::total_ = 0;
const int Book::CAPACITY;                    // gives the declared constants a home in memory
const int Book::MAX_COPIES;

// ===========================================================================
//  Copy
// ===========================================================================
Copy::Copy(int bookNo, int copyNo)
    : bookNo_(bookNo), copyNo_(copyNo), status_("AVAILABLE"), isWith_("----------") {
    // issuedOn_ starts as Date() = no date
}

//// A MEMBER TAKES THIS COPY
void Copy::issueTo(const string& studentId, const Date& on) {
    status_ = "ISSUED";
    isWith_ = studentId;
    issuedOn_ = on;
}

//// THE COPY COMES BACK: same values a brand new copy has
void Copy::giveBack() {
    status_ = "AVAILABLE";
    isWith_ = "----------";
    issuedOn_ = Date();
}

//// A RENEWAL: nothing else changes, the one month starts again from "on"
void Copy::renewOn(const Date& on) {
    issuedOn_ = on;
}

//// READ ONE ROW:  bookNo|copyNo|STATUS|isWith|year|mth|day
istream& operator>>(istream& in, Copy& c) {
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
        return in;                                    // end of file
    }

    string bookNo, copyNo, dy, dm, dd;
    Copy t;                                           // temporary, so a broken row never half changes "c"
    istringstream row(line);
    getline(row, bookNo,    '|');
    getline(row, copyNo,    '|');
    getline(row, t.status_, '|');
    getline(row, t.isWith_, '|');
    getline(row, dy,        '|');
    getline(row, dm,        '|');
    getline(row, dd);

    int b, n, y, m, d;
    if (row.fail() ||
        !to_int(bookNo, b) || !to_int(copyNo, n) ||
        !to_int(dy, y) || !to_int(dm, m) || !to_int(dd, d)) {
        in.clear(ios::failbit);                       // broken row (eof() stays false, like with Student)
        return in;
    }
    t.bookNo_ = b;  t.copyNo_ = n;
    t.issuedOn_ = Date(y, m, d);
    c = t;
    return in;
}

//// WRITE ONE ROW (dates always padded: 0000|00|00 and 2026|07|05, like the C fprintf)
ostream& operator<<(ostream& out, const Copy& c) {
    return out << c.bookNo_ << '|' << c.copyNo_ << '|' << c.status_ << '|' << c.isWith_ << '|'
               << c.issuedOn_.toFileText(true) << '\n';
}

// ===========================================================================
//  Book
// ===========================================================================
Book::Book() : uniqueNo_(0), copies_(0) {
}

void Book::setCopies(int v) {
    copies_ = (v > MAX_COPIES) ? MAX_COPIES : v;
}

int Book::availableCount() const {
    int n = 0;
    for (size_t i = 0; i < copyList_.size(); i++) {
        if (copyList_[i].isAvailable()) {
            n++;
        }
    }
    return n;
}

//// 7 -> "bk_007.txt"
string Book::copiesFileName(int no) {
    ostringstream out;
    out << "bk_" << setfill('0') << setw(3) << no << ".txt";
    return out.str();
}

string Book::shelfFromLetter(const string& letter) {
    return faculty_from_letter(letter);
}

//// COUNT THE BOOKS IN bk_table.txt
bool Book::countFromFile(const string& file) {
    total_ = 0;
    ifstream in(file.c_str());
    if (!in) {
        return false;
    }
    Book b;
    while (in >> b) {
        total_++;
    }
    return true;
}

//// HOW MANY ROWS THE TABLE HAS AND WHICH NUMBER THE LAST ROW CARRIES (used to give the next book its number)
bool Book::tableInfo(int& rows, int& lastNo, const string& file) {
    rows = 0;
    lastNo = 0;                              // the C version never set this, so an empty table read garbage
    ifstream in(file.c_str());
    if (!in) {
        return false;
    }
    Book b;
    while (in >> b) {
        lastNo = b.uniqueNo_;
        rows++;
    }
    return true;
}

//// FIND THE ROW OF BOOK NUMBER "no" IN THE TABLE
Book::TableResult Book::find(int no, Book& out, const string& file) {
    ifstream in(file.c_str());
    if (!in) {
        return NO_FILE;
    }
    Book b;
    while (in >> b) {
        if (b.uniqueNo_ == no) {
            out = b;
            return FOUND;
        }
    }
    return NOT_FOUND;
}

//// ADD THIS BOOK AT THE END OF THE TABLE
bool Book::appendToTable(const string& file) const {
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return false;
    }
    out << *this;
    return static_cast<bool>(out);
}

//// START bk_NNN.txt WITH ONE NEW AVAILABLE COPY FOR EVERY REGISTERED COPY
bool Book::createCopiesFile() const {
    ofstream out(copiesFileName(uniqueNo_).c_str(), ios::app);
    if (!out) {
        return false;
    }
    for (int k = 1; k <= copies_; k++) {
        out << Copy(uniqueNo_, k);           // Copy(book, copy) gives the AVAILABLE default values
    }
    return static_cast<bool>(out);
}

//// READ bk_NNN.txt INTO copyList_
Book::LoadResult Book::loadCopies() {
    copyList_.clear();
    ifstream in(copiesFileName(uniqueNo_).c_str());
    if (!in) {
        return LOAD_NO_FILE;
    }
    Copy c;
    while (in >> c) {
        copyList_.push_back(c);
    }
    return in.eof() ? LOAD_OK : LOAD_BROKEN_ROW;
}

//// GOES THROUGH EVERY BOOK AND ADDS UP WHAT THIS MEMBER HOLDS NOW AND THE FINE THAT IS PENDING TODAY
//// EVERY COPY THE MEMBER HOLDS NOW, IN BOOK ORDER
vector<Holding> Book::listHeldBy(const string& memberId, const Date& today, const string& file) {
    vector<Holding> result;
    ifstream in(file.c_str());
    Book b;
    while (in >> b) {
        b.loadCopies();                       // a missing file or a broken row just means fewer copies are seen
        const vector<Copy>& list = b.getCopyList();
        for (size_t i = 0; i < list.size(); i++) {
            if (list[i].getIsWith() == memberId) {
                Holding h;
                h.bookNo   = b.getUniqueNo();
                h.title    = b.getTitle();
                h.author   = b.getAuthor();
                h.copyNo   = list[i].getCopyNo();
                h.issuedOn = list[i].getIssuedOn();
                h.fine     = Fine::amountFor(list[i], today);
                result.push_back(h);
            }
        }
    }
    return result;
}

//// HOW MANY COPIES THE MEMBER HOLDS AND THE FINE DUE TODAY (the same list, only added up)
void Book::holdingsOf(const string& memberId, const Date& today, int& booksHeld, int& pendingFine, const string& file) {
    const vector<Holding> held = listHeldBy(memberId, today, file);
    booksHeld = static_cast<int>(held.size());
    pendingFine = 0;
    for (size_t i = 0; i < held.size(); i++) {
        pendingFine += held[i].fine;
    }
}

//// WRITE EVERY COPY BACK TO bk_NNN.txt  (copy.txt is written first, the real file is replaced only after that worked)
Book::SaveResult Book::saveCopies() const {
    {
        ofstream out("copy.txt");
        if (!out) {
            return SAVE_CANT_WRITE;
        }
        for (size_t i = 0; i < copyList_.size(); i++) {
            out << copyList_[i];
        }
        if (!out) {                           // disk full etc.: the real file is still untouched
            return SAVE_CANT_WRITE;
        }
    }                                         // "out" closes here, so the data is really in copy.txt
    string real = copiesFileName(uniqueNo_);
    remove(real.c_str());
    if (rename("copy.txt", real.c_str()) != 0) {
        return SAVE_RENAME_FAILED;
    }
    return SAVE_OK;
}

//// WHICH COPY IS THIS MEMBER HOLDING ? (-1 = none)
int Book::indexOfHolder(const string& studentId) const {
    for (size_t i = 0; i < copyList_.size(); i++) {
        if (copyList_[i].getIsWith() == studentId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

//// WHERE IS COPY NUMBER "copyNo" IN THE LIST ? (-1 = no such copy)
int Book::indexOfCopy(int copyNo) const {
    for (size_t i = 0; i < copyList_.size(); i++) {
        if (copyList_[i].getCopyNo() == copyNo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

//// READ ONE ROW:  uniqueNo|title|author|shelf|copies
istream& operator>>(istream& in, Book& b) {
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

    string no, copies;
    Book t;
    istringstream row(line);
    getline(row, no,        '|');
    getline(row, t.title_,  '|');
    getline(row, t.author_, '|');
    getline(row, t.shelf_,  '|');
    getline(row, copies);

    int n, c;
    if (row.fail() || !to_int(no, n) || !to_int(copies, c)) {
        in.clear(ios::failbit);
        return in;
    }
    t.uniqueNo_ = n;
    t.copies_ = c;                           // read as it is: only the add screen limits it to 99
    b = t;
    return in;
}

//// WRITE ONE ROW
ostream& operator<<(ostream& out, const Book& b) {
    return out << b.uniqueNo_ << '|' << b.title_ << '|' << b.author_ << '|' << b.shelf_ << '|' << b.copies_ << '\n';
}

//// HOW MANY COPIES OF THE BOOK ARE ON THE SHELF NOW (the AVAILABLE column of the book tables)
int Book::availableOf(int bookNo) {
    Book b;
    b.setUniqueNo(bookNo);
    if (b.loadCopies() == LOAD_NO_FILE) {
        return -1;
    }
    return b.availableCount();
}
