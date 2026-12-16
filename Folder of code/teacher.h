// teacher.h
// Teacher: the second kind of Person. Reads itself from, and writes itself to, one row of teacher.txt.

#ifndef TEACHER_H
#define TEACHER_H

#include <string>
#include <iostream>
#include "student.h"                         // Person lives there

class Teacher : public Person {
private:
    std::string id_;                         // "KNA/T/001" - generated, never typed by the user
    std::string department_;                 // "BIT", "BBS", "BBA", "+2 SCI", "+2 HM", "ELSE"

    static int total_;                       // how many teachers are in teacher.txt

public:
    static const int CAPACITY  = 100;        // teachers are fewer than students
    static const int MAX_BOOKS = 15;         // a teacher may hold 15 books at once

    Teacher() {}                             // empty teacher (Person() runs first by itself)

    // ---- answers to the pure virtual questions of Person ----
    const std::string& getId() const { return id_; }
    std::string kind()     const { return "TEACHER"; }
    int         maxBooks() const { return MAX_BOOKS; }

    const std::string& getDepartment() const { return department_; }
    void setDepartment(const std::string& v) { department_ = v; }

    // ---- the file ----
    static bool countFromFile(const std::string& file = "teacher.txt");    // refreshes total_; false if the file is missing
    void generateId(const std::string& file = "teacher.txt");              // highest number in the file + 1
    bool appendToFile(const std::string& file = "teacher.txt") const;      // adds this teacher as the last row

    static int  getTotal() { return total_; }
    static bool isFull()   { return total_ >= CAPACITY; }

    // row of teacher.txt:  id|name|department|gender|phone|addr|dobYear|dobMth|dobDay
    friend std::istream& operator>>(std::istream& in, Teacher& t);
    friend std::ostream& operator<<(std::ostream& out, const Teacher& t);
};

#endif
