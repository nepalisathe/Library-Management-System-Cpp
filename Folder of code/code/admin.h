// admin.h
// Admin: the librarian's login (username + password), the 4-digit PIN and the librarian's name.
// They live in admin.txt as ONE row:   userHash|passHash|pinHash|librarianName
// The secrets are stored as hashes (see hashText), never as plain text.
// If admin.txt is missing the DEFAULT login and PIN are used, and the program forces the librarian to change them.

#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <iostream>

class Admin {
private:
    std::string userHash_;                   // hash of the username
    std::string passHash_;                   // hash of the password
    std::string pinHash_;                    // hash of the 4-digit PIN
    std::string librarian_;                  // name printed on the letters ("" until it is asked)

    // the three kinds of secret get a different prefix, so the default username and the default
    // password (same text) still give different hashes
    static std::string hashText(const std::string& kind, const std::string& text);

public:
    static const char* defaultUser()     { return "#@12abABkna"; }
    static const char* defaultPassword() { return "#@12abABkna"; }
    static const char* defaultPin()      { return "1234"; }

    static const int MIN_PASSWORD = 8;       // shortest password the librarian may choose
    static const int MIN_USERNAME = 4;

    Admin();                                 // starts with the default login and PIN

    bool load(const std::string& file = "admin.txt");        // false: file missing or broken (defaults are kept)
    bool save(const std::string& file = "admin.txt") const;  // safe swap through admin.tmp

    // ---- checks ----
    bool userMatches(const std::string& user) const;
    bool passwordMatches(const std::string& pass) const;
    bool pinMatches(const std::string& pin) const;
    bool loginIsDefault() const;             // username and password are still the default ones
    bool pinIsDefault() const;

    // ---- rules for a NEW secret (return "" if it is fine, else the message to show) ----
    static std::string checkNewUsername(const std::string& text);
    static std::string checkNewPassword(const std::string& text);
    static std::string checkNewPin(const std::string& text);
    static std::string checkLibrarianName(const std::string& text);

    // ---- changes (call save() afterwards) ----
    void setUsername(const std::string& v) { userHash_ = hashText("U", v); }
    void setPassword(const std::string& v) { passHash_ = hashText("P", v); }
    void setPin(const std::string& v)      { pinHash_  = hashText("N", v); }
    void setLibrarian(const std::string& v) { librarian_ = v; }
    const std::string& getLibrarian() const { return librarian_; }

    friend std::istream& operator>>(std::istream& in, Admin& a);
    friend std::ostream& operator<<(std::ostream& out, const Admin& a);
};

#endif
