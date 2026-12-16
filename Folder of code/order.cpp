// order.cpp
#include "order.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <cstdio>

using namespace std;

OrderItem::OrderItem() : copies_(0) {}

OrderItem::OrderItem(const string& title, const string& author, int copies, const string& edition, const string& faculty)
    : title_(clean(title)), author_(clean(author)), copies_(copies), edition_(clean(edition)), faculty_(faculty) {}

string OrderItem::clean(const string& text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i++) {
        if (out[i] == '|') {
            out[i] = '/';
        }
    }
    return out;
}

bool OrderItem::sameBookAs(const OrderItem& other) const {
    return to_upper(title_) == to_upper(other.title_) &&
           to_upper(author_) == to_upper(other.author_) &&
           to_upper(edition_) == to_upper(other.edition_);
}

vector<OrderItem> OrderItem::loadAll(const string& file) {
    vector<OrderItem> all;
    ifstream in(file.c_str());
    OrderItem o;
    while (in >> o) {
        all.push_back(o);
    }
    return all;
}

bool OrderItem::saveAll(const vector<OrderItem>& all, const string& file) {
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

bool OrderItem::append(const OrderItem& item, const string& file) {
    ofstream out(file.c_str(), ios::app);
    if (!out) {
        return false;
    }
    out << item;
    return static_cast<bool>(out);
}

istream& operator>>(istream& in, OrderItem& o) {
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

    string part[5];
    istringstream row(line);
    for (int i = 0; i < 4; i++) {
        getline(row, part[i], '|');
    }
    getline(row, part[4]);

    int copies;
    if (row.fail() || part[0].empty() || !to_int(part[2], copies)) {
        in.clear(ios::failbit);
        return in;
    }
    o = OrderItem(part[0], part[1], copies, part[3], part[4]);
    return in;
}

ostream& operator<<(ostream& out, const OrderItem& o) {
    return out << o.title_ << '|' << o.author_ << '|' << o.copies_ << '|' << o.edition_ << '|' << o.faculty_ << '\n';
}
