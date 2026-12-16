// waiting.cpp
#include "waiting.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <cstdio>

using namespace std;

Waiting::Waiting() : token_(0), bookNo_(0) {}

Waiting::Waiting(int token, const string& memberId, int bookNo, const Date& requestedOn)
    : token_(token), memberId_(memberId), bookNo_(bookNo), requestedOn_(requestedOn) {}

vector<Waiting> Waiting::loadAll(const string& file) {
    vector<Waiting> all;
    ifstream in(file.c_str());
    Waiting w;
    while (in >> w) {
        all.push_back(w);
    }
    return all;
}

//// SAFE SAVE: write copy.txt first, then replace the real file (same idea as the other files of the project)
bool Waiting::saveAll(const vector<Waiting>& all, const string& file) {
    {
        ofstream out("copy.txt");
        if (!out) {
            return false;
        }
        for (size_t i = 0; i < all.size(); i++) {
            out << all[i];
        }
        if (!out) {
            return false;
        }
    }
    remove(file.c_str());
    return rename("copy.txt", file.c_str()) == 0;
}

string Waiting::tokenText(int bookNo, int seq) {
    char buf[32];
    sprintf(buf, "BID%03d-%03d", bookNo, seq);
    return buf;
}

Waiting::AddResult Waiting::add(const string& memberId, int bookNo, const Date& on, int& seq, const string& file) {
    const vector<Waiting> all = loadAll(file);
    int highest = 0;                                   // the highest place number of THIS book only
    for (size_t i = 0; i < all.size(); i++) {
        if (all[i].bookNo_ != bookNo) {
            continue;
        }
        if (all[i].memberId_ == memberId) {            // no duplicates
            seq = all[i].token_;
            return ALREADY_WAITING;
        }
        if (all[i].token_ > highest) {
            highest = all[i].token_;
        }
    }
    seq = highest + 1;
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return CANT_WRITE;
    }
    out << Waiting(seq, memberId, bookNo, on);
    return out ? ADDED : CANT_WRITE;
}

int Waiting::peopleAhead(int bookNo, int token, const string& file) {
    const vector<Waiting> all = loadAll(file);
    int ahead = 0;
    for (size_t i = 0; i < all.size(); i++) {
        if (all[i].bookNo_ == bookNo && all[i].token_ < token) {
            ahead++;
        }
    }
    return ahead;
}

int Waiting::countForBook(int bookNo, const string& file) {
    const vector<Waiting> all = loadAll(file);
    int count = 0;
    for (size_t i = 0; i < all.size(); i++) {
        if (all[i].bookNo_ == bookNo) {
            count++;
        }
    }
    return count;
}

int Waiting::countAll(const string& file) {
    return static_cast<int>(loadAll(file).size());
}

bool Waiting::removeFor(const string& memberId, int bookNo, const string& file) {
    const vector<Waiting> all = loadAll(file);
    vector<Waiting> keep;
    for (size_t i = 0; i < all.size(); i++) {
        if (!(all[i].memberId_ == memberId && all[i].bookNo_ == bookNo)) {
            keep.push_back(all[i]);
        }
    }
    if (keep.size() == all.size()) {
        return false;                                  // the member was not waiting for this book
    }
    return saveAll(keep, file);
}

bool Waiting::removeByTokenText(const string& text, const string& file) {
    const string wanted = to_upper(text);
    const vector<Waiting> all = loadAll(file);
    vector<Waiting> keep;
    for (size_t i = 0; i < all.size(); i++) {
        if (all[i].tokenText() != wanted) {
            keep.push_back(all[i]);
        }
    }
    if (keep.size() == all.size()) {
        return false;
    }
    return saveAll(keep, file);
}

bool Waiting::clearAll(const string& file) {
    return saveAll(vector<Waiting>(), file);
}

istream& operator>>(istream& in, Waiting& w) {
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

    string part[6];
    istringstream row(line);
    for (int i = 0; i < 5; i++) {
        getline(row, part[i], '|');
    }
    getline(row, part[5]);

    int token, bookNo, y, m, d;
    if (row.fail() || part[1].empty() ||
        !to_int(part[0], token) || !to_int(part[2], bookNo) ||
        !to_int(part[3], y) || !to_int(part[4], m) || !to_int(part[5], d)) {
        in.clear(ios::failbit);
        return in;
    }
    w = Waiting(token, part[1], bookNo, Date(y, m, d));
    return in;
}

ostream& operator<<(ostream& out, const Waiting& w) {
    return out << w.token_ << '|' << w.memberId_ << '|' << w.bookNo_ << '|' << w.requestedOn_.toFileText(true) << '\n';
}
