// student.h
// Person (base class) and Student (derived class).
// A Student knows how to read itself from, and write itself to, one row of student.txt.

#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include "date.h"

// ---------------------------------------------------------------------------
// Person: what every library member has. Student and Teacher both derive from it.
// ---------------------------------------------------------------------------
class Person {
protected:                                   // visible to Person and the classes derived from it
    std::string name_;
    std::string gender_;
    std::string phone_;
    std::string addr_;
    Date        dob_;                        // date of birth in BS

public:
    virtual ~Person() {}                     // virtual: deleting through a Person* destroys the Student part too

    // "= 0" makes these PURE virtual: Person alone is incomplete, every derived class MUST answer them
    virtual const std::string& getId() const = 0;     // "KNA/025/001" or "KNA/T/001"
    virtual std::string kind()     const = 0;         // "STUDENT" or "TEACHER" (used in screen texts)
    virtual int         maxBooks() const = 0;         // how many books this kind of member may hold at once

    const std::string& getName()   const { return name_;   }
    const std::string& getGender() const { return gender_; }
    const std::string& getPhone()  const { return phone_;  }
    const std::string& getAddr()   const { return addr_;   }
    const Date&        getDob()    const { return dob_;    }

    void setName  (const std::string& v) { name_   = v; }
    void setGender(const std::string& v) { gender_ = v; }
    void setPhone (const std::string& v) { phone_  = v; }
    void setAddr  (const std::string& v) { addr_   = v; }
    void setDob   (const Date& v)        { dob_    = v; }
};

// ---------------------------------------------------------------------------
// Student IS-A Person, plus college details
// ---------------------------------------------------------------------------
class Student : public Person {
private:
    std::string id_;                         // "KNA/025/001" - generated, never typed by the user
    std::string program_;                    // "BIT", "BBS", "BBA", "+2 SCI", "+2 HM"
    int batch_;                              // 2025 - also drives the ID
    int sem_;                                // 1..8   (0 for +2 / BBS students)
    int year_;                               // 1..4

    static int total_;                       // how many students are in student.txt (shared by all objects)

public:
    static const int CAPACITY = 2000;         // was total_students_capacity
    static const int MAX_BOOKS = 10;         // a student may hold 10 books at once

    Student();                               // empty student: "" texts, numbers 0, no date

    // ---- getters ----
    const std::string& getId()      const { return id_;      }   // answers Person::getId
    std::string kind()     const { return "STUDENT"; }
    int         maxBooks() const { return MAX_BOOKS; }
    const std::string& getProgram() const { return program_; }
    int getBatch() const { return batch_; }
    int getSem()   const { return sem_;   }
    int getYear()  const { return year_;  }

    // ---- setters ----
    void setProgram(const std::string& v) { program_ = v; }
    void setBatch(int v) { batch_ = v; }
    void setSem(int v)   { sem_   = v; }
    void setYear(int v)  { year_  = v; }

    // ---- rules that belong to a student ----
    static std::string programFromLetter(const std::string& letter);   // "A" -> "BIT" ... anything else -> "ELSE"
    static int yearFromSemester(int sem);                              // sem 1-2 -> year 1, 3-4 -> 2, 5-6 -> 3, else 4

    // ---- the file ----
    static bool countFromFile(const std::string& file = "student.txt");    // refreshes total_; false if file is missing
    static int  nextSeq(int batch, const std::string& file = "student.txt");   // students of the batch + 1
    void generateId(const std::string& file = "student.txt");              // fills id_ from batch_ (needs batch_ first)
    bool appendToFile(const std::string& file = "student.txt") const;      // adds this student as the last row

    static int  getTotal() { return total_; }
    static bool isFull()   { return total_ >= CAPACITY; }

    // read / write ONE row of student.txt:   while (fin >> s) { ... }      fout << s;
    friend std::istream& operator>>(std::istream& in, Student& s);
    friend std::ostream& operator<<(std::ostream& out, const Student& s);
};

#endif
