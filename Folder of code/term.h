// term.h
// Term: which HALF of the year the college is running.
// The college runs the ODD semesters (1, 3, 5, 7) in one half of the year and the EVEN semesters
// (2, 4, 6, 8) in the other half, so students of both kinds can never study at the same time.
// The running half is saved in term.txt as ONE word:  ODD  or  EVEN.   (A missing file means ODD.)

#ifndef TERM_H
#define TERM_H

#include <string>

class Term {
public:
    static bool isOdd(const std::string& file = "term.txt");          // true = odd semesters are running
    static bool save(bool odd, const std::string& file = "term.txt"); // safe swap through term.tmp

    static bool accepts(int sem, bool odd);        // is semester "sem" (1..8) allowed in this half ?
    static std::string halfName(bool odd);         // "ODD (1,3,5,7)"  or  "EVEN (2,4,6,8)"
};

#endif
