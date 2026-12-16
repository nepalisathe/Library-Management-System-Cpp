// book.h
// Copy  = one physical copy of a book  (one row of bk_001.txt, bk_002.txt ...)
// Book  = one book title               (one row of bk_table.txt) and its list of copies

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>
#include <iostream>
#include "date.h"

// ---------------------------------------------------------------------------
// Copy: row of a bk_00N.txt file   bookNo|copyNo|STATUS|isWith|year|mth|day
// ---------------------------------------------------------------------------
class Copy {
private:
    int         bookNo_;
    int         copyNo_;
    std::string status_;                     // "AVAILABLE" or "ISSUED"
    std::string isWith_;                     // ID of the member holding it, or "----------"
    Date        issuedOn_;                   // date of issue, "no date" while AVAILABLE

public:
    // Copy(7, 3) is a brand new copy no. 3 of book no. 7: AVAILABLE, with nobody, no date.
    // These defaults replace the loop that filled every copy by hand in the C version.
    Copy(int bookNo = 0, int copyNo = 0);

    int                getBookNo()   const { return bookNo_;   }
    int                getCopyNo()   const { return copyNo_;   }
    const std::string& getStatus()   const { return status_;   }
    const std::string& getIsWith()   const { return isWith_;   }
    const Date&        getIssuedOn() const { return issuedOn_; }
    bool isAvailable() const { return status_ == "AVAILABLE"; }

    // the two things that can happen to a copy (the C version changed 5 fields by hand, twice, in two places)
    void issueTo(const std::string& studentId, const Date& on);   // status ISSUED, holder = id, date = on
    void giveBack();                                              // back to the AVAILABLE default values
    void renewOn(const Date& on);                                 // same member keeps it, the issue date restarts at "on"

    friend std::istream& operator>>(std::istream& in, Copy& c);
    friend std::ostream& operator<<(std::ostream& out, const Copy& c);
};

// ---------------------------------------------------------------------------
// Holding: one copy that a member holds now (one row of the "books taken" table)
// ---------------------------------------------------------------------------
struct Holding {
    int         bookNo;
    std::string title;
    std::string author;
    int         copyNo;
    Date        issuedOn;
    int         fine;                        // Rs to pay if it was returned today (0 for teachers)
    Holding() : bookNo(0), copyNo(0), fine(0) {}
};

// ---------------------------------------------------------------------------
// Book: row of bk_table.txt   uniqueNo|title|author|shelf|copies
// ---------------------------------------------------------------------------
class Book {
public:
    enum TableResult { FOUND, NO_FILE, NOT_FOUND };                   // answer of find()
    enum LoadResult  { LOAD_OK, LOAD_NO_FILE, LOAD_BROKEN_ROW };      // answer of loadCopies()
    enum SaveResult  { SAVE_OK, SAVE_CANT_WRITE, SAVE_RENAME_FAILED };// answer of saveCopies()

    static const int CAPACITY   = 200;       // was total_books_capacity
    static const int MAX_COPIES = 99;        // a book can have at most 99 copies

private:
    int         uniqueNo_;
    std::string title_;
    std::string author_;
    std::string shelf_;                      // "BIT", "BBS", "BBA", "+2 SCI", "+2 HM"
    int         copies_;                     // registered copies (number typed when the book was added)
    std::vector<Copy> copyList_;             // filled by loadCopies(), replaces copy[100] of the C version

    static int total_;                       // how many books are in bk_table.txt

public:
    Book();

    int                getUniqueNo() const { return uniqueNo_; }
    const std::string& getTitle()    const { return title_;    }
    const std::string& getAuthor()   const { return author_;   }
    const std::string& getShelf()    const { return shelf_;    }
    int                getCopies()   const { return copies_;   }
    const std::vector<Copy>& getCopyList() const { return copyList_; }

    void setUniqueNo(int v)                 { uniqueNo_ = v; }
    void setTitle (const std::string& v)    { title_  = v;   }
    void setAuthor(const std::string& v)    { author_ = v;   }
    void setShelf (const std::string& v)    { shelf_  = v;   }
    void setCopies(int v);                  // keeps at most MAX_COPIES (the old "controlling overflow" if)

    int availableCount() const;             // copies in copyList_ that are AVAILABLE

    // ---- rules and names ----
    static std::string copiesFileName(int no);                              // 7 -> "bk_007.txt"
    static std::string shelfFromLetter(const std::string& letter);          // "A" -> "BIT" ...

    // ---- the book table file ----
    static bool countFromFile(const std::string& file = "bk_table.txt");    // refreshes total_; false if file is missing
    static bool tableInfo(int& rows, int& lastNo,
                          const std::string& file = "bk_table.txt");        // rows read and the number of the last row
    static TableResult find(int no, Book& out,
                            const std::string& file = "bk_table.txt");      // finds the row of book no. "no"
    bool appendToTable(const std::string& file = "bk_table.txt") const;     // adds this book as the last row

    // ---- the copies file of THIS book ----
    bool createCopiesFile() const;          // writes copies_ brand new AVAILABLE copies into bk_NNN.txt
    LoadResult loadCopies();                // reads bk_NNN.txt into copyList_
    SaveResult saveCopies() const;          // writes copyList_ back to bk_NNN.txt (safe: copy.txt first, then swap)

    static int availableOf(int bookNo);                       // copies of this book on the shelf now (-1 if the copies file can't be read)

    int  indexOfHolder(const std::string& studentId) const;   // position of the first copy held by this member, -1 if none
    int  indexOfCopy(int copyNo) const;                       // position of the copy with this copy no., -1 if there is none
    Copy& copyAt(int index) { return copyList_[index]; }      // the copy at this position, to change it

    // every copy a member holds now (over ALL books), with title, author, issue date and today's fine
    static std::vector<Holding> listHeldBy(const std::string& memberId, const Date& today,
                                           const std::string& file = "bk_table.txt");

    // how many copies a member holds now (over ALL books) and the fine they would have to pay today
    static void holdingsOf(const std::string& memberId, const Date& today,
                           int& booksHeld, int& pendingFine,
                           const std::string& file = "bk_table.txt");

    static int  getTotal() { return total_; }
    static bool isFull()   { return total_ >= CAPACITY; }

    // read / write ONE row of bk_table.txt
    friend std::istream& operator>>(std::istream& in, Book& b);
    friend std::ostream& operator<<(std::ostream& out, const Book& b);
};

#endif
