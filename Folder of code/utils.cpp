// utils.cpp
// Definitions of the helper functions declared in utils.h

#include "utils.h"

#include <iostream>
#include <cstdio>        // printf
#include <cstdlib>      // system()
#include <cctype>       // toupper()
#include <limits>       // numeric_limits
#include <sstream>      // istringstream

#ifndef NOMINMAX
#define NOMINMAX        // stops windows.h from defining min/max macros that clash with C++
#endif
#include <windows.h>    // Sleep()
#include <conio.h>      // getch()

using namespace std;

//// ZERO * -- CLEAR SCREEN
void clearScreen() {
    system("cls");
}

//// ONE * -- TO CONTROL LOGOUT DECISION
void y_n_confirmation_func(int& decision_confirm, const string& qn) {
    do {
        clearScreen();
        cout << "\n\n\n\n\n\n\n\n";
        cout << "\t\t\t\t\t " << qn;                       // QN comes from the calling function
        cout << "\n\n\t\t\t\t\t    [0] YES\t[1] NO ?  ";
        cout << "\n\n\t\t\t\t\t             ";
        decision_confirm = read_int();                     // a reference, so the caller's variable changes
    } while ((decision_confirm != 0) && (decision_confirm != 1));
}

//// TWO * -- TO READ A WHOLE LINE SAFELY (replaces fgets + the buffer clean up)
void safe_input(string& field, int size) {
    getline(cin, field);                 // takes everything the user typed up to Enter
    if (!cin) {                          // e.g. input stream closed: recover so the program continues
        cin.clear();
    }
    if (static_cast<int>(field.size()) > size - 1) {
        field.resize(size - 1);          // same limit as the old char array (size includes the '\0')
    }
}

//// THREE * -- READ ONE INTEGER SAFELY (replaces scanf("%d") + the while(getchar() != '\n') cleaning)
bool try_read_int(int& value) {
    int v;
    bool ok = static_cast<bool>(cin >> v);
    if (ok) {
        value = v;
    } else {
        cin.clear();                     // user typed something that is not a number: repair cin so it works again
    }
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');   // throw away the rest of the line
    return ok;
}

int read_int() {
    int value = -1;                      // -1 is the same "invalid" signal the C version used
    try_read_int(value);
    return value;
}

//// THREE-B * -- WAIT FOR ENTER (replaces getchar() and while(getchar() != '\n'))
void skip_line() {
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

//// FOUR * -- ASKS TO PRESS ENTER TO PROCEED (ONLY)
void ask_enter_to_proceed() {
    cout << "\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t";
    cout << "PRESS [ENTER] TO PROCEED.....";
    skip_line();                                             // waits for Enter and drops anything typed
    clearScreen();
}

//// FIVE * -- DISPLAY MESSAGE ON THE SCREEN FOR FIXED TIME
void anim_msg_on_demand(const string& msz_type, int hold_for) {
    clearScreen();
    cout << "\n\n\n\n\n\n\n\n\n\n";
    cout << "\t\t\t\t\t" << msz_type << "\n\n\n\n\n\n\n";
    cout.flush();                        // make sure the text is on screen before we pause
    Sleep(hold_for);                     // always in milli seconds i.e. 1000 = 1 sec
    clearScreen();
}

//// SIX * -- UPPERCASE COPY OF A TEXT (replaces the non standard strupr)
string to_upper(string text) {
    for (size_t i = 0; i < text.size(); i++) {
        text[i] = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
    }
    return text;
}

//// SEVEN * -- TEXT TO NUMBER WITH A CHECK (used when reading the data files)
bool to_int(const string& text, int& value) {
    istringstream in(text);
    int v;
    if (!(in >> v)) {                    // nothing, or not a number at all
        return false;
    }
    in >> ws;                            // allow spaces after the number
    if (!in.eof()) {                     // something else is left, like "12abc"
        return false;
    }
    value = v;                           // change the caller's variable only when everything is fine
    return true;
}

//// EIGHT * -- A TO E LETTER TO FACULTY NAME (was written twice in the C version: once for students, once for books)
string faculty_from_letter(const string& letter) {
    if (letter == "A") return "BIT";
    if (letter == "B") return "BBS";
    if (letter == "C") return "BBA";
    if (letter == "D") return "+2 SCI";      // the book shelves also use +2 SCI
    if (letter == "E") return "+2 HM";
    return "ELSE";
}

//// TEACHER ID OR NOT ?  (teacher IDs start with "KNA/T/", students have the batch number there)
bool is_teacher_id(const string& id) {
    return id.compare(0, 6, "KNA/T/") == 0;
}

//// HIDDEN INPUT (passwords, PIN): the loop that was inside login_page, now shared
void read_hidden(string& text, int max_len) {
    text.clear();
    int ch;                                  // getch() gives an int
    while ((ch = getch()) != '\r') {
        if (ch == '\b') {                    // Backspace
            if (!text.empty()) {
                text.erase(text.size() - 1);
                printf("\b \b");            // erase the * on the screen
            }
        } else {
            text += static_cast<char>(ch);
            printf("*");                     // hides the key
        }
        if (static_cast<int>(text.size()) == max_len) {
            break;
        }
    }
}
