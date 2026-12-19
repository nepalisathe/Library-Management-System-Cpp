// utils.h
// Helper functions and constants shared by the whole Library Management System.
// Made by Krishna Subedi (LADC, Nawalpur) as a solo project; first written in C in sem 1, 2082,

#ifndef UTILS_H
#define UTILS_H

#include <string>

// ---------------------------------------------------------------------------
// Animation speed control (these were #define in the C version)
// ---------------------------------------------------------------------------
const int f_a = 10;      // fast
const int s_a = 80;      // slow
const int h_a = 1000;    // hold

// ---------------------------------------------------------------------------
// Screen and input helpers
// ---------------------------------------------------------------------------
void clearScreen();                                              // clears the console

// asks "[0] YES  [1] NO" and keeps asking until the answer is 0 or 1
void y_n_confirmation_func(int& decision_confirm, const std::string& qn);

// reads a whole line into field, keeps at most (size - 1) characters
void safe_input(std::string& field, int size);

// reads one integer and removes the rest of the line; returns -1 if it was not a number
int read_int();

// same, but tells you if it WAS a number: true = value filled, false = not a number (value untouched)
bool try_read_int(int& value);

// waits for the user to press Enter, throwing away anything typed on that line
void skip_line();

void ask_enter_to_proceed();                                     // "PRESS [ENTER] TO PROCEED....."

// shows a message alone on the screen for hold_for milliseconds (default 1200)
void anim_msg_on_demand(const std::string& msz_type, int hold_for = 1200);

std::string to_upper(std::string text);                          // returns an UPPERCASE copy

// A => BIT, B => BBS, C => BBA, D => +2 SCI, E => +2 HM, anything else => ELSE  (students AND book shelves use it)
std::string faculty_from_letter(const std::string& letter);

// converts a whole text like "2055" to a number; false if it is empty or has anything else in it
bool to_int(const std::string& text, int& value);

// true for a teacher's ID ("KNA/T/001"); a student's ID looks like "KNA/025/001"
bool is_teacher_id(const std::string& id);

// reads a hidden text with getch(): shows * for every key, Backspace works, Enter ends, stops by itself at max_len characters
void read_hidden(std::string& text, int max_len);

#endif
