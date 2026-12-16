// admin.cpp
// Definitions of the Admin class declared in admin.h

#include "admin.h"
#include "utils.h"

#include <fstream>
#include <sstream>
#include <cstdio>        // remove, rename
#include <cctype>        // isdigit

using namespace std;

//// A SIMPLE HASH (FNV-1a, 64 bit). Same text always gives the same 16 letters/digits, and the text cannot be read back.
//// NOTE: this only hides the secrets from someone who opens admin.txt. It is NOT strong security.
//// (std::hash is not used because it may give other numbers on another compiler.)
string Admin::hashText(const string& kind, const string& text) {
    const string salted = "LADC-LMS-2082|" + kind + "|" + text;
    unsigned long long h = 14695981039346656037ULL;
    for (size_t i = 0; i < salted.size(); i++) {
        h ^= static_cast<unsigned char>(salted[i]);
        h *= 1099511628211ULL;
    }
    ostringstream out;
    out << hex << h;
    string result = out.str();
    while (result.size() < 16) {
        result = "0" + result;
    }
    return result;
}

Admin::Admin() {
    userHash_ = hashText("U", defaultUser());
    passHash_ = hashText("P", defaultPassword());
    pinHash_  = hashText("N", defaultPin());
}

//// LOAD admin.txt. A missing or broken file keeps the defaults, so the forced change happens again.
bool Admin::load(const string& file) {
    *this = Admin();
    ifstream in(file.c_str());
    if (!in) {
        return false;
    }
    Admin t;
    if (!(in >> t)) {
        return false;
    }
    *this = t;
    return true;
}

//// SAVE through a temporary file, then swap (same pattern as the other files)
bool Admin::save(const string& file) const {
    {
        ofstream out("admin.tmp");
        if (!out) {
            return false;
        }
        out << *this;
        if (!out) {
            return false;
        }
    }
    remove(file.c_str());
    return rename("admin.tmp", file.c_str()) == 0;
}

bool Admin::userMatches(const string& user) const     { return userHash_ == hashText("U", user); }
bool Admin::passwordMatches(const string& pass) const { return passHash_ == hashText("P", pass); }
bool Admin::pinMatches(const string& pin) const       { return pinHash_  == hashText("N", pin); }

bool Admin::loginIsDefault() const {
    return userMatches(defaultUser()) && passwordMatches(defaultPassword());
}
bool Admin::pinIsDefault() const {
    return pinMatches(defaultPin());
}

//// RULES FOR NEW SECRETS ("" means fine)
string Admin::checkNewUsername(const string& text) {
    if (static_cast<int>(text.size()) < MIN_USERNAME) return "USERNAME MUST HAVE AT LEAST 4 CHARACTERS";
    if (text == defaultUser())                        return "THE DEFAULT USERNAME CANNOT BE USED AGAIN";
    return "";
}
string Admin::checkNewPassword(const string& text) {
    if (static_cast<int>(text.size()) < MIN_PASSWORD) return "PASSWORD MUST HAVE AT LEAST 8 CHARACTERS";
    if (text == defaultPassword())                    return "THE DEFAULT PASSWORD CANNOT BE USED AGAIN";
    return "";
}
string Admin::checkNewPin(const string& text) {
    if (text.size() != 4)                             return "PIN MUST HAVE EXACTLY 4 DIGITS";
    for (size_t i = 0; i < text.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) return "PIN MUST HAVE DIGITS ONLY";
    }
    if (text == defaultPin())                         return "THE DEFAULT PIN CANNOT BE USED AGAIN";
    return "";
}
string Admin::checkLibrarianName(const string& text) {
    if (text.size() < 3)                              return "NAME MUST HAVE AT LEAST 3 CHARACTERS";
    if (text.find('|') != string::npos)               return "THE CHARACTER | CANNOT BE USED IN A NAME";
    return "";
}

//// READ THE ROW: userHash|passHash|pinHash|librarian   (a missing field = broken row)
istream& operator>>(istream& in, Admin& a) {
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
    Admin t;
    istringstream row(line);
    getline(row, t.userHash_,  '|');
    getline(row, t.passHash_,  '|');
    getline(row, t.pinHash_,   '|');
    getline(row, t.librarian_);
    if (row.fail() || t.userHash_.size() != 16 || t.passHash_.size() != 16 || t.pinHash_.size() != 16) {
        in.clear(ios::failbit);
        return in;
    }
    a = t;
    return in;
}

ostream& operator<<(ostream& out, const Admin& a) {
    return out << a.userHash_ << '|' << a.passHash_ << '|' << a.pinHash_ << '|' << a.librarian_ << '\n';
}
