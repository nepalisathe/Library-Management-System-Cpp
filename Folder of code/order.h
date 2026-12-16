// order.h
// OrderItem = one book the librarian wants to ORDER from the administration (one row of orders.txt).
//
// ROW:  title|author|copies|edition|faculty        eg.  Numerical Methods|Arjun Singh Saud|30|12th|BIT
// The rows are copied into the letter to the administration (menu 5 > [1] order > [2] letter).

#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <iostream>

class OrderItem {
public:
    static const int CAPACITY = 100;            // the letter must stay readable

private:
    std::string title_;
    std::string author_;
    int         copies_;
    std::string edition_;
    std::string faculty_;                       // "BIT", "BBS", "BBA", "+2 SCI", "+2 HM"

public:
    OrderItem();
    OrderItem(const std::string& title, const std::string& author, int copies,
              const std::string& edition, const std::string& faculty);

    const std::string& getTitle()   const { return title_;   }
    const std::string& getAuthor()  const { return author_;  }
    int                getCopies()  const { return copies_;  }
    const std::string& getEdition() const { return edition_; }
    const std::string& getFaculty() const { return faculty_; }

    bool sameBookAs(const OrderItem& other) const;           // same title, author and edition (any letter case)

    // ---- the file ----
    static std::vector<OrderItem> loadAll(const std::string& file = "orders.txt");        // missing file = empty list
    static bool saveAll(const std::vector<OrderItem>& all, const std::string& file = "orders.txt");   // safe save (copy.txt, then rename)
    static bool append(const OrderItem& item, const std::string& file = "orders.txt");
    static std::string clean(const std::string& text);       // the "|" would break the row: it becomes "/"

    friend std::istream& operator>>(std::istream& in, OrderItem& o);
    friend std::ostream& operator<<(std::ostream& out, const OrderItem& o);
};

#endif
