// waiting.h
// Waiting = one member waiting in the QUEUE for a book whose copies are all issued out (one row of queue.txt).
//
// ROW:  seq|memberId|bookNo|year|mth|day
//       seq    = the place number of the member in the line of THIS BOOK (highest seq of the same book + 1),
//                so every book has its own line: 1, 2, 3 ... (a member waiting for book 2 never stands behind book 1).
// TOKEN: what the librarian sees and types = "BID" + book no (3 digits) + "-" + seq (3 digits), eg. BID002-001.
// RULES: one member can wait for one book only once; the row is removed when the member takes a copy of that book.
// The notification itself ("a copy came back") is NOT sent by this program, it is a future work of the project.

#ifndef WAITING_H
#define WAITING_H

#include <string>
#include <vector>
#include <iostream>
#include "date.h"

class Waiting {
public:
    enum AddResult { ADDED, ALREADY_WAITING, CANT_WRITE };

private:
    int         token_;                       // the seq of the row (place in the line of the book)
    std::string memberId_;
    int         bookNo_;
    Date        requestedOn_;

public:
    Waiting();
    Waiting(int token, const std::string& memberId, int bookNo, const Date& requestedOn);

    int                getToken()       const { return token_;       }   // the place number (seq)
    std::string        tokenText()      const { return tokenText(bookNo_, token_); }   // "BID002-001"
    static std::string tokenText(int bookNo, int seq);
    const std::string& getMemberId()    const { return memberId_;    }
    int                getBookNo()      const { return bookNo_;      }
    const Date&        getRequestedOn() const { return requestedOn_; }

    // ---- the whole queue ----
    static std::vector<Waiting> loadAll(const std::string& file = "queue.txt");   // missing file = empty queue
    static bool saveAll(const std::vector<Waiting>& all, const std::string& file = "queue.txt");   // safe save (copy.txt, then rename)

    // ---- what the screens need ----
    static AddResult add(const std::string& memberId, int bookNo, const Date& on, int& seq,
                         const std::string& file = "queue.txt");      // seq = the new place number, or the old one if ALREADY_WAITING
    static int  peopleAhead(int bookNo, int token, const std::string& file = "queue.txt");   // members of the same book with a smaller token
    static int  countForBook(int bookNo, const std::string& file = "queue.txt");
    static int  countAll(const std::string& file = "queue.txt");
    static bool removeFor(const std::string& memberId, int bookNo, const std::string& file = "queue.txt");   // true if a row was removed
    static bool removeByTokenText(const std::string& text, const std::string& file = "queue.txt");        // eg. "bid002-001" (any letter case), true if a row was removed
    static bool clearAll(const std::string& file = "queue.txt");

    friend std::istream& operator>>(std::istream& in, Waiting& w);
    friend std::ostream& operator<<(std::ostream& out, const Waiting& w);
};

#endif
