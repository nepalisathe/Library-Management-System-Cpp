// term.cpp
// Definitions of the Term class declared in term.h

#include "term.h"
#include <fstream>
#include <cstdio>        // remove, rename

using namespace std;

bool Term::isOdd(const string& file) {
    ifstream fin(file.c_str());
    string word;
    if(fin >> word && word == "EVEN") {
        return false;
    }
    return true;                         // "ODD", a missing file or a broken file: odd is the default
}

bool Term::save(bool odd, const string& file) {
    string tmp = "term.tmp";
    {
        ofstream fout(tmp.c_str());
        if(!fout) {
            return false;
        }
        fout << (odd ? "ODD" : "EVEN") << "\n";
    }                                    // the braces close fout, so the file is complete before the swap
    remove(file.c_str());
    return rename(tmp.c_str(), file.c_str()) == 0;
}

bool Term::accepts(int sem, bool odd) {
    if(sem < 1 || sem > 8) {
        return false;
    }
    return (sem % 2 == 1) == odd;        // 1,3,5,7 give 1 (odd) ; 2,4,6,8 give 0 (even)
}

string Term::halfName(bool odd) {
    return odd ? "ODD (1,3,5,7)" : "EVEN (2,4,6,8)";
}
