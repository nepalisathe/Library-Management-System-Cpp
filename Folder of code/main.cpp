// main.cpp
// LIBRARY MANAGEMENT SYSTEM - C++ version
// Made by Krishna Subedi (LADC, Nawalpur) as a solo project; first written in C in sem 1, 2082,
// now converted to C++ (classes, header files, streams).
//
// STEP 17: everything of step 9, plus the login warning, the Admin account (admin.txt: forced first-login setup, PIN on
//          every issue / return), the Account menu [6], a six-box main menu (refresh key is now [9]),
//          and the BOOKS TAKEN table (issue/return screen, see a student, see a teacher).

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>   // std::sort
#include <sstream>
#include <cstdio>        // printf, remove, rename
#include <cstdlib>       // system, exit
#include <conio.h>       // getch
#ifndef NOMINMAX
#define NOMINMAX         // keeps windows.h from defining min/max macros
#endif
#include <windows.h>     // Sleep
#include <direct.h>      // _mkdir, _chdir (the data folder)

#include "utils.h"
#include "date.h"
#include "student.h"
#include "teacher.h"
#include "admin.h"
#include "book.h"
#include "term.h"
#include "fine.h"
#include "activity.h"
#include "waiting.h"
#include "order.h"
#include <set>

using namespace std;

//************************************************************************
//                   GLOBAL DATA                                         //
//************************************************************************
// The two arrays stu and bok of the C version were never used, so they are gone.
// total_students and total_students_capacity now live inside the Student class,
// total_unique_books and total_books_capacity inside the Book class.

enum Field { USER_FIELD, PASS_FIELD };                      // names for index 0 and 1


//************************************************************************
//                   FUNCTION DECLARATIONS IN PROGRAM                   //
//************************************************************************
// INTRO > LOCKED_MENU > LOGIN > UNLOCKED_MENU ...
void intro_page();
void locked_menu_page();
void login_warning_page();
void login_page();
void unlocked_menu_page();

//main menu function                    ---------------------------------------WITH 4 CHOICES
void menu_1_student_menu();
void menu_2_book_list_menu();
void menu_3_issue_return_menu();
void menu_4_teacher_menu();
void menu_5_demand_menu();
void menu_6_account_menu();

//menu choice 1 i.e. menu_1_student_menu --------------------------------------WITH 4 CHOICES
void m_1_stud_menu_1_see_stu_lis();
void m_1_stud_menu_2_edit_stu_det();
void m_1_stud_menu_3_add_stu_det();
void m_1_stud_menu_4_see_detail_n_print_id();
int  ask_semester();

//menu choice 6 i.e. menu_6_account_menu --------------------------------------WITH 5 CHOICES
void m_6_account_1_change_username();
void m_6_account_2_change_password();
void m_6_account_3_change_pin();
void m_6_account_4_change_librarian_name();
void m_6_account_5_new_term_menu();          // [5] : choose NEW SEMESTER or NEW YEAR
void m_6_account_5_1_new_semester();
void m_6_account_5_2_new_year();
void m_6_account_5_3_undo_last_change();
bool swap_in_new_student_file(const char* backup_name);
void write_undo_kind(const string& kind);
string read_undo_kind();
int count_students_in(const char* file);
void ask_yes_no_below(int& decision, const string& question);

//menu choice 4 i.e. menu_4_teacher_menu --------------------------------------WITH 4 CHOICES
void m_4_teach_menu_1_see_teacher_list();
void m_4_teach_menu_2_edit_teacher_det();
void m_4_teach_menu_3_add_teacher_det();
void m_4_teach_menu_4_see_detail_n_print_id();

//menu choice 3 i.e. menu_3_issue_return_menu -------------------------------WITH 1 CHOICE
void m_3_issue_return_1_search_mem_by_id();

//menu choice 2 i.e. menu_2_book_list_menu --------------------------------------WITH 3 CHOICES
void m_2_book_menu_1_see_book_list();
void m_2_book_menu_2_recent_activity();
void m_2_book_menu_3_add_a_book();
void m_2_book_menu_4_search_a_book();
void keep_activity(const char* action, const Person& member, int book_no, int copy_no, int fine = 0);
void join_queue_screen(const Person& member, const Book& book, const Date& today);
void m_5_demand_menu_2_see_modify_queue();
void m_5_demand_menu_4_queue_settings();
string ask_faculty(const string& heading);
string centered(const string& text, int width);
string pick_member_by_name(const string& query, bool with_students, bool with_teachers);
int s_max_return(const Person& member);
string batch_text(int batch);
void m_5_demand_menu_1_order_menu();
void m_5_demand_menu_3_notification();
void add_order_item();
void see_order_list();
void show_order_letter();
void show_students_sorted_by_name();
void show_teachers_sorted_by_name();
bool return_selected_copies(const Person& s, const vector<int>& ids, const Date& today);
void show_students_of_faculty(const string& faculty, int batch);
vector<Book> load_all_books(bool& whole_file_read);
void show_book_table(const vector<Book>& books, const string& title);
void show_books_of(const string& faculty);
void search_books_by_author_for_faculty();
void search_book_by_id();
void search_books_by_name();
bool contains_all_words(const string& text, const string& query);

// small helpers of this file (they replace code that was copied many times in the C version)
void collect_count_of_data();
int  generate_unique_bk_no();
void print_book_header(const Book& b);
void print_copy_row(const Copy& c, const Date& today);
void print_copy_columns();
void print_small_id_card(const Student& s);
void print_teacher_id_card(const Teacher& t, bool small);
void print_teacher_row(const Teacher& t, int row_no);
void print_teacher_columns();
void show_teachers(const string& department);
void print_department_letters();
void show_problem(const string& text);
void print_holdings_table(const Person& member, const Date& today);
void show_holdings_screen(const Person& member);
string ask_new_username(const string& heading, bool allow_cancel);
string ask_new_password(const string& heading, bool allow_cancel);
string ask_new_pin(const string& heading, bool allow_cancel);
string ask_librarian_name(const string& heading, bool allow_cancel);
bool save_admin_or_complain(const Admin& admin);
void force_login_setup(Admin& admin);
bool verify_current_password(const Admin& admin);
bool verify_current_pin(const Admin& admin);
bool ask_pin_to_complete(const char* action, const string& details, const Person& member);
string id_label(const Person& p);
void issue_a_copy(const Person& s, Book& book, Book::LoadResult loaded, const Date& today);
bool save_changed_copies(Book& book, Book::LoadResult loaded);
void print_student_columns();
void print_student_row(const Student& s, int row_no);
void print_id_card(const Student& s);
void show_all_students();
void show_students_of_batch();
int  ask_change_choice(const Person& p, int step, const string& tail_label, const string& tail_value);

//=========================================================================
//          SMALL HELPERS                                                 //
//=========================================================================

//// THE TEXT IN THE MIDDLE OF A FIELD OF THIS WIDTH (spaces on both sides)
string centered(const string& text, int width) {
    const int len = static_cast<int>(text.size());
    if(len >= width) {
        return text;
    }
    return string((width - len) / 2, ' ') + text;
}

//// FINDS COUNT OF DATA AND GIVE MSZ IF DATABASE IS LOADED OR NOT
void collect_count_of_data() {
    //couting the students in student.txt file
    if(!Student::countFromFile()) {
        anim_msg_on_demand( "PROGRAM IS RUNNING WITHOUT  [STUDENT] FILE", 2000);   // DATABASE COULD NOT LOAD
    }
    if(Student::getTotal() > 0) {
        anim_msg_on_demand("Scanning Students !", 800);      //display success messages for students
    }

    //couting the teachers in teacher.txt file (the file only exists after the first teacher is added, so no warning if it is missing)
    if(Teacher::countFromFile() && Teacher::getTotal() > 0) {
        anim_msg_on_demand("Scanning Teachers !", 800);
    }

    //couting the books in bk_table.txt file
    if(!Book::countFromFile()) {
        anim_msg_on_demand( "PROGRAM IS RUNNING WITHOUT THE DATABASE OF [BOOK]", 2000);   // DATABASE COULD NOT LOAD
    }
    if(Book::getTotal() > 0) {
        anim_msg_on_demand("Scanning Books !", 600);   //display success messages for books
    }
}

//// THE COLUMN TITLE LINE OF THE STUDENT TABLE (printed above and below the rows)
void print_student_columns() {
    printf("\n* %-11s  | %-30s|%-7s|    %-9s   |  %-5s| %-5s|  %-7s|  %-10s | ROW NO. |","ID","NAME"," BATCH","PROGRAM","SEM","YEAR","GENDER","BIRTH-DATE");  //ROW no is not from file
    printf("\n**************************************************************************************************************************");
}

//// ONE STUDENT ROW OF THE TABLE, WITH ITS ROW NUMBER
void print_student_row(const Student& s, int row_no) {
    printf("\n* %-11s  | %-30s| %-4d  |     %-11s|   %-3d |   %-3d|%6s   |  %s | ROW=> %03d",
           s.getId().c_str(), s.getName().c_str(), s.getBatch(), s.getProgram().c_str(),
           s.getSem(), s.getYear(), s.getGender().c_str(), s.getDob().toScreenText().c_str(), row_no);
    printf("\n*------------------------------------------------------------------------------------------------------------------------*");
}

//// TITLE, AUTHOR, UNIQUE ID AND COLUMN TITLES OF ONE BOOK (shown above the copies in search, issue and return)
void print_book_header(const Book& b) {
    printf("**************************************************************************************\n");
    printf("*  BOOK TITLE: %-30s  AUTHOR: %-30s*\n",b.getTitle().c_str(),b.getAuthor().c_str());
    printf("**************************************************************************************\n");
    
    printf("\n\n             | BOOKS UNIQUE ID: %-3d              | REGISTERED COPIES: %-3d       ",b.getUniqueNo(),b.getCopies());
    printf("\n\n**************************************************************************************");
    print_copy_columns();
}

//// ONE COPY ROW OF THE COPIES TABLE WITH THE SEPARATOR LINE UNDER IT
//// the last column is the FINE of today:  "--" = nobody holds the copy,  0 = held but nothing to pay (also every teacher),  else Rs
void print_copy_row(const Copy& c, const Date& today) {
    char fine_text[16];
    if(c.isAvailable()) {
        sprintf(fine_text, "--");
    } else {
        sprintf(fine_text, "%d", Fine::amountFor(c, today));
    }
    printf("\n*   %-6d   |    %-12s|   %-14s |    %04d/%02d/%02d    |   %-13s*\n",
           c.getCopyNo(), c.getStatus().c_str(), c.getIsWith().c_str(),
           c.getIssuedOn().getYear(), c.getIssuedOn().getMth(), c.getIssuedOn().getDay(), fine_text);
    printf("*------------------------------------------------------------------------------------*");
}

//// THE COLUMN TITLES OF THE COPIES TABLE (above the first row and again under the last row)
void print_copy_columns() {
    printf("\n*  %-8s  |    %-12s|     %-13s|  %-15s |   %-13s*","COPY NO","STATUS","IS WITH","DATE OF ISSUE","FINE (Rs)");
    printf("\n**************************************************************************************");
}

//// THE ID CARD DRAWING
void print_id_card(const Student& s) {
    printf("================================================================================================================");
    printf("\n                                             \'PNG. LAYOUT OF THE ID CARD\'                                   ");
    printf("\n================================================================================================================");
    printf("\n\n");
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
    printf("\t\t\t\t  || ++++++++   ----------------------------------  ||\n");
    printf("\t\t\t\t  || +  PU  +  | LUMBINI AADARSHA  DEGREE COLLEGE | ||\n");
    printf("\t\t\t\t  ||_+ LOGO +   ----------------------------------  ||\n");
    printf("\t\t\t\t  || ++++++++    Kawasoti-08, Nawalparasi(East)     ||\n");
    printf("\t\t\t\t  ||                 (AFFILATED TO PU/NEB)          ||\n");
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||               -------------------              ||\n");
    printf("\t\t\t\t  ||              |   IDENTITY CARD   |             ||\n");
    printf("\t\t\t\t  || ++++++++      -------------------              ||\n");
    printf("\t\t\t\t  || + scan +         +++++++++++++                 ||\n");
    printf("\t\t\t\t  || +  QR  +         +   FORMAL  +                 ||\n");
    printf("\t\t\t\t  || ++++++++         +  PP SIZE  +                 ||\n");
    printf("\t\t\t\t  ||                  +  PHOTO OF +                 ||\n");
    printf("\t\t\t\t  ||                  +  STUDENT  +                 ||\n");
    printf("\t\t\t\t  ||                  +++++++++++++                 ||\n");
    printf("\t\t\t\t  ||                 %-30s ||\n",s.getName().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  PROGRAM:   %-11s                        ||\n",s.getProgram().c_str());
    printf("\t\t\t\t  ||  ADDRESS:   %-30s     ||\n",s.getAddr().c_str());
    printf("\t\t\t\t  ||  PHONE:     %-20s               ||\n",s.getPhone().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  VALID TILL: %-4d-03-30                        ||\n",s.getBatch()+2);
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||            ID NO:  %-11s                 ||\n",s.getId().c_str());
    printf("\t\t\t\t  ||----------------- ------------------------------||\n");
    printf("\t\t\t\t  ||               / /       Phone: 078-540405      ||\n");
    printf("\t\t\t\t  ||              / /   lumbiniadarsha2@gmail.com   ||\n");
    printf("\t\t\t\t  ||             / /    www.lumbiniadarsha.edu.np   ||\n");
    printf("\t\t\t\t  ||            / /                                 ||\n");
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
}

//**************************************************************************
//                       MAIN CODE BEGIN FOR HERE                         //
//**************************************************************************

//===========================================================================================================
//                                     >>>>>>> MAIN FUNCTION <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: main ............. calls Program loading animation and intro              --- it is the MAIN function
//===========================================================================================================
//===========================================================================================================
//                                     >>>>>>> DATA FOLDER <<<<<<
//-----------------------------------------------------------------------------------------------------------
//// Every .txt (and the temporary copy.txt, admin.tmp, term.tmp) of the project lives in the folder "data" that sits
//// next to the .exe. The folder is made on the first run. After the program has moved INTO that folder, every
//// file name used anywhere in the code ("student.txt", "bk_001.txt", "copy.txt" ...) is opened there, so no other
//// line needs to know about the folder.
//===========================================================================================================
void go_to_data_folder(const char* exe_path) {
    string folder = exe_path;                                  // e.g. C:\Projects\LMS\LMS.exe
    size_t cut = folder.find_last_of("\\/");
    if(cut != string::npos) {
        folder = folder.substr(0, cut);                        // C:\Projects\LMS
        _chdir(folder.c_str());                                // start from the folder of the .exe, wherever it was opened from
    }
    _mkdir("data");                                            // does nothing if it is already there
    if(_chdir("data") != 0) {
        printf("\n   THE FOLDER \"data\" COULD NOT BE OPENED OR MADE NEXT TO THE PROGRAM ! THE PROGRAM CANNOT START.\n");
        getch();
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    go_to_data_folder(argv[0]);                 // all files are read and written inside the folder "data"
    system("title Library Management System");  // setting title of program
    system("color 57"); // white bg with nice black text
    collect_count_of_data();    //TO scan data if chaNges are there
    anim_msg_on_demand("PROGRAM IS LOADING.....", 1500);
    intro_page(); // calls -- intro_page
    return 0;
}

//===========================================================================================================
//                                     >>>>>>> INTRO PAGE <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: main > intro........ calls locked_menu                                      --- displays WELCOME page
//===========================================================================================================
void intro_page() {
    int ch;                  // getch() gives an int (a char would lose the special key codes)
    do {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*                                                                                           *\n");
        printf("*                                      Welcome To My                                        *\n");
        printf("*                                        C++ Project                                        *\n");
        printf("*                              \"LIBRARY MANAGEMENT SYSTEM\"                                  *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*                  ---------------------------------------------------                      *\n");
        printf("*                 |          Designed & Developed by:                 |                     *\n");
        printf("*                  ---------------------------------------------------                      *\n");
        printf("*                 |                                                   |                     *\n");
        printf("*                 | KRISHNA SUBEDI   (Symbol no: 311463)              |                     *\n");
        printf("*                 |                                                   |                     *\n");
        printf("*                  ---------------------------------------------------                      *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*                                       Student of                                          *\n");
        printf("*                             \"LUMBINI ADARSHA DEGREE COLLEGE\"                              *\n");
        printf("*                                     BIT Batch 2082                                        *\n");
        printf("*                                                                                           *\n");
        printf("*********************************************************************************************\n");

        printf("\n                ..............Press [ENTER] to continue............");

    } while((ch = getch()) != '\r');

    Sleep(s_a);
    locked_menu_page(); // calls -- locked_menu_page
}

//===========================================================================================================
//                                     >>>>>>> LOCKED MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: main > intro > locked_menu....... calls login or allow exit        --- display LOCKED dash board page
//===========================================================================================================
void locked_menu_page() {

    int ch;                  // getch() gives an int (a char would lose the special key codes)
    while(true) {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |             |  [LIBRARY MANAGEMENT SYSTEM]  |                             *\n");
        printf("* -------------                  ---------------------------                                *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("* *          STUDENTS         * *         BOOKS LIST        * *     ISSUE AND RETURNS     * *\n");
        printf("* *    -------------------    * *    -------------------    * *    -------------------    * *\n");
        printf("* *            MENU           * *            MENU           * *            MENU           * *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("*            [locked]                      [locked]                      [locked]           *\n");
        printf("*                                                                                           *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("* *          TEACHERS         * *   DEMAND & NOTIFICATION   * *     ACCOUNT & SECURITY    * *\n");
        printf("* *    -------------------    * *    -------------------    * *    -------------------    * *\n");
        printf("* *            MENU           * *            MENU           * *            MENU           * *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("*            [locked]                      [locked]                      [locked]           *\n");
        printf("*                                                                                           *\n");
        printf("*                                      IIIIIIIIIIIIIIIII                                    *\n");
        printf("*                                      II LOCKED MENU II                                    *\n");
        printf("***************************************IIIIIIIIIIIIIIIII*************************************\n");

        printf("PRESS [0] TO EXIT !");
        printf("\n                              PLEASE [VERIFY] YOUR AUTHENTICITY                              ");

        printf("\n\nPRESS [ENTER] TO GOTO LOGIN PAGE => ");
        ch=getch();
        switch(ch) {
        case '0':
            anim_msg_on_demand("PROGRAM IS TERMINATING NOW",2200);  //PROGRAM TERMIATON MSZ FUNC
            exit(0);
            break;
        case '\r':
            login_warning_page();
            break;
        }
    }

}

//===========================================================================================================
//                                     >>>>>>> LOGIN PAGE <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: main > intro > locked_menu > login ....... calls unlocked_menu         --- handles LOGIN & CHECK page
//===========================================================================================================
void login_page() {
    string entered[2];       // entered[USER_FIELD] is the username, entered[PASS_FIELD] is the password
    int attempts = 5;
    Admin admin;             // the saved login (the default one if admin.txt does not exist yet)
    admin.load();

    do {                // --- controls lOGIN ATTEMPTS ---
        clearScreen();
        if(attempts<3){
            printf("NEED HELP: GENERALLY  [ON] CAPSLOCK IS THE ISSUE IN PASSWORD ENTRIES !");
            printf("\n\n\n\n\n\n\n\n\n");
        }else{
            printf("\n\n\n\n\n\n\n\n\n\n");
        }

        // loop i=0 is for USERNAME and i=1 is for PASSWORD entry
        for(int i=0; i<2; i++) {
            entered[i].clear();
            // a ruler (5 dots, 5 dashes, ...) right above the stars (same start as the stars: 10 spaces = the width of "USERNAME: "),
            // so the user can see how many characters are typed. Up to 30 characters are accepted.
            printf("\t\t\t\t\t          .....-----.....-----.....-----\n");
            if(i == USER_FIELD) {
                printf("\t\t\t\t\tUSERNAME: ");
            } else {
                printf("\t\t\t\t\tPASSWORD: ");
            }
            read_hidden(entered[i], 30);       // shows * for every key, stops at 30 characters
            printf("\n\n");  //shows gap in username and pw
            Sleep(s_a);
        }

        //  ---- PASSWORD & USERNAME CHECK ----
        bool userOk = admin.userMatches(entered[USER_FIELD]);
        bool passOk = admin.passwordMatches(entered[PASS_FIELD]);

        clearScreen();
        Sleep(s_a);
        printf("\n\n\n\n\n\n\n\n\n\t\t\t\t\t");
        if(userOk && passOk)
        {
            printf("  BRAVO ! PRESS [ENTER] TO CONTINUE....");
            break;
        }
        else if(!userOk && passOk)
        {
            printf("   OOPS ! WRONG USERNAME");
            attempts--;
        }
        else if(userOk && !passOk)
        {
            printf("   OOPS ! WRONG PASSWORD");
            attempts--;
        }
        else
        {
            printf("  OOPS ! BOTH ENTRIES ARE INCORRECT");

            attempts--;
        }

        //  ---- displays ATTEMPTS REMAINING ----
        if(attempts < 5) {
            Sleep(s_a);
            printf("\n\n\t\t\t\t");
            printf("Attempts remaining: \'%d\'  Please Press [ENTER]......", attempts);
            skip_line();
        }
    } while(attempts > 0);   // --- ends at 0 auto ----

    if(attempts == 0) {    // ---- PROGRAM AUTO TERMINATES after final attempt ---
        clearScreen();
        Sleep(s_a);
        printf("\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t============================================\n");
        printf("\t\t\t\t|         TOO MANY FALSE ATTMPTS !         |\n");
        printf("\t\t\t\t============================================\n");
        printf("\n\t\t\t\tPLEASE CONTACT THE ADMINSTRATION........TQ");
        Sleep(3900);
        anim_msg_on_demand("PROGRAM IS TERMINATING NOW",2900);  //PROGRAM TERMIATON MSZ FUNC
        exit(0);
    }

    skip_line();    // -- holds display to see login success/fail message ---
    Sleep(s_a);
    if(admin.loginIsDefault()) {
        force_login_setup(admin);        // the default login must be replaced before the main menu opens
    }
    unlocked_menu_page();
}

//===========================================================================================================
//                                   >>>>>>> MAIN MENU PAGE <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>intro>unlocked  .......calls STU, BKS, ISSUE/RETURN         --- handles MAIN MENU & choice
//===========================================================================================================
void unlocked_menu_page() {
    int logout_verify;

    int menu_choice;
    while(true) {               // ---- loop for the MAIN MENU selection ----
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE    |    STUDENTS: %04d    |    TEACHERS: %04d    |    UNIQUE BOOKS: %04d    *\n",Student::getTotal(),Teacher::getTotal(),Book::getTotal());
        printf("* --------------        --------------         --------------         ------------------    *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("* *          STUDENTS         * *         BOOKS LIST        * *     ISSUE AND RETURNS     * *\n");
        printf("* *    -------------------    * *    -------------------    * *    -------------------    * *\n");
        printf("* *            MENU           * *            MENU           * *            MENU           * *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("*           PRESS [1]                     PRESS [2]                     PRESS [3]           *\n");
        printf("*                                                                                           *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("* *          TEACHERS         * *   DEMAND & NOTIFICATION   * *     ACCOUNT & SECURITY    * *\n");
        printf("* *    -------------------    * *    -------------------    * *    -------------------    * *\n");
        printf("* *            MENU           * *            MENU           * *            MENU           * *\n");
        printf("*   *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *     *  *  *  *  *  *  *  *  *   *\n");
        printf("*           PRESS [4]                     PRESS [5]                     PRESS [6]           *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II MAIN MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [9] TO REFRESH                                                                     *");
        printf("\n                                      PRESS [0] TO LOGOUT                                      ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(menu_choice)) {                              // handling input choice != INTEGERS
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,5,6,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(menu_choice) {            // ---- from main menu to sub menu ----
        case 1:
            menu_1_student_menu();
            break;
        case 2:
            menu_2_book_list_menu();
            break;
        case 3:
            menu_3_issue_return_menu();
            break;
        case 4:
            menu_4_teacher_menu();
            break;
        case 5:
            menu_5_demand_menu();
            break;
        case 6:
            menu_6_account_menu();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if chagesa are there
            break;
        case 0:
            y_n_confirmation_func(logout_verify, "Do you Really want to LOGOUT ?");   // logout confirmation
            if(logout_verify == 0) {
                intro_page();       // 0 input approves program LOGS-OFF
            }
            //empty else means the loop runs again seeming like unlocked_menu_page  func called again
            break;
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSING 1,2,3,4,5,6,9 or 0\"\n",menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

//===========================================================================================================
//                                   >>>>>>> A) STUDENT MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>.>unlocked>STU   .....calls see/edit/add STU, ISSUE/RETURN BOOK     --- handles STU. MENU choice
//===========================================================================================================
void menu_1_student_menu() {
    int stud_menu_choice;

    while(true) {                // ---- loop for the [SUB MENU] STUDENT MENU section ----
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |                   |  A) STUDENTS MENU  |                                  *\n");
        printf("* --------------                     --------------------                                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *     SEE  ALL STUDENTS     *             *      EDIT A STUDENT       *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *        LIST / TABLE       *             *          DETAILS          *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [1]                                  PRESS [2]                   *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *       ADD A STUDENT       *             *       SEE AN STUDENT      *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *          DETAILS          *             *      & PRINT ID CARD      *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [3]                                  PRESS [4]                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II SUB  MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [9] TO REFRESH                                  RUNNING SEMESTERS: %-14s  *", Term::halfName(Term::isOdd()).c_str());
        printf("\n                                PRESS [0] TO OPEN MAIN-MENU                                  ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(stud_menu_choice)) {                              // handling input choice != INTEGERS
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(stud_menu_choice) {            // ---- from STUDENT Menu to Student's sub menu ----
        case 1:
            m_1_stud_menu_1_see_stu_lis();
            break;
        case 2:
            m_1_stud_menu_2_edit_stu_det();
            break;
        case 3:
            m_1_stud_menu_3_add_stu_det();
            break;
        case 4:
            m_1_stud_menu_4_see_detail_n_print_id();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if chagesa are there
            break;
        case 0:
            return;  // ---- Back to the unlocked MAIN MENU PAGE ----
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSing 1,2,3,4,9 or 0\"\n",stud_menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

/////////////////////////////////////////////////////////
//menu choice 1 i.e. menu_1_student_menu WITH 4 CHOICES

//// SEE ALL STUDENTS - one full table
void show_all_students() {
    ifstream fin("student.txt");
    int j = 0;                // counts the rows, shown as ROW NO.
    clearScreen();
    printf("**************************************************************************************************************************\n");
    printf("*                                     |  Details of  %03d  Students  |                                                    *\n",Student::getTotal());
    printf("**************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF STUDENTS DATA: %04d  |                                         *\n",Student::CAPACITY);
    printf("*------------------------------------------------------------------------------------------------------------------------*\n");
    printf("\n\n");

    printf("**************************************************************************************************************************");
    print_student_columns();
    Student s;
    while(fin >> s) {
        print_student_row(s, j + 1);
        j++;
    }
    print_student_columns();
    if(!fin.eof()) {                       // the loop stopped at a broken row, not at the end of the file
        printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", j + 1);
    }
    printf("\n           *YOU CAN [SELECT AND COPY] ANY ID NO. AND FIND MORE DETAILS IN [SEE AN STUDENT] SUB MENU*");
    Sleep(f_a);

    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();

    anim_msg_on_demand("Going Back to Options..... ", 1200); // USER WANTS TO RETURN // USER WANTS TO RETURN
}

//// SEE THE STUDENTS OF ONE BATCH
//// ALL THE STUDENTS, THEIR NAMES FROM A TO Z (the ROW NO. is still the row of the student in student.txt)
struct SortedStudent {
    Student s;
    int     fileRow;
};

void show_students_sorted_by_name() {
    vector<SortedStudent> list;
    {
        ifstream fin("student.txt");
        Student s;
        int row = 0;
        while(fin >> s) {
            row++;
            SortedStudent one;
            one.s = s;
            one.fileRow = row;
            list.push_back(one);
        }
    }
    // std::sort with a LAMBDA: names are compared in capital letters so "anil" and "Anil" stand together; equal names keep the file order
    sort(list.begin(), list.end(), [](const SortedStudent& a, const SortedStudent& b) {
        const string na = to_upper(a.s.getName()), nb = to_upper(b.s.getName());
        if(na != nb) {
            return na < nb;
        }
        return a.fileRow < b.fileRow;
    });

    clearScreen();
    printf("**************************************************************************************************************************\n");
    printf("*%-122s*\n", centered("Details of " + string("All Students, Names from A to Z"), 122).c_str());
    printf("**************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF STUDENTS DATA: %04d  |                                         *\n",Student::CAPACITY);
    printf("*------------------------------------------------------------------------------------------------------------------------*\n");
    printf("\n\n");

    printf("**************************************************************************************************************************");
    print_student_columns();
    for(size_t i = 0; i < list.size(); i++) {
        print_student_row(list[i].s, list[i].fileRow);
    }
    print_student_columns();
    printf("\n\n   STUDENTS SHOWN: %03d", static_cast<int>(list.size()));
    printf("\n\n\n\t\t\t\t\t");
    printf("PRESS [ENTER] TO PROCEED.....");
    skip_line();
    anim_msg_on_demand("Going Back to Options..... ", 1200);
}

//// THE MOST BOOKS THAT CAN BE RETURNED AT ONCE = THE MOST BOOKS THE MEMBER CAN HOLD
int s_max_return(const Person& member) {
    return member.maxBooks();
}

//// A NAME WAS TYPED INSTEAD OF AN ID: SHOW THE MEMBERS WHOSE NAME HAS EVERY TYPED WORD, THEN ASK FOR THE ID. "" = nobody was chosen
struct MemberMatch {
    string id, name, kind, faculty, batch;
};

string pick_member_by_name(const string& query, bool with_students, bool with_teachers) {
    vector<MemberMatch> found;
    if(with_students) {
        ifstream fin("student.txt");
        Student s;
        while(fin >> s) {
            if(contains_all_words(s.getName(), query)) {
                MemberMatch one;
                one.id = s.getId();
                one.name = s.getName();
                one.kind = "STUDENT";
                one.faculty = s.getProgram();
                one.batch = batch_text(s.getBatch());
                found.push_back(one);
            }
        }
    }
    if(with_teachers) {
        ifstream fin("teacher.txt");
        Teacher t;
        while(fin >> t) {
            if(contains_all_words(t.getName(), query)) {
                MemberMatch one;
                one.id = t.getId();
                one.name = t.getName();
                one.kind = "TEACHER";
                one.faculty = t.getDepartment();
                one.batch = "--";
                found.push_back(one);
            }
        }
    }
    sort(found.begin(), found.end(), [](const MemberMatch& a, const MemberMatch& b) {
        const string na = to_upper(a.name), nb = to_upper(b.name);
        if(na != nb) {
            return na < nb;
        }
        return a.id < b.id;
    });

    while(true) {
        clearScreen();
        const char* star = "****************************************************************************************";
        printf("%s\n", star);
        printf("*%-86s*\n", centered("Members with \'" + query + "\' in the name", 92).c_str());
        printf("%s", star);
        printf("\n* %-3s | %-12s | %-30s | %-8s | %-10s | %-6s *","NO","ID","NAME","TYPE","FACULTY","BATCH");
        printf("\n%s", star);
        for(size_t i = 0; i < found.size(); i++) {
            printf("\n* %-3d | %-12s | %-30.30s | %-8s | %-10.10s | %-6s *",
                   static_cast<int>(i) + 1, found[i].id.c_str(), found[i].name.c_str(), found[i].kind.c_str(),
                   found[i].faculty.c_str(), found[i].batch.c_str());
        }
        printf("\n%s", star);

        if(found.empty()) {
            printf("\n\n\n                       ------NO MEMBER WITH THIS NAME IS FOUND ! ------");
            printf("\n\nPRESS [ENTER] TO GO BACK.....");
            skip_line();
            return "";
        }
        printf("\n\n   MEMBERS FOUND: %03d", static_cast<int>(found.size()));
        printf("\n\n\tEnter the ID of the member to continue ( [0] TO GO BACK ) => ");
        string typed;
        safe_input(typed, 13);
        typed = to_upper(typed);
        if(typed == "0") {
            return "";
        }
        for(size_t i = 0; i < found.size(); i++) {
            if(found[i].id == typed) {
                return typed;
            }
        }
        anim_msg_on_demand("THIS ID IS NOT IN THE LIST ABOVE !", 1500);
    }
}

//// ASKS THE FACULTY LETTER INSIDE A FORM (the screen is not cleared). A capital or a small letter is fine; it asks again until the letter is A to E,
//// because an unknown letter would be saved as "ELSE" (the old code did that for a small "a").
string ask_faculty_letter(const char* label, const char* example) {
    while(true) {
        string letter;
        printf("\n %-30s | %s: ", example, label);
        safe_input(letter, 12);
        letter = to_upper(letter);
        if(Student::programFromLetter(letter) != "ELSE") {
            return letter;
        }
        printf("\n   NOT A VALID LETTER ! USE A, B, C, D OR E\n");
    }
}

//// ASKS FOR THE FACULTY LETTER (A to E) AND GIVES THE FACULTY NAME ("BIT", "BBS" ...), "" WHEN THE USER PRESSES [0] TO GO BACK
string ask_faculty(const string& heading) {
    while(true) {
        string letter;
        clearScreen();
        printf("\n\n\n\t\t%s", heading.c_str());
        printf("\n\n");
        print_department_letters();
        printf("\n %-30s | Enter Faculty ( [0] TO GO BACK ) => ","eg.  \"A\"   if it\'s BIT ");
        safe_input(letter, 12);
        letter = to_upper(letter);
        if(letter == "0") {
            return "";
        }
        const string faculty = Student::programFromLetter(letter);
        if(faculty != "ELSE") {
            return faculty;
        }
        anim_msg_on_demand("NOT A VALID LETTER ! USE A, B, C, D OR E", 1800);
    }
}

//// THE STUDENTS OF ONE FACULTY (batch = 0) OR OF ONE FACULTY IN ONE BATCH
void show_students_of_faculty(const string& faculty, int batch) {
    ifstream fin("student.txt");
    int j = 0;                 // counts the file rows, shown as ROW NO. (same as the other student lists)
    int shown = 0;
    clearScreen();
    char title[100];
    if(batch == 0) {
        sprintf(title, "Students Of Faculty %s", faculty.c_str());
    } else {
        sprintf(title, "Students Of Faculty %s, Batch %d", faculty.c_str(), batch);
    }
    printf("**************************************************************************************************************************\n");
    printf("*%-122s*\n", centered(title, 122).c_str());
    printf("**************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF STUDENTS DATA: %04d  |                                         *\n",Student::CAPACITY);
    printf("*------------------------------------------------------------------------------------------------------------------------*\n");
    printf("\n\n");

    printf("**************************************************************************************************************************");
    print_student_columns();
    Student s;
    while(fin >> s) {
        if(s.getProgram() == faculty && (batch == 0 || s.getBatch() == batch)) {
            shown++;
            print_student_row(s, j + 1);
        }
        j++;
    }
    print_student_columns();
    if(!fin.eof()) {                       // the loop stopped at a broken row, not at the end of the file
        printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", j + 1);
    }

    if(shown == 0) {
        Sleep(h_a);
        printf("\n\n\n\n\t\t\t");
        printf("NO STUDENT RECORD OF THIS FACULTY IS AVAILABLE !!!\n\n\n\n");
    } else {
        printf("\n\n   STUDENTS SHOWN: %03d", shown);
    }

    printf("\n\n\n\t\t\t\t\t");
    printf("PRESS [ENTER] TO PROCEED.....");
    skip_line();

    anim_msg_on_demand("Going Back to Options..... ", 1200);
}

void show_students_of_batch() {
    int batch;
    do {
        clearScreen();
        printf("\n\n\n\n\n\n\n\n\n\t\t");
        printf("\n\t\t\tEnter Student\' BATCH (eg. 2025) =>");
        batch = read_int();
    } while(batch < 1900 || batch > 2100);

    ifstream fin("student.txt");
    int j = 0;
    bool success = false;      // starts false on EVERY search (it was never reset in the C version)
    clearScreen();
    printf("**************************************************************************************************************************\n");
    printf("*                                         | Students Of Batch %4d |                                                     *\n",batch);
    printf("**************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF STUDENTS DATA: %04d  |                                         *\n",Student::CAPACITY);
    printf("*------------------------------------------------------------------------------------------------------------------------*\n");
    printf("\n\n");

    printf("**************************************************************************************************************************");
    print_student_columns();
    Student s;
    while(fin >> s) {
        if(s.getBatch() == batch) {
            success = true;
            print_student_row(s, j + 1);
        }
        j++;
    }
    print_student_columns();

    if(!success) {
        Sleep(h_a);
        printf("\n\n\n\n\t\t\t");
        printf("NO STUDENT RECORD FORM BATCH %4d IS AVAILABLE !!!\n\n\n\n",batch);
    }

    printf("\n\n\n\t\t\t\t\t");
    printf("PRESS [ENTER] TO PROCEED.....");
    skip_line();

    anim_msg_on_demand("Going Back to Options..... ", 1200); // USER WANTS TO RETURN // USER WANTS TO RETURN
}

void m_1_stud_menu_1_see_stu_lis() {
    int continue_choice_1;

    {
        ifstream test("student.txt");           // can the file be opened at all ?
        if(!test) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
            return;
        }
    }
    anim_msg_on_demand("Storage is Getting ready......", 1200);  // DATABASE IS LOADING
    ask_enter_to_proceed(); // has its own pre-system cls in function, ask enter to start

    while(true) {

        do {
            clearScreen();
            printf("*************************************************************************************************************\n");
            printf("*                         |  HERE YOU CAN SEE DETAILS OF \'%03d\' STUDENTS  |                                  *\n",Student::getTotal());
            printf("*************************************************************************************************************\n");
            printf("* YOU CAN ALWAYS PRESS [9] WHILE IN SUB MENU TO REFRESH COUNT !                                              *");
            printf("\n\n\n\n\t\t\t\t");

            printf("PRESS [1] <=   TO SEE STUDENTS OF ALL BATCH");
            printf("\n\n\t\t\t\tPRESS [2] <=   TO SEE STUDENTS OF A BATCH");
            printf("\n\n\t\t\t\tPRESS [3] <=   TO SEE STUDENTS OF A FACULTY");
            printf("\n\n\t\t\t\tPRESS [4] <=   TO SEE STUDENTS OF A FACULTY IN A SELECTED BATCH");
            printf("\n\n\t\t\t\tPRESS [5] <=   TO SEE ALL STUDENTS IN ASCENDING ORDER OF NAME ( A to Z )");
            printf("\n\n\t\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t\t            =>");
            continue_choice_1 = read_int();    // -1 when the input is not a number, so the loop repeats
        } while((continue_choice_1 < 0) || (continue_choice_1 > 5));

        if( continue_choice_1 == 0){
            anim_msg_on_demand("Going back Now......", 1200);  //return after TASK IS done
            return;
        }

        if(continue_choice_1 == 1) {	       //chosen to PRINT FULL TABLE
            show_all_students();
        } else if(continue_choice_1 == 2) {    //chosen to SORT STUDENT AND SHOW THEM AT ONCE
            show_students_of_batch();
        } else if(continue_choice_1 == 3) {    //all the students of one faculty
            const string faculty = ask_faculty("SEE STUDENTS OF A FACULTY");
            if(!faculty.empty()) {
                show_students_of_faculty(faculty, 0);
            }
        } else if(continue_choice_1 == 5) {    //every student, names from A to Z
            show_students_sorted_by_name();
        } else {                               //one faculty, one batch
            const string faculty = ask_faculty("SEE STUDENTS OF A FACULTY IN A SELECTED BATCH");
            if(faculty.empty()) {
                continue;
            }
            int batch;
            do {
                clearScreen();
                printf("\n\n\n\n\n\n\n\n\n\t\t");
                printf("\n\t\t\tFACULTY: %s", faculty.c_str());
                printf("\n\n\t\t\tEnter Student\' BATCH (eg. 2025) ( [0] TO GO BACK ) =>");
                batch = read_int();
            } while((batch != 0) && (batch < 1900 || batch > 2100));
            if(batch != 0) {
                show_students_of_faculty(faculty, batch);
            }
        }
    }
} //endline of student table display menu

//// 2025 -> "2025"  (C++11 has to_string, but the old TDM-GCC of Dev-C++ does not, so it is done with a stream)
string batch_text(int batch) {
    ostringstream out;
    out << batch;
    return out.str();
}

//// THE TWO QUESTIONS OF THE EDIT SCREEN ("do you want to change the address / phone ?")
int ask_change_choice(const Person& s, int step, const string& tail_label, const string& tail_value) {
    int choice;
    do {
        clearScreen();
        printf("\n=============================================================================================");
        printf("\n%s ID: %-11s  | NAME: %-30s | %s: %-4s",s.kind().c_str(),s.getId().c_str(),s.getName().c_str(),tail_label.c_str(),tail_value.c_str());
        printf("\n=============================================================================================");
        printf("\n\n=============================================================================================");
        printf("\n CURRENT ADDRESS: %s",s.getAddr().c_str());
        printf("\n=============================================================================================");
        printf("\n CURRENT PHONE NO: %s",s.getPhone().c_str());
        printf("\n=============================================================================================");
        printf("\nFirst We Will Like To Know Which Of Them Will You Want To Change!");
        if(step == 1) {
            printf("\n\n------------------------------- Step 1 of 2 -------------------------------------------------");
            printf("\n\nDo you want to change the Address ?   press [1] if YES     and    press [0] if NO  =>");
        } else {
            printf("\n\n------------------------------- Step 2 of 2 -------------------------------------------------");
            printf("\n\nDo you want to change the PHONE ?   press [1] if YES    and   press [0] if NO  =>");
        }
        choice = read_int();      // -1 when the input is not a number, so the loop repeats
    } while((choice != 1) && (choice != 0));
    return choice;
}

void m_1_stud_menu_2_edit_stu_det() {
    int ch;                  // getch() gives an int (a char would lose the special key codes)
    string find_id;           // student ID that needs to be changed

    ifstream fin("student.txt");
    if(!fin) {
        anim_msg_on_demand( "SOURCE FILE COULDNOT LOAD !", 2000);   // DATABASE COULD NOT LOAD
        anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
        return;
    }

    ofstream fout("copy.txt");
    if(!fout) {
        anim_msg_on_demand( "DESTINATION FILE COULDNOT LOAD !", 2000);   // DATABASE COULD NOT LOAD
        anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
        return;                  // fin closes by itself here (the C version leaked this file)
    }

    anim_msg_on_demand( "OPENING EDIT SECTION....", 1000);  // STUDENT EDITING MENU IS LOADING

    //1ST PART of this menu ************** where rules are shown
    do {
        clearScreen();
        printf("\n                             *STUDENT DETAILS EDIT SECTION*                                  ");
        printf("\n*********************************************************************************************\n");
        printf("*|||||||  DETAILS YOU CAN CHANGE |||||||||    |||||||||  DETAILS YOU CANNOT CHANGE  ||||||||*\n");
        printf("*********************************************************************************************\n");
        printf("*  1. ADDRESS OF THE STUDENT              *   *     1. STUDENTS ID                          *\n");
        printf("==========================================*   *==============================================\n");
        printf("*  2. PHONE NO. OF THE STUDENT            *   *     2. STUDENTS NAME                        *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     3. STUDENTS PROGRAMME                   *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     4. STUDENTS BATCH                       *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     5. STUDYING YEAR                        *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     6. STUDYING SEM                         *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     7. STUDENTS GENDER                      *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     8. BIRTH YEAR,  MONTH,  DATE            *\n");
        printf("==========================================*===*==============================================\n");
        
        printf("\n*********************************************************************************************\n");
        printf("*     REMINDER: System needs minimum alteration of collected data to run smoothly!          *\n");
        printf("*===========================================================================================*\n");
        printf("*  Deletion Of Data Is Not Allowed And Students Gets A New Id On Climbing To Higher Level!  *\n");
        printf("*===========================================================================================*\n");
        printf("\n                        PRESS [ENTER] TO PROCEED......");

    } while((ch = getch()) != '\r');

    //2ND PART of this menu ************* where decisons is taken
    clearScreen();
    printf(" -------------------------------------------------------------------------");
    printf("\n| TIPS: INPUT DONOT ALLOW [Extra white spaces BEFORE OR AFTER] the ID NO. | ");
    printf("\n -------------------------------------------------------------------------");
    printf("\n\n[eg. KNA/025/001 ] Please Enter The Students ID or NAME =>");
    safe_input(find_id, 40);
    if(!find_id.empty() && find_id.find('/') == string::npos) {      // no "/" in it, so it is a name and not an ID
        find_id = pick_member_by_name(find_id, true, false);
        if(find_id.empty()) {
            fin.close();
            fout.close();
            remove("copy.txt");                                      // nothing is changed
            return;
        }
    }

    bool found = false;
    Student s;
    while(fin >> s) {
        //mainlogic, we change the details in the same turn the ID gets found in the row of the file ! a success !
        if(s.getId() == find_id) {
            found = true;

            //PART A) FOR THE ADDRESS QN & CHOICE INTAKE
            if(ask_change_choice(s, 1, "BACH NO", batch_text(s.getBatch())) == 1) {
                string new_addr;
                printf("\n\n\tOLD ADDRESS=> %s", s.getAddr().c_str());
                printf("\n\n\tNEW ADDRESS=> ");
                safe_input(new_addr, 30);   //receiving new address from user
                s.setAddr(new_addr);
                anim_msg_on_demand( "Address Is Now UPDATED!", 1200);  // Address Is Received animation
            }

            //PART B) FOR THE PHONE QN & CHOICE INTAKE
            if(ask_change_choice(s, 2, "BACH NO", batch_text(s.getBatch())) == 1) {
                string new_phone;
                printf("\n\n\tOLD PHONE NO.=> %s", s.getPhone().c_str());
                printf("\n\n\tNEW PHONE NO.=> ");
                safe_input(new_phone, 20);   //receiving new phone no from user
                s.setPhone(new_phone);
                anim_msg_on_demand( "Phone No. Is Now UPDATED!", 1200);  // Phone No. Is Received animation
            }
        }
        fout << s;                         // every row, changed or not, goes to copy.txt
    }
    bool read_whole_file = fin.eof();      // false means the loop stopped at a broken row
    fin.close();
    fout.close();

    if(!read_whole_file) {
        // Swapping the files now would DELETE every row after the broken one, so nothing is touched.
        remove("copy.txt");
        anim_msg_on_demand("STUDENT FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3200);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }

    if(found) {
        remove("student.txt");
        if(rename("copy.txt","student.txt") != 0) {
            anim_msg_on_demand("FILE RENAME AND COPY FAILED !", 3200);  // STUDENT EDITING MENU IS CLOSING
            anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
            return;
        }
    } else {
        remove("copy.txt");                // nothing changed, so the old file stays as it is
        anim_msg_on_demand( "ID NOT FOUND IN OUR RECORD !", 2000);  // STUDENT EDITING MENU IS CLOSING
    }

    anim_msg_on_demand("Taking You Back Now.....", 1200);
} //LAST LINE OF EDITING STUDENT MENU



//// ASKS THE SEMESTER OF A NEW STUDENT AND KEEPS ASKING UNTIL IT BELONGS TO THE HALF OF THE YEAR THAT IS RUNNING.
//// Odd (1,3,5,7) and even (2,4,6,8) semesters never study together, so the other half is refused.
int ask_semester() {
    bool odd_running = Term::isOdd();
    int sem;
    while(true) {
        printf("\n %-30s | Enter Student Semester: ", odd_running ? "eg. 3    Input 1,3,5 or 7" : "eg. 4    Input 2,4,6 or 8");
        sem = read_int();                // -1 when the input is not a number
        if(sem < 1 || sem > 8) {
            show_problem("SEMESTER MUST BE A NUMBER FROM 1 TO 8 !");
        } else if(!Term::accepts(sem, odd_running)) {
            ostringstream msg;
            msg << "ONLY " << Term::halfName(odd_running) << " SEMESTERS ARE RUNNING NOW ! SEMESTER " << sem << " IS REFUSED";
            show_problem(msg.str());
        } else {
            return sem;
        }
    }
}

//// ACCOUNT & SECURITY MENU [5] : the term changes only once a semester / once a year, so it is kept here with the PIN.
//// The librarian first chooses WHAT is changing: the semester (BIT, BBA) or the study year (BBS, +2 SCI, +2 HM).
void m_6_account_5_new_term_menu() {
    int choice;
    while(true) {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |            |  F) ACCOUNT & SECURITY : NEW SEMESTER / NEW YEAR  |          *\n");
        printf("*********************************************************************************************\n");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [1]  NEW SEMESTER  : BIT / BBA students, every semester goes up by one");
        printf("* %-89s *\n", ("                        (running now: " + Term::halfName(Term::isOdd()) + ")").c_str());
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [2]  NEW YEAR      : BBS (4 years), +2 SCI (2 years), +2 HM (2 years)");
        printf("* %-89s *\n", "                        every study year goes up by one");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [3]  UNDO LAST CHANGE : brings back the students as they were before the last");
        printf("* %-89s *\n", "                        NEW SEMESTER or NEW YEAR (only the last one can be undone)");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [0]  BACK TO ACCOUNT & SECURITY MENU");
        printf("*********************************************************************************************");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(choice)) {
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }
        switch(choice) {
        case 1:
            m_6_account_5_1_new_semester();
            break;
        case 2:
            m_6_account_5_2_new_year();
            break;
        case 3:
            m_6_account_5_3_undo_last_change();
            break;
        case 0:
            return;
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSING 1,2,3 or 0\"\n", choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

//// YES / NO QUESTION THAT STAYS UNDER THE SCREEN ALREADY SHOWN (y_n_confirmation_func clears the screen first,
//// which would remove the numbers of students that the librarian has to read before deciding).
void ask_yes_no_below(int& decision, const string& question) {
    do {
        printf("\n   %s\n", question.c_str());
        printf("\n      [0] YES     [1] NO ?  ");
        decision = read_int();
        if(decision != 0 && decision != 1) {
            printf("\n   PLEASE PRESS 0 OR 1 !\n");
        }
    } while(decision != 0 && decision != 1);
}

//// LAST YEAR OF A YEAR-WISE FACULTY. 0 means the faculty is not year-wise (BIT, BBA and ELSE use semesters).
int last_year_of(const string& program) {
    if(program == "BBS")    return 4;
    if(program == "+2 SCI") return 2;
    if(program == "+2 HM")  return 2;
    return 0;
}

//// copy.txt (the new student list) becomes student.txt; the old student.txt is kept as backup_name.
//// false = nothing was changed (the old file is put back).
bool swap_in_new_student_file(const char* backup_name) {
    remove(backup_name);
    if(rename("student.txt", backup_name) != 0) {
        remove("copy.txt");
        return false;
    }
    if(rename("copy.txt", "student.txt") != 0) {
        rename(backup_name, "student.txt");      // put the old file back
        return false;
    }
    return true;
}

//// undo_kind.txt remembers WHAT the last change was ("SEM" or "YEAR"), so the undo knows what to put back.
void write_undo_kind(const string& kind) {
    ofstream out("undo_kind.txt");
    out << kind << "\n";
}

string read_undo_kind() {
    ifstream in("undo_kind.txt");
    string kind;
    if(!(in >> kind)) {
        return "";
    }
    return kind;
}

int count_students_in(const char* file) {
    ifstream fin(file);
    Student s;
    int n = 0;
    while(fin >> s) {
        n++;
    }
    return n;
}

//// [5] -> [1] : A NEW SEMESTER BEGINS. EVERY SEMESTER STUDENT MOVES UP BY ONE AND THE RUNNING HALF SWITCHES.
//// Semester 8 students have finished the course, so they stay as they are (the librarian can see them in the list).
//// BBS and +2 students have no semester (0), so they are not touched here (see m_6_account_5_2_new_year).
void m_6_account_5_1_new_semester() {
    bool odd_running = Term::isOdd();
    int to_raise = 0, finished = 0, yearly = 0;

    {                                            // first only COUNT, nothing is changed yet
        ifstream fin("student.txt");
        Student s;
        while(fin >> s) {
            if(s.getSem() >= 1 && s.getSem() <= 7) {
                to_raise++;
            } else if(s.getSem() >= 8) {
                finished++;
            } else {
                yearly++;
            }
        }
    }

    clearScreen();
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "          |  NEW SEMESTER : RAISE EVERY SEMESTER BY ONE  |");
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "");
    printf("* %-89s *\n", ("   NOW RUNNING  : " + Term::halfName(odd_running)).c_str());
    printf("* %-89s *\n", ("   AFTER THIS   : " + Term::halfName(!odd_running)).c_str());
    printf("* %-89s *\n", "");
    printf("*   %-38s : %-46d *\n", "Students moved up by one semester", to_raise);
    printf("*   %-38s : %-46d *\n", "Semester 8 / passed out (no change)", finished);
    printf("*   %-38s : %-46d *\n", "BBS / +2 students (use NEW YEAR)", yearly);
    printf("* %-89s *\n", "");
    printf("*********************************************************************************************\n");
    printf("   student.txt is kept as student_prev.txt, so the last change can be undone from the menu (UNDO LAST CHANGE).\n");

    if(to_raise == 0) {
        anim_msg_on_demand("NO STUDENT CAN BE MOVED UP !", 2000);
        return;
    }

    int sure;
    ask_yes_no_below(sure, "Start the NEW SEMESTER for everyone ?");
    if(sure != 0) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    Admin admin;
    admin.load();
    if(!verify_current_pin(admin)) {             // changing every student is serious, so the PIN is asked
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }

    ifstream fin("student.txt");
    ofstream fout("copy.txt");
    if(!fin || !fout) {
        fin.close();
        fout.close();
        remove("copy.txt");
        anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);
        return;
    }
    Student s;
    while(fin >> s) {
        if(s.getSem() >= 1 && s.getSem() <= 7) {
            s.setSem(s.getSem() + 1);
            s.setYear(Student::yearFromSemester(s.getSem()));
        }
        fout << s;                               // every row goes to copy.txt, raised or not
    }
    bool read_whole_file = fin.eof();            // false means the loop stopped at a broken row
    fin.close();
    fout.close();
    if(!read_whole_file) {
        remove("copy.txt");
        anim_msg_on_demand("STUDENT FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3200);
        return;
    }

    if(!swap_in_new_student_file("student_prev.txt")) {
        anim_msg_on_demand("FILE RENAME AND COPY FAILED ! NOTHING WAS CHANGED", 3200);
        return;
    }
    write_undo_kind("SEM");
    if(!Term::save(!odd_running)) {
        anim_msg_on_demand("STUDENTS MOVED UP BUT THE RUNNING SEMESTERS COULD NOT BE SAVED", 3200);
        return;
    }
    anim_msg_on_demand("NEW SEMESTER STARTED ! STUDENTS ARE MOVED UP", 2200);
    collect_count_of_data();
}

//// [5] -> [2] : A NEW STUDY YEAR BEGINS FOR THE YEAR-WISE FACULTIES (BBS 4 years, +2 SCI 2 years, +2 HM 2 years).
//// Every such student moves up one year; a student already in the last year of the faculty stays as he / she is.
//// BIT and BBA are never touched here and the running half (term.txt) is not changed.
void m_6_account_5_2_new_year() {
    const int KINDS = 3;
    const char* names[KINDS] = { "BBS", "+2 SCI", "+2 HM" };
    int to_raise[KINDS] = { 0, 0, 0 };
    int in_last[KINDS]  = { 0, 0, 0 };
    int total_raise = 0;

    {                                            // first only COUNT, nothing is changed yet
        ifstream fin("student.txt");
        Student s;
        while(fin >> s) {
            for(int k = 0; k < KINDS; k++) {
                if(s.getProgram() == names[k] && s.getSem() == 0) {
                    if(s.getYear() >= 1 && s.getYear() < last_year_of(names[k])) {
                        to_raise[k]++;
                        total_raise++;
                    } else {
                        in_last[k]++;
                    }
                }
            }
        }
    }

    clearScreen();
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "          |  NEW YEAR : RAISE EVERY STUDY YEAR BY ONE  |");
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "");
    printf("*   %-12s | %-24s | %-24s | %-18s *\n", "FACULTY", "MOVED UP BY ONE YEAR", "LAST YEAR / PASSED OUT", "LAST YEAR");
    for(int k = 0; k < KINDS; k++) {
        printf("*   %-12s | %-24d | %-24d | %-18d *\n", names[k], to_raise[k], in_last[k], last_year_of(names[k]));
    }
    printf("* %-89s *\n", "");
    printf("*********************************************************************************************\n");
    printf("   student.txt is kept as student_prev.txt, so the last change can be undone from the menu (UNDO LAST CHANGE).\n");

    if(total_raise == 0) {
        anim_msg_on_demand("NO STUDENT CAN BE MOVED UP !", 2000);
        return;
    }

    int sure;
    ask_yes_no_below(sure, "Start the NEW YEAR for BBS and +2 students ?");
    if(sure != 0) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    Admin admin;
    admin.load();
    if(!verify_current_pin(admin)) {             // changing many students is serious, so the PIN is asked
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }

    ifstream fin("student.txt");
    ofstream fout("copy.txt");
    if(!fin || !fout) {
        fin.close();
        fout.close();
        remove("copy.txt");
        anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);
        return;
    }
    Student s;
    while(fin >> s) {
        if(s.getSem() == 0) {
            int last = last_year_of(s.getProgram());
            if(last > 0 && s.getYear() >= 1 && s.getYear() < last) {
                s.setYear(s.getYear() + 1);
            }
        }
        fout << s;                               // every row goes to copy.txt, raised or not
    }
    bool read_whole_file = fin.eof();            // false means the loop stopped at a broken row
    fin.close();
    fout.close();
    if(!read_whole_file) {
        remove("copy.txt");
        anim_msg_on_demand("STUDENT FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3200);
        return;
    }

    if(!swap_in_new_student_file("student_prev.txt")) {
        anim_msg_on_demand("FILE RENAME AND COPY FAILED ! NOTHING WAS CHANGED", 3200);
        return;
    }
    write_undo_kind("YEAR");
    anim_msg_on_demand("NEW YEAR STARTED ! STUDENTS ARE MOVED UP", 2200);
    collect_count_of_data();
}

//// [5] -> [3] : UNDO THE LAST NEW SEMESTER / NEW YEAR.
//// student_prev.txt (the students as they were before that change) becomes student.txt again. After an undo of a
//// NEW SEMESTER the running half in term.txt is switched back too. Only the LAST change can be undone, one time.
void m_6_account_5_3_undo_last_change() {
    const string kind = read_undo_kind();
    ifstream test("student_prev.txt");
    if((kind != "SEM" && kind != "YEAR") || !test) {
        test.close();
        anim_msg_on_demand("NOTHING TO UNDO ! NO NEW SEMESTER OR NEW YEAR WAS DONE BEFORE", 3000);
        return;
    }
    test.close();

    const int now_count  = count_students_in("student.txt");
    const int back_count = count_students_in("student_prev.txt");
    const bool odd_running = Term::isOdd();

    clearScreen();
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "          |  UNDO LAST CHANGE  |");
    printf("*********************************************************************************************\n");
    printf("* %-89s *\n", "");
    printf("*   %-38s : %-46s *\n", "Last change was", kind == "SEM" ? "NEW SEMESTER" : "NEW YEAR");
    printf("*   %-38s : %-46d *\n", "Students now", now_count);
    printf("*   %-38s : %-46d *\n", "Students in the backup", back_count);
    if(kind == "SEM") {
        printf("*   %-38s : %-46s *\n", "Running half now", Term::halfName(odd_running).c_str());
        printf("*   %-38s : %-46s *\n", "Running half after undo", Term::halfName(!odd_running).c_str());
    }
    printf("* %-89s *\n", "");
    printf("*********************************************************************************************\n");
    printf("   Everything added or edited after that change will be LOST (see the two counts above).\n");
    if(now_count != back_count) {
        printf("   WARNING : the counts are different, so students were added after the change !\n");
    }

    int sure;
    ask_yes_no_below(sure, "Undo the last change ?");
    if(sure != 0) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    Admin admin;
    admin.load();
    if(!verify_current_pin(admin)) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }

    remove("copy.txt");
    if(rename("student.txt", "copy.txt") != 0) {
        anim_msg_on_demand("FILE RENAME AND COPY FAILED ! NOTHING WAS CHANGED", 3200);
        return;
    }
    if(rename("student_prev.txt", "student.txt") != 0) {
        rename("copy.txt", "student.txt");           // put the current file back
        anim_msg_on_demand("FILE RENAME AND COPY FAILED ! NOTHING WAS CHANGED", 3200);
        return;
    }
    remove("copy.txt");
    remove("undo_kind.txt");                         // one undo only, so the same change cannot be undone twice
    if(kind == "SEM" && !Term::save(!odd_running)) {
        anim_msg_on_demand("STUDENTS ARE BACK BUT THE RUNNING HALF COULD NOT BE SAVED", 3200);
        return;
    }
    anim_msg_on_demand("LAST CHANGE IS UNDONE ! STUDENTS ARE BACK AS THEY WERE", 2200);
    collect_count_of_data();
}

void m_1_stud_menu_3_add_stu_det() {
    int i = Student::getTotal();    // students counted so far, grows by one for every student added here

    {
        ofstream test("student.txt", ios::app);     // can the file be opened for adding ?
        if(!test) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
            return;
        }
    }
    anim_msg_on_demand("Storage is Getting ready......", 1200);  // DATABASE IS LOADING

    ask_enter_to_proceed();
    while(true) {
        int continue_choice;
        do {
            clearScreen();
            Sleep(f_a);
            printf("*********************************************************************************************\n");
            printf("*                          |  HERE YOU CAN ADD STUDENTS DETAILS  |                          *\n");
            printf("*********************************************************************************************\n");
            
            printf("\n\n\n\n\n");
            printf("                   TO BEGIN => PRESS [1]         TO LEAVE => PRESS [0]                         ");
            printf("\n\n                                     =>");
            continue_choice = read_int();
            if(continue_choice == 0) {
                collect_count_of_data();    //TO scan data if changes are there
                return;
            }
        } while(continue_choice != 0 && continue_choice != 1);

        if(i >= Student::CAPACITY) {          // the C version compared with the BOOKS capacity here
            anim_msg_on_demand("Students Records Limit is Full....sorry !", 2500);
            break;
        }

        //record taking part begins here
        Student s;
        string text, letter;
        int sem = 0, year = 0;

        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*                    |  PLEASE FILL UP [EVERY] DETAILS CAREFULLY  |                         *\n");
        printf("*********************************************************************************************\n");
        printf("Guideline: YOU WILL BE ASKED TO VERIFY IF EVERY ENTRY OF YOURS IS 100%% CORRECT, AT THE END !\n");

        printf("\n                                    Step 1 of 2                                            \n");
        printf("\n %-30s | Enter Student Name: ","eg. Nirmal Pd. Subedi ");								//  2nd value
        safe_input(text, 30);   				 //SAFE INPUT FUNC IS USED INSTEAD OF FGETS()
        s.setName(text);
        printf("=============================================================================================");

        printf("\n\n\n   ENTER LETTER: \"A\" if BIT,  \"B\" if BBS,  \"C\" if BBA,  \"D\" if +2 Science,  \"E\" if +2 HM  ");
        printf("\n=============================================================================================");
        letter = ask_faculty_letter("Enter Program Name", "eg.  \"A\"   if it\'s BIT ");
        printf("=============================================================================================");

        printf("\n %-30s | Enter Address: ","eg. Kawasoti-02,Nawalpur");				//***not in table		//  6th value
        safe_input(text, 30);
        s.setAddr(text);
        printf("=============================================================================================");

        printf("\n %-30s | Enter Gender: ","eg. \"M\"  for Male  [M/F/O]");			//  6th value
        safe_input(text, 8);
        s.setGender(text);
        printf("=============================================================================================");


        if(letter == "A" || letter == "C"){  // BIT AND BBA
            sem = ask_semester();       // only the semesters of the running half of the year are accepted
            year = Student::yearFromSemester(sem);
        }else if(letter == "B" || letter == "D" || letter == "E"){
            printf("\n %-30s | Enter Student Year: ","eg. 2    Input Study Year");
            year = read_int();
            sem = 0;
        }else{
            sem = ask_semester();
            printf("\n=============================================================================================");

            printf("\n %-30s | Enter Student Year: ","eg. 2    Input Study Year");
            year = read_int();
        }
        s.setSem(sem);
        s.setYear(year);

        printf("\n=============================================================================================");

        printf("\n %-30s | Enter Student BATCH: ","eg. 2025  Input 2001 to 2026");								//  5th value
        s.setBatch(read_int());
        printf("\n=============================================================================================");

        printf("\n %-30s | Enter Student Phone No.: ","eg.  +977-9847000000");								//  5th value
        safe_input(text, 20);
        s.setPhone(text);

        clearScreen();

        printf("*********************************************************************************************\n");
        printf("*                    |  PLEASE FILL UP [EVERY] DETAILS CAREFULLY  |                         *\n");
        printf("*********************************************************************************************\n");
        printf("Guideline: YOU WILL BE ASKED TO VERIFY IF EVERY ENTRY OF YOURS IS 100%% CORRECT, AT THE END ! \n");

        printf("\n                                    Step 2 of 2                                            \n");
        printf("=============================================================================================");
        printf("\n                           ****  DETAILS MUST BE IN [BS]  ****                              \n");

        int dob_year, dob_mth, dob_day;
        printf("\n %-30s | Birth Year: ","eg. 2060  Input 4-digits");					//  5th value
        dob_year = read_int();
        printf("=============================================================================================");

        printf("\n %-30s | Birth Month: ","eg.   05  Input 2-digits");					//  5th value
        dob_mth = read_int();
        printf("=============================================================================================");

        printf("\n %-30s | Birth Day: ","eg.   08  Input 2-digits");					//  5th value
        dob_day = read_int();
        printf("=============================================================================================");
        s.setDob(Date(dob_year, dob_mth, dob_day));
        // upto here is of the students

        // >>>> A => BIT || B => BBS || C => BBA || D => +2 Science || E => +2 HM  <<<<
        s.setProgram(Student::programFromLetter(letter));

        int verify;
        do {
            Sleep(f_a);
            printf("\n\n              Do you agree Every Data You Have Filled is 100%% Correct ?\n");
            Sleep(h_a);
            printf("\n                   IF YES => PRESS [1]         IF NO => PRESS [0]   ");
            printf("\n\n                                       =>");
            verify = read_int();
        } while(verify != 0 && verify != 1);

        if(verify == 0) {
            anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1500); // USER WANTS TO CANCEL
            continue;                    // back to the "TO BEGIN => PRESS [1]" screen (it was the goto REFILL_ALL_DATA)
        }

        s.generateId();       // STU-ID IS MADE FROM THE BATCH AND THE NEXT FREE NUMBER OF THE BATCH
        if(!s.appendToFile()) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }

        i++;
        if(i >= Student::CAPACITY) {
            anim_msg_on_demand("Student Records Limit Has Reached !", 2500);
            break;
        }
        anim_msg_on_demand("Your part is Done !", 600);
        printf("\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t Student of: %d BATCH", s.getBatch());
        printf("\n\n\t\t\t\t\t Name: \"%s\" ", s.getName().c_str());
        printf("\n\n\t\t\t\t\t Is successfully saved !");
        printf("\n\n\t\t\t\t\t Under, STUDENT ID: %s", s.getId().c_str());
        printf("\n\n\t\t\t\t\t Inside, File name: %s","student.txt");
        printf("\n\n\n\n\t\t\t\t\t PRESS [ENTER] TO CONTINUE.....");
        skip_line();
        clearScreen();

    }
}

void m_1_stud_menu_4_see_detail_n_print_id() {
    int row_no = 0;
    string student_id;
    int choice;
    int print_now;                  // ID entered by user

    ifstream fin("student.txt");
    if(!fin) {
        anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
        anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
        return;
    }
    anim_msg_on_demand( "DATABASE IS GETTING READY FOR YOU......", 1200);  // DATABASE IS LOADING
    ask_enter_to_proceed(); // has its own pre-system cls in function, ask enter to start
    printf("******************************************************************************************************************");
    printf("\n                                      **** INPUT GUIDELINES  ****                                                ");
    printf("\n================================================================================================================");
    printf("\n 1: YOU CAN SIMPLY [SELECT AND COPY] ANY ID NO. EG. =>KNA/025/001<= FROM [STUDENT LIST TABLE] AND PASTE HERE");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 2: INPUT DONOT ALLOW [Extra white spaces BEFORE OR AFTER] the ID NO. [YOU PASTE HERE] !");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 3: YES, [FALSE INPUT] to [go back to student menu] !");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 4: NO ID AT HAND ? TYPE THE STUDENT\'S NAME ( a part of it is enough ) AND CHOOSE FROM THE LIST");
    printf("\n================================================================================================================");

    printf("\n\n %-25s | Enter student ID or NAME =>","eg.  =>KNA/025/001  "); // ID entered by user is saved temporarily // ID entered by user is saved temporarily
    safe_input(student_id, 40);
    printf("\n\n");
    if(!student_id.empty() && student_id.find('/') == string::npos) {      // no "/" in it, so it is a name and not an ID
        student_id = pick_member_by_name(student_id, true, false);
        if(student_id.empty()) {
            return;
        }
    }

    Student s;
    bool success = false;
    while(fin >> s) {
        row_no++;
        if(s.getId() == student_id) {
            success = true;
            break;                  // found: s now holds this student (the C version kept reading a closed file here)
        }
    }
    fin.close();

    if(!success) {
        anim_msg_on_demand( "ID NOT FOUND IN OUR RECORD", 2000);   // NO DATA FOUND...
        anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
        return;
    }

    anim_msg_on_demand( "\tLOADING DETAILS......", 1200);   // SHOWING SUCCESS MSZ
    do {
        clearScreen();

        printf("****************************************************************************************************************\n");
        printf("*                                |  HERE IS YOUR STUDENT\'S DETAIL  |                                           *\n");
        printf("****************************************************************************************************************\n");

        printf("\n\n                                      ****  MAIN DETAILS  ****                                                ");
        printf("\n****************************************************************************************************************");
        printf("\n* %-11s  | %-30s|%-7s|    %-9s   |  %-5s| %-5s|  %-7s|  %-10s |","ID","NAME"," BATCH","PROGRAM","SEM","YEAR","GENDER","BIRTH-DATE");
        printf("\n****************************************************************************************************************");
        printf("\n* %-11s  | %-30s| %-4d  |     %-11s|   %-3d |   %-3d|%6s   |  %s |",
               s.getId().c_str(), s.getName().c_str(), s.getBatch(), s.getProgram().c_str(),
               s.getSem(), s.getYear(), s.getGender().c_str(), s.getDob().toScreenText().c_str());
        printf("\n*--------------------------------------------------------------------------------------------------------------*");

        printf("\n\n                                   ****  ADDITIONAL DETAILS  ****                                           \n");
        printf("================================================================================================================");
        printf("\n Home Address: %-30s",s.getAddr().c_str());
        printf("\n================================================================================================================");
        printf("\n Phone No:     %-30s",s.getPhone().c_str());
        printf("\n================================================================================================================");

        {   // FINE SECTION: the fines already paid, and the fine pending today on the books held now
            int books_held, pending_fine;
            Book::holdingsOf(s.getId(), Date::today(), books_held, pending_fine);
            printf("\n\n                                   ****  FINE DETAILS  ****                                           \n");
            printf("================================================================================================================");
            printf("\n Total Fine Paid: Rs %-6d", Fine::totalPaidBy(s.getId()));
            printf("\n================================================================================================================");
            printf("\n Pending Fine:    Rs %-6d  ( on %d book(s) held now )", pending_fine, books_held);
            printf("\n================================================================================================================");
            printf("\n Books Held Now:  %d of %d  ( the limit of a student )", books_held, s.maxBooks());
            printf("\n================================================================================================================");
        }

        printf("\n\nREMEMBER: THIS STUDENT IS IN [ROW NO. \"%03d\"]  OF THE [FULL STUDENTS TABLE] !",row_no);
        printf("\n\n\n");

        printf("\t\t\t\tPRESS [1] <=   TO PRINT STUDENT ID CARD");
        printf("\n\n\t\t\t\tPRESS [2] <=   TO SEE LIST OF BOOKS TAKEN");
        printf("\n\n\t\t\t\tPRESS [0] <=     TO GO BACK NOW");
        printf("\n\n\t\t\t\t    =>");

        choice = read_int();      // -1 when the input is not a number, so the loop repeats
        if(choice == 2) {
            show_holdings_screen(s);          // a clear window with the books taken; the detail screen is drawn again after it
        }

    } while((choice != 1) && (choice != 0));

    if(choice== 0) {
        anim_msg_on_demand("Going back Now......", 1200);  //return after TASK IS done
        return;
    }
    anim_msg_on_demand( "Generating ID Card.....", 1200);   // Loading SGenerating ID Card it has system cls

    do {
        clearScreen();
        print_id_card(s);

        printf("\n\t\t\t\t\tPRESS [1] <=   TO PRINT NOW");
        printf("\n\n\t\t\t\t\tPRESS [0] <=     TO CANCEL");
        printf("\n\n\t\t\t\t\t      =>");

        print_now = read_int();      // -1 when the input is not a number, so the loop repeats

    } while((print_now != 1 ) && (print_now != 0 ));

    if(print_now == 1) {
        anim_msg_on_demand("PLEASE CONNECT A PRINTER", 2000);   // Loading Students Menu Now...
        anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
    }
    else {
        anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1200); // USER WANTS TO CANCEL
        anim_msg_on_demand("Going back Now......", 1200);  //return after TASK IS done
    }

}

//===========================================================================================================
//                         >>>>>>> LOGIN WARNING, FIRST-LOGIN SETUP, PIN AND ACCOUNT MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: locked > login_warning > login        and       unlocked > menu_6_account_menu
//     All secrets (username, password, PIN) are kept by the Admin class, as hashes, in admin.txt
//===========================================================================================================

//// THE WARNING SHOWN BEFORE THE USERNAME IS ASKED
void login_warning_page() {
    int choice;
    do {
        clearScreen();
        printf("\n\n\n\n\n\n\n\n");
        printf("\t\t=====================================================================\n");
        printf("\t\t|                                                                   |\n");
        printf("\t\t|           YOUR ACTIVITY IS NOW BEING MONITORED                    |\n");
        printf("\t\t|           DO NOT PROCEED IF YOU ARE NOT AUTHORIZED                |\n");
        printf("\t\t|                                                                   |\n");
        printf("\t\t=====================================================================\n");
        printf("\n\n\t\t\tCancel Login      => Press [0]\n");
        printf("\n\t\t\tProceed to Login  => Press [1]\n");
        printf("\n\t\t\t                    =>");
        choice = read_int();                 // -1 when the input is not a number, so the loop repeats
    } while((choice != 0) && (choice != 1));

    if(choice == 1) {
        login_page();
    }
    // choice 0: just return, the locked menu draws itself again
}

//// ONE SMALL PROBLEM MESSAGE (clears the screen for a moment, the caller draws its page again)
void show_problem(const string& text) {
    anim_msg_on_demand(text, 1800);
}

//// ASKS A NEW USERNAME (typed in the open, so a typing mistake can be seen).
//// allow_cancel: an empty Enter gives "" (= the librarian changed their mind). Otherwise it asks again.
string ask_new_username(const string& heading, bool allow_cancel) {
    string text;
    while(true) {
        clearScreen();
        printf("\n%s\n", heading.c_str());
        printf("\n\n  USERNAME RULES: AT LEAST 4 CHARACTERS, NOT THE DEFAULT ONE");
        if(allow_cancel) {
            printf("\n  (just press [ENTER] to cancel)");
        }
        printf("\n\n\n  Enter NEW USERNAME => ");
        safe_input(text, 31);
        if(allow_cancel && text.empty()) {
            return "";
        }
        string problem = Admin::checkNewUsername(text);
        if(problem.empty()) {
            return text;
        }
        show_problem(problem);
    }
}

//// ASKS A NEW PASSWORD TWO TIMES (hidden). Same cancel rule as above.
string ask_new_password(const string& heading, bool allow_cancel) {
    string first, second;
    while(true) {
        clearScreen();
        printf("\n%s\n", heading.c_str());
        printf("\n\n  PASSWORD RULES: AT LEAST 8 CHARACTERS, NOT THE DEFAULT ONE");
        if(allow_cancel) {
            printf("\n  (just press [ENTER] to cancel)");
        }
        printf("\n\n\n  Enter NEW PASSWORD   : ");
        read_hidden(first, 30);
        printf("\n");
        if(allow_cancel && first.empty()) {
            return "";
        }
        string problem = Admin::checkNewPassword(first);
        if(!problem.empty()) {
            show_problem(problem);
            continue;
        }
        printf("\n  Enter it AGAIN       : ");
        read_hidden(second, 30);
        printf("\n");
        if(first == second) {
            return first;
        }
        show_problem("THE TWO ENTRIES ARE NOT THE SAME ! TRY AGAIN");
    }
}

//// ASKS A NEW PIN TWO TIMES (hidden)
string ask_new_pin(const string& heading, bool allow_cancel) {
    string first, second;
    while(true) {
        clearScreen();
        printf("\n%s\n", heading.c_str());
        printf("\n\n  PIN RULES: EXACTLY 4 DIGITS, NOT 1234");
        if(allow_cancel) {
            printf("\n  (just press [ENTER] to cancel)");
        }
        printf("\n\n\n  Enter NEW PIN        : ");
        read_hidden(first, 12);
        printf("\n");
        if(allow_cancel && first.empty()) {
            return "";
        }
        string problem = Admin::checkNewPin(first);
        if(!problem.empty()) {
            show_problem(problem);
            continue;
        }
        printf("\n  Enter it AGAIN       : ");
        read_hidden(second, 12);
        printf("\n");
        if(first == second) {
            return first;
        }
        show_problem("THE TWO ENTRIES ARE NOT THE SAME ! TRY AGAIN");
    }
}

//// ASKS THE LIBRARIAN'S NAME (used on the letters to the administration)
string ask_librarian_name(const string& heading, bool allow_cancel) {
    string text;
    while(true) {
        clearScreen();
        printf("\n%s\n", heading.c_str());
        printf("\n\n  eg. Mr. Ram Prasad Sharma   (this name is printed at the end of the letters)");
        if(allow_cancel) {
            printf("\n  (just press [ENTER] to cancel)");
        }
        printf("\n\n\n  Enter LIBRARIAN NAME => ");
        safe_input(text, 31);
        if(allow_cancel && text.empty()) {
            return "";
        }
        string problem = Admin::checkLibrarianName(text);
        if(problem.empty()) {
            return text;
        }
        show_problem(problem);
    }
}

//// SAVES admin.txt AND SHOWS A MESSAGE IF IT FAILED (false = failed)
bool save_admin_or_complain(const Admin& admin) {
    if(!admin.save()) {
        show_problem("admin.txt COULD NOT BE SAVED ! NOTHING WAS CHANGED");
        return false;
    }
    return true;
}

//// RIGHT AFTER A LOGIN WITH THE DEFAULT USERNAME AND PASSWORD: THE LIBRARIAN MUST CHOOSE NEW ONES (no way around it)
void force_login_setup(Admin& admin) {
    while(true) {
        clearScreen();
        printf("\n\n\n\n\n");
        printf("\t\t=====================================================================\n");
        printf("\t\t|  FIRST LOGIN: THE DEFAULT USERNAME AND PASSWORD MUST BE CHANGED   |\n");
        printf("\t\t|  NOW. YOU CANNOT OPEN THE MAIN MENU BEFORE THIS IS DONE.          |\n");
        printf("\t\t=====================================================================\n");
        printf("\n\n\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
        skip_line();

        string user = ask_new_username("  STEP 1 of 3  -  NEW USERNAME", false);
        string pass = ask_new_password("  STEP 2 of 3  -  NEW PASSWORD", false);
        string name = admin.getLibrarian();
        if(name.empty()) {
            name = ask_librarian_name("  STEP 3 of 3  -  LIBRARIAN NAME", false);
        }
        admin.setUsername(user);
        admin.setPassword(pass);
        admin.setLibrarian(name);
        if(admin.save()) {
            break;
        }
        // the file could not be written: nothing is kept, the whole setup starts again
        admin = Admin();
        show_problem("admin.txt COULD NOT BE SAVED ! CHECK THE FOLDER, THEN TRY AGAIN");
    }
    anim_msg_on_demand("NEW LOGIN IS SAVED ! PLEASE REMEMBER IT", 1800);
}

//// ASKS FOR THE CURRENT PASSWORD BEFORE A CHANGE (3 tries; an empty Enter cancels). true = correct
bool verify_current_password(const Admin& admin) {
    for(int left = 3; left > 0; left--) {
        string typed;
        clearScreen();
        printf("\n\n\n\n\n\t\t\tFor safety, type the CURRENT PASSWORD  (empty [ENTER] = cancel)\n");
        printf("\n\t\t\t%d try left\n\n\t\t\tCURRENT PASSWORD: ", left);
        read_hidden(typed, 30);
        if(typed.empty()) {
            return false;
        }
        if(admin.passwordMatches(typed)) {
            return true;
        }
        show_problem("WRONG PASSWORD !");
    }
    anim_msg_on_demand("TOO MANY WRONG TRIES ! NOTHING WAS CHANGED", 2000);
    return false;
}

//// SAME FOR THE PIN
bool verify_current_pin(const Admin& admin) {
    for(int left = 3; left > 0; left--) {
        string typed;
        clearScreen();
        printf("\n\n\n\n\n\t\t\tFor safety, type the CURRENT PIN  (empty [ENTER] = cancel)\n");
        printf("\n\t\t\t%d try left\n\n\t\t\tCURRENT PIN: ", left);
        read_hidden(typed, 12);
        if(typed.empty()) {
            return false;
        }
        if(admin.pinMatches(typed)) {
            return true;
        }
        show_problem("WRONG PIN !");
    }
    anim_msg_on_demand("TOO MANY WRONG TRIES ! NOTHING WAS CHANGED", 2000);
    return false;
}

//// THE LAST STEP OF EVERY ISSUE / RETURN / RENEW: THE 4-DIGIT PIN. true = go on and save, false = cancelled
//// A PIN that is still the default one must be changed first.
bool ask_pin_to_complete(const char* action, const string& details, const Person& member) {
    Admin admin;
    admin.load();
    if(admin.pinIsDefault()) {
        clearScreen();
        printf("\n\n\n\n\n");
        printf("\t\t=====================================================================\n");
        printf("\t\t|  THE DEFAULT PIN MUST BE CHANGED BEFORE THE FIRST TRANSACTION.    |\n");
        printf("\t\t=====================================================================\n");
        printf("\n\n\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
        skip_line();
        while(true) {
            admin.setPin(ask_new_pin("  CHOOSE A NEW 4-DIGIT PIN", false));
            if(admin.save()) {
                break;
            }
            admin.load();
            show_problem("admin.txt COULD NOT BE SAVED ! TRY AGAIN");
        }
        anim_msg_on_demand("NEW PIN IS SAVED ! PLEASE REMEMBER IT", 1800);
    }

    for(int left = 3; left > 0; left--) {
        string typed;
        clearScreen();
        printf("\n\n\n\n\n");
        printf("\t\t\t\t\t LAST STEP: %s", action);
        printf("%s", details.c_str());                      // what is being completed (the books)
        printf("\n\n\t\t\t\t\t %s: %s  ( %s )", member.kind().c_str(), member.getName().c_str(), member.getId().c_str());
        printf("\n\n\n\t\t\t\t\t ENTER THE 4-DIGIT PIN TO COMPLETE  (empty [ENTER] = cancel)");
        printf("\n\n\t\t\t\t\t %d try left   PIN: ", left);
        read_hidden(typed, 12);
        if(typed.empty()) {
            break;
        }
        if(admin.pinMatches(typed)) {
            return true;
        }
        show_problem("WRONG PIN !");
    }
    anim_msg_on_demand("PIN NOT ACCEPTED ! NOTHING WAS SAVED", 2200);
    return false;
}

//// MENU 5 (comes in a later step)
//===========================================================================================================
//                              >>>>>>> E) DEMAND & NOTIFICATION MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>.>unlocked>DEMAND     ...... [1] order list + letter, [2] queue, [3] notification (a demonstration), [4] queue settings
//===========================================================================================================
void menu_5_demand_menu() {
    int demand_menu_choice;

    while(true) {                // ---- loop for the [SUB MENU] DEMAND & NOTIFICATION section ----
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |                  |  E) DEMAND & NOTIFICATION MENU  |                      *\n");
        printf("* --------------                     -------------------------------                        *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *      PLACE NEW ORDER      *             *    SEE & MODIFY QUEUE     *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *    FOR A BOOK TO ADMIN    *             *    OF WAITING MEMBERS     *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [1]                                  PRESS [2]                   *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *     SEND NOTIFICATION     *             *      QUEUE SETTINGS       *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *        TO MEMBERS         *             *     (CLEAR THE QUEUE)     *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [3]                                  PRESS [4]                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II SUB  MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [9] TO REFRESH                                                                     *");
        printf("\n                                PRESS [0] TO OPEN MAIN-MENU                                  ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(demand_menu_choice)) {                            // handling input choice != INTEGERS
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(demand_menu_choice) {
        case 1:
            m_5_demand_menu_1_order_menu();
            break;
        case 3:
            m_5_demand_menu_3_notification();
            break;
        case 2:
            m_5_demand_menu_2_see_modify_queue();
            break;
        case 4:
            m_5_demand_menu_4_queue_settings();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if chagesa are there
            break;
        case 0:
            return;  // ---- Back to the unlocked MAIN MENU PAGE ----
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSing 1,2,3,4,9 or 0\"\n",demand_menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

//// THE MEMBER CHOSE "[1] WISH TO BE IN THE QUEUE": SAVE THE REQUEST AND SHOW THE TOKEN
void join_queue_screen(const Person& member, const Book& book, const Date& today) {
    int token = 0;
    const Waiting::AddResult result = Waiting::add(member.getId(), book.getUniqueNo(), today, token);

    clearScreen();
    printf("\n\n\n\n\n\n\n");
    if(result == Waiting::CANT_WRITE) {
        printf("\n\n\t\t\t\t\tQUEUE COULD NOT BE SAVED IN queue.txt !");
        printf("\n\n\t\t\t\t\tNOTHING WAS CHANGED.");
        printf("\n\n\n\n\t\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
        skip_line();
        return;
    }
    if(result == Waiting::ALREADY_WAITING) {
        printf("\n\n\t\t\t\t\t%s: %s", member.kind().c_str(), member.getName().c_str());
        printf("\n\n\t\t\t\t\tIS ALREADY IN THE QUEUE OF THIS BOOK");
    } else {
        printf("\n\n\t\t\t\t\t%s: %s", member.kind().c_str(), member.getName().c_str());
        printf("\n\n\t\t\t\t\tIS NOW IN THE QUEUE OF THIS BOOK");
    }
    printf("\n\n\t\t\t\t\tBOOK TITLE: %s", book.getTitle().c_str());
    printf("\n\n\t\t\t\t\tTOKEN NO: %s", Waiting::tokenText(book.getUniqueNo(), token).c_str());
    printf("\n\n\t\t\t\t\tMEMBERS AHEAD IN THE LINE: %d", Waiting::peopleAhead(book.getUniqueNo(), token));
    printf("\n\n\t\t\t\t\t(THE SENDING OF THE NOTIFICATION IS A FUTURE WORK OF THIS PROJECT)");
    printf("\n\n\n\n\t\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
    skip_line();
}

//// MENU 5 -> [1]: THE ORDER LIST (books the librarian wants from the administration) AND THE LETTER
void m_5_demand_menu_1_order_menu() {
    int choice;
    while(true) {
        do {
            clearScreen();
            printf("**********************************************************************************************\n");
            printf("*                      ORDER NEW BOOKS FROM THE ADMINISTRATION                               *\n");
            printf("**********************************************************************************************\n");
            printf("\n\n\t\t\t\tBOOKS IN THE ORDER LIST NOW: %d", static_cast<int>(OrderItem::loadAll().size()));
            printf("\n\n\n\t\t\t\tPRESS [1] <=   TO ADD A NEW BOOK TO THE ORDER LIST");
            printf("\n\n\t\t\t\tPRESS [2] <=   TO SEND THE LIST TO THE ADMIN ( LETTER )");
            printf("\n\n\t\t\t\tPRESS [3] <=   TO SEE / REMOVE THE BOOKS OF THE LIST");
            printf("\n\n\t\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t\t            =>");
            choice = read_int();      // -1 when the input is not a number, so the loop repeats
        } while((choice < 0) || (choice > 3));

        if(choice == 0) {
            anim_msg_on_demand("Loading Demand Menu Now.....", 1200);
            return;
        }
        if(choice == 1) {
            add_order_item();
        } else if(choice == 2) {
            show_order_letter();
        } else {
            see_order_list();
        }
    }
}

//// ASKS THE FIVE FACTS OF A BOOK TO ORDER AND KEEPS THEM IN orders.txt
void add_order_item() {
    const vector<OrderItem> all = OrderItem::loadAll();
    if(static_cast<int>(all.size()) >= OrderItem::CAPACITY) {
        anim_msg_on_demand("THE ORDER LIST IS FULL ! REMOVE A BOOK FIRST", 2500);
        return;
    }

    string title, author, edition;
    int copies = 0;
    clearScreen();
    printf("\n\n\t\t\tADD A BOOK TO THE ORDER LIST       ( [0] AT THE BOOK NAME = CANCEL )");
    printf("\n\n\t\t\tBook NAME        =>");
    safe_input(title, 41);
    if(title == "0" || title.find_first_not_of(' ') == string::npos) {
        return;
    }
    printf("\n\t\t\tAUTHOR           =>");
    safe_input(author, 31);
    if(author.find_first_not_of(' ') == string::npos) {
        author = "--";
    }
    do {
        printf("\n\t\t\tCOPIES NEEDED ( 1 to 99 ) =>");
        copies = read_int();      // -1 when the input is not a number
    } while(copies < 1 || copies > 99);
    printf("\n\t\t\tEDITION ( eg. 12th, or [ENTER] if not known ) =>");
    safe_input(edition, 11);
    if(edition.find_first_not_of(' ') == string::npos) {
        edition = "--";
    }
    const string faculty = ask_faculty("FOR WHICH FACULTY IS THE BOOK NEEDED ?");
    if(faculty.empty()) {
        return;
    }

    const OrderItem item(title, author, copies, edition, faculty);
    for(size_t i = 0; i < all.size(); i++) {
        if(all[i].sameBookAs(item)) {
            anim_msg_on_demand("THIS BOOK IS ALREADY IN THE ORDER LIST !", 2200);
            return;
        }
    }

    int save_now;
    do {
        clearScreen();
        printf("\n\n\n\n\t\t\t\tBOOK NAME: %s", item.getTitle().c_str());
        printf("\n\n\t\t\t\tAUTHOR   : %s", item.getAuthor().c_str());
        printf("\n\n\t\t\t\tCOPIES   : %d", item.getCopies());
        printf("\n\n\t\t\t\tEDITION  : %s", item.getEdition().c_str());
        printf("\n\n\t\t\t\tFACULTY  : %s", item.getFaculty().c_str());
        printf("\n\n\n\t\t\t\tADD IT TO THE ORDER LIST ?   [1] YES      [0] NO ");
        printf("\n\n\t\t\t\t                  =>");
        save_now = read_int();
    } while((save_now != 0) && (save_now != 1));

    if(save_now == 0) {
        anim_msg_on_demand("NOTHING WAS SAVED !", 1500);
        return;
    }
    if(OrderItem::append(item)) {
        anim_msg_on_demand("BOOK ADDED TO THE ORDER LIST !", 1500);
    } else {
        anim_msg_on_demand("orders.txt COULD NOT BE SAVED ! NOTHING WAS ADDED", 2500);
    }
}

//// THE TABLE OF THE ORDER LIST (the letter and the list screen both use it)
void print_order_table(const vector<OrderItem>& all, bool with_numbers) {
    const char* line = "-------------------------------------------------------------------------------------------";
    if(with_numbers) {
        printf("| %-3s | %-28s | %-24s | %-6s | %-8s | %-7s |\n", "NO", "Book Name", "Author", "Copies", "Edition", "Faculty");
    } else {
        printf("| %-28s | %-24s | %-6s | %-8s | %-7s |\n", "Book Name", "Author", "Copies", "Edition", "Faculty");
    }
    printf("%s\n", line);
    for(size_t i = 0; i < all.size(); i++) {
        if(with_numbers) {
            printf("| %-3d | %-28.28s | %-24.24s | %-6d | %-8.8s | %-7.7s |\n", static_cast<int>(i) + 1, all[i].getTitle().c_str(),
                   all[i].getAuthor().c_str(), all[i].getCopies(), all[i].getEdition().c_str(), all[i].getFaculty().c_str());
        } else {
            printf("| %-28.28s | %-24.24s | %-6d | %-8.8s | %-7.7s |\n", all[i].getTitle().c_str(),
                   all[i].getAuthor().c_str(), all[i].getCopies(), all[i].getEdition().c_str(), all[i].getFaculty().c_str());
        }
    }
    printf("%s\n", line);
}

//// SEE THE LIST, REMOVE ONE BOOK OR CLEAR IT
void see_order_list() {
    while(true) {
        const vector<OrderItem> all = OrderItem::loadAll();
        clearScreen();
        printf("**************************************  THE ORDER LIST  **************************************\n\n");
        if(all.empty()) {
            printf("\n\t\t\t\t------ THE ORDER LIST IS EMPTY ! ------\n");
        } else {
            print_order_table(all, true);
        }
        printf("\n\t\t\tPRESS [1] <=   TO REMOVE ONE BOOK FROM THE LIST");
        printf("\n\n\t\t\tPRESS [2] <=   TO CLEAR THE WHOLE LIST");
        printf("\n\n\t\t\tPRESS [0] <=   TO GO BACK");
        printf("\n\n\t\t\t=> ");
        const int pick = read_int();      // -1 when the input is not a number, the screen is simply drawn again
        if(pick == 0) {
            return;
        }
        if((pick == 1 || pick == 2) && all.empty()) {
            anim_msg_on_demand("THE ORDER LIST IS EMPTY, NOTHING TO CHANGE !", 1800);
            continue;
        }
        if(pick == 1) {
            printf("\n\t\t\tENTER THE [NO] TO REMOVE ( [0] TO CANCEL ) => ");
            const int no = read_int();
            if(no < 1 || no > static_cast<int>(all.size())) {
                if(no != 0) {
                    anim_msg_on_demand("NO SUCH NO IN THE LIST !", 1500);
                }
                continue;
            }
            printf("\n\t\t\tREMOVE \'%s\' FROM THE LIST ?   [1] YES, REMOVE\t[0] NO ?  => ", all[no - 1].getTitle().c_str());
            if(read_int() == 1) {
                vector<OrderItem> keep = all;
                keep.erase(keep.begin() + (no - 1));
                if(OrderItem::saveAll(keep)) {
                    anim_msg_on_demand("BOOK REMOVED FROM THE LIST !", 1500);
                } else {
                    anim_msg_on_demand("orders.txt COULD NOT BE CHANGED ! NOTHING WAS REMOVED", 2500);
                }
            } else {
                anim_msg_on_demand("NOTHING WAS CHANGED !", 1200);
            }
        } else if(pick == 2) {
            printf("\n\t\t\tTHIS REMOVES ALL %d BOOK(S) FROM THE LIST AND CANNOT BE UNDONE.", static_cast<int>(all.size()));
            printf("\n\t\t\tARE YOU SURE ?   [1] YES, CLEAR IT\t[0] NO ?  => ");
            if(read_int() == 1) {
                if(OrderItem::saveAll(vector<OrderItem>())) {
                    anim_msg_on_demand("THE ORDER LIST IS CLEARED !", 1500);
                } else {
                    anim_msg_on_demand("orders.txt COULD NOT BE CHANGED ! NOTHING WAS CLEARED", 2500);
                }
            } else {
                anim_msg_on_demand("NOTHING WAS CHANGED !", 1200);
            }
        }
    }
}

//// THE LETTER TO THE ADMINISTRATION (the list is copied into it) + THE THREE OPTIONS BELOW IT
void show_order_letter() {
    const vector<OrderItem> all = OrderItem::loadAll();
    if(all.empty()) {
        anim_msg_on_demand("THE ORDER LIST IS EMPTY ! ADD BOOKS FIRST", 2200);
        return;
    }
    Admin admin;
    admin.load();
    const string librarian = admin.getLibrarian().empty() ? "Librarian" : "Mr/Ms. " + admin.getLibrarian();

    int choice;
    string message;                          // the last "failed" message, shown under the options
    do {
        clearScreen();
        printf("==========================================================================================\n");
        printf("                                                          Date: %s\n\n", Date::today().toScreenText().c_str());
        printf("To,\n");
        printf("The Administration\n\n");
        printf("    As per your request, here is the list of books currently in need to be added\n");
        printf("    to the library, as demanded by Students and respective Subject Teachers.\n\n");
        print_order_table(all, false);
        printf("\n\n                                                          From Librarian\n");
        printf("                                                          %s\n", librarian.c_str());
        printf("==========================================================================================\n");
        printf("\n\t\t\tPRESS [1] <=   TO PRINT OUT BY PRINTER");
        printf("\n\n\t\t\tPRESS [2] <=   TO SEND VIA INTERNAL MAIL");
        printf("\n\n\t\t\tPRESS [0] <=   TO GO BACK");
        if(!message.empty()) {
            printf("\n\n\t\t\t%s", message.c_str());
        }
        printf("\n\n\t\t\t=> ");
        choice = read_int();      // -1 when the input is not a number, so the loop repeats
        if(choice == 1) {
            message = "FAILED DUE TO TECHNICAL ERROR ( the printer is not connected: a FUTURE WORK of this project )";
        } else if(choice == 2) {
            message = "FAILED DUE TO TECHNICAL ERROR ( internal mail is not available: a FUTURE WORK of this project )";
        }
    } while(choice != 0);
    anim_msg_on_demand("Loading Order Menu Now.....", 1200);
}

//// A SMALL "SENDING" ANIMATION. The notification is NOT really sent: this is a demonstration of the idea.
void fake_sending(const string& what, int recipients) {
    printf("\n\n   >> %s", what.c_str());
    printf("\n   CONNECTING TO THE NOTIFICATION SERVICE ...");
    Sleep(700);
    printf(" CONNECTED");
    if(recipients <= 0) {
        printf("\n   NOBODY TO NOTIFY FOR THIS ONE RIGHT NOW.");
        return;
    }
    for(int step = 0; step <= 10; step++) {
        printf("\r   SENDING  [");
        for(int i = 0; i < 10; i++) {
            printf(i < step ? "#" : "-");
        }
        printf("] %3d%%", step * 10);
        fflush(stdout);
        Sleep(120);
    }
    printf("\n   NOTIFICATION SENT TO %d MEMBER(S).", recipients);
}

//// MENU 5 -> [3]: THE NOTIFICATION GIMMICK. The counts come from the real files, the sending is a demonstration.
void m_5_demand_menu_3_notification() {
    int choice;
    while(true) {
        do {
            clearScreen();
            printf("**********************************************************************************************\n");
            printf("*                            SEND NOTIFICATION TO MEMBERS                                    *\n");
            printf("**********************************************************************************************\n");
            printf("\n\n\t\t\tPRESS [1] <=   NEW BOOKS HAVE ARRIVED ( to all members )");
            printf("\n\n\t\t\tPRESS [2] <=   REQUESTED BOOK HAS RETURNED ( to the members of the queue )");
            printf("\n\n\t\t\tPRESS [3] <=   BOOKS FINE BEGINS IN 5 DAYS ( to the students it concerns )");
            printf("\n\n\t\t\tPRESS [4] <=   DO ALL AT ONCE");
            printf("\n\n\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t            =>");
            choice = read_int();      // -1 when the input is not a number, so the loop repeats
        } while((choice < 0) || (choice > 4));

        if(choice == 0) {
            anim_msg_on_demand("Loading Demand Menu Now.....", 1200);
            return;
        }

        // ---- the numbers: counted from the real files ----
        Student::countFromFile();
        Teacher::countFromFile();
        const int all_members = Student::getTotal() + Teacher::getTotal();

        const vector<Waiting> queue = Waiting::loadAll();
        int queue_ready = 0;                                  // members waiting for a book that has a copy on the shelf now
        set<int> queue_books;
        for(size_t i = 0; i < queue.size(); i++) {
            if(Book::availableOf(queue[i].getBookNo()) > 0) {
                queue_ready++;
                queue_books.insert(queue[i].getBookNo());
            }
        }

        const Date today = Date::today();                     // students whose book is due within 5 days (the fine starts after the due date)
        set<string> soon_members;
        int soon_books = 0;
        {
            bool whole = true;
            vector<Book> books = load_all_books(whole);
            for(size_t b = 0; b < books.size(); b++) {
                books[b].loadCopies();
                const vector<Copy>& list = books[b].getCopyList();
                for(size_t c = 0; c < list.size(); c++) {
                    if(list[c].isAvailable() || !Fine::appliesTo(list[c].getIsWith())) {
                        continue;
                    }
                    const int left = Date::daysBetween(today, Fine::dueDate(list[c].getIssuedOn()));
                    if(left >= 0 && left <= 5) {
                        soon_members.insert(list[c].getIsWith());
                        soon_books++;
                    }
                }
            }
        }

        clearScreen();
        printf("**********************************************************************************************\n");
        printf("*                            SENDING NOTIFICATIONS ...                                       *\n");
        printf("**********************************************************************************************\n");
        if(choice == 1 || choice == 4) {
            fake_sending("NEW BOOKS HAVE ARRIVED IN THE LIBRARY", all_members);
        }
        if(choice == 2 || choice == 4) {
            char text[120];
            sprintf(text, "YOUR REQUESTED BOOK HAS RETURNED  ( %d BOOK(S) ON THE SHELF FOR THE QUEUE )", static_cast<int>(queue_books.size()));
            fake_sending(text, queue_ready);
        }
        if(choice == 3 || choice == 4) {
            char text[120];
            sprintf(text, "YOUR BOOK FINE BEGINS IN 5 DAYS  ( %d BOOK(S) ARE DUE SOON )", soon_books);
            fake_sending(text, static_cast<int>(soon_members.size()));
        }
        printf("\n\n\n   ----------------------------------------------------------------------------------");
        printf("\n   NOTE: THE REAL SENDING ( SMS / E-MAIL ) IS NOT DONE BY THIS PROJECT, THE NUMBERS ABOVE");
        printf("\n         ARE COUNTED FROM THE REAL DATA. THIS PART WILL BE COMPLETED IN MY FUTURE PROJECT");
        printf("\n         AND IS MY GOAL.");
        printf("\n   ----------------------------------------------------------------------------------");
        printf("\n\nPRESS [ENTER] TO CONTINUE.....");
        skip_line();
    }
}

//// MENU 5 -> [2]: THE WHOLE QUEUE, GROUPED BY BOOK AND IN THE ORDER OF THE TOKENS, WITH THE OPTION TO REMOVE ONE ENTRY
struct QueueLine {
    Waiting     row;
    std::string memberName;
    std::string title;
    int         freeNow;              // copies of the book that are on the shelf right now (-1 = unknown)
};

void m_5_demand_menu_2_see_modify_queue() {
    int sort_choice = 1;          // 1 = by token (grouped by book), 2 = by member name, 3 = by free copies
    while(true) {
        // ---- the queue + the words that are not stored in it (reloaded every time, the list changes after a removal) ----
        const vector<Waiting> all = Waiting::loadAll();
        map<string, string> names;
        {
            ifstream sin("student.txt");
            Student s;
            while(sin >> s) {
                names[s.getId()] = s.getName();
            }
            ifstream tin("teacher.txt");
            Teacher t;
            while(tin >> t) {
                names[t.getId()] = t.getName();
            }
        }
        map<int, Book> books;
        map<int, int> free_copies;
        vector<QueueLine> lines;
        for(size_t i = 0; i < all.size(); i++) {
            QueueLine l;
            l.row = all[i];
            const map<string, string>::const_iterator nm = names.find(all[i].getMemberId());
            l.memberName = (nm == names.end()) ? "(not in list)" : nm->second;
            if(books.find(all[i].getBookNo()) == books.end()) {
                Book b;
                if(Book::find(all[i].getBookNo(), b) == Book::FOUND) {
                    int free_count = -1;
                    if(b.loadCopies() == Book::LOAD_OK) {
                        free_count = 0;
                        for(size_t c = 0; c < b.getCopyList().size(); c++) {
                            if(b.getCopyList()[c].isAvailable()) {
                                free_count++;
                            }
                        }
                    }
                    books[all[i].getBookNo()] = b;
                    free_copies[all[i].getBookNo()] = free_count;
                }
            }
            const map<int, Book>::const_iterator bk = books.find(all[i].getBookNo());
            l.title   = (bk == books.end()) ? "(not in list)" : bk->second.getTitle();
            l.freeNow = (bk == books.end()) ? -1 : free_copies[all[i].getBookNo()];
            lines.push_back(l);
        }

        // std::sort with LAMBDAS: the small function in [] says when line "a" must stand before line "b".
        // Every choice ends with "book, then token" so equal lines keep the real order of the line of that book.
        if(sort_choice == 2) {
            sort(lines.begin(), lines.end(), [](const QueueLine& a, const QueueLine& b) {
                const string na = to_upper(a.memberName), nb = to_upper(b.memberName);
                if(na != nb) {
                    return na < nb;
                }
                if(a.row.getBookNo() != b.row.getBookNo()) {
                    return a.row.getBookNo() < b.row.getBookNo();
                }
                return a.row.getToken() < b.row.getToken();
            });
        } else if(sort_choice == 3) {
            sort(lines.begin(), lines.end(), [](const QueueLine& a, const QueueLine& b) {
                if(a.freeNow != b.freeNow) {
                    return a.freeNow > b.freeNow;                       // books with the most free copies first
                }
                if(a.row.getBookNo() != b.row.getBookNo()) {
                    return a.row.getBookNo() < b.row.getBookNo();
                }
                return a.row.getToken() < b.row.getToken();
            });
        } else {
            sort(lines.begin(), lines.end(), [](const QueueLine& a, const QueueLine& b) {
                if(a.row.getBookNo() != b.row.getBookNo()) {
                    return a.row.getBookNo() < b.row.getBookNo();
                }
                return a.row.getToken() < b.row.getToken();
            });
        }

        const char* star = "***************************************************************************************************************************";
        clearScreen();
        printf("%s\n", star);
        char banner[160];
        sprintf(banner, "*  QUEUE OF MEMBERS WAITING FOR A RETURNED BOOK   |  WAITING NOW: %04d  |  SORTED: %s", static_cast<int>(lines.size()),
                sort_choice == 1 ? "BY TOKEN (BOOK WISE)" : (sort_choice == 2 ? "BY MEMBER NAME" : "BY FREE COPIES"));
        printf("%-122s*\n", banner);
        printf("%s\n", star);
        printf("* %-10s | %-10s | %-7s | %-28s | %-11s | %-24s | %-11s *\n","TOKEN","DATE","BOOK ID","BOOK TITLE","MEMBER ID","MEMBER NAME","FREE COPIES");
        printf("%s", star);
        if(lines.empty()) {
            printf("\n*%-121s*", "                                          NOBODY IS WAITING IN THE QUEUE");
        }
        for(size_t i = 0; i < lines.size(); i++) {
            const QueueLine& l = lines[i];
            char free_text[12];
            if(l.freeNow < 0) {
                sprintf(free_text, "?");
            } else {
                sprintf(free_text, "%d", l.freeNow);
            }
            printf("\n* %-10s | %-10s | %-7d | %-28.28s | %-11s | %-24.24s | %-11s *",
                   l.row.tokenText().c_str(), l.row.getRequestedOn().toScreenText().c_str(), l.row.getBookNo(),
                   l.title.c_str(), l.row.getMemberId().c_str(), l.memberName.c_str(), free_text);
        }
        printf("\n%s\n", star);
        printf("\n   TOKEN = BID + book no + place in the line of THAT book (every book has its own line).");
        printf("\n   FREE COPIES = copies of the book on the shelf now. A member can be served when it is more than 0.");
        printf("\n   (The sending of the notification is a FUTURE WORK of this project.)\n");

        printf("\n\t\t\tPRESS [1] <=   TO REMOVE ONE MEMBER FROM THE QUEUE");
        printf("\n\n\t\t\tPRESS [2] <=   TO SORT THE LIST");
        printf("\n\n\t\t\tPRESS [0] <=   TO GO BACK");
        printf("\n\n\t\t\t=> ");
        const int pick = read_int();      // -1 when the input is not a number, the screen is simply drawn again
        if(pick == 0) {
            anim_msg_on_demand("Loading Demand Menu Now.....", 1200);
            return;
        }
        if(pick == 2) {
            printf("\n\t\t\tSORT:  [1] BY TOKEN (BOOK WISE)    [2] BY MEMBER NAME    [3] BY FREE COPIES");
            printf("\n\n\t\t\t=> ");
            const int how = read_int();
            if(how >= 1 && how <= 3) {
                sort_choice = how;            // any other key keeps the sort as it was
            }
            continue;
        }
        if(pick != 1) {
            continue;
        }
        if(lines.empty()) {
            anim_msg_on_demand("THE QUEUE IS EMPTY, NOTHING TO REMOVE !", 1800);
            continue;
        }

        string token;
        printf("\n\t\t\tENTER THE [TOKEN] TO REMOVE ( eg. BID002-001 ) ( [0] TO CANCEL ) => ");
        safe_input(token, 12);
        token = to_upper(token);
        if(token == "0" || token.empty()) {
            continue;
        }
        bool found = false;
        for(size_t i = 0; i < lines.size(); i++) {
            if(lines[i].row.tokenText() == token) {
                found = true;
                printf("\n\t\t\tREMOVE TOKEN %s: %s (%s) FROM THE QUEUE OF \'%s\' ?", token.c_str(), lines[i].memberName.c_str(),
                       lines[i].row.getMemberId().c_str(), lines[i].title.c_str());
                printf("\n\n\t\t\t[1] YES, REMOVE\t[0] NO ?  => ");
                if(read_int() == 1) {
                    if(Waiting::removeByTokenText(token)) {
                        anim_msg_on_demand("MEMBER REMOVED FROM THE QUEUE !", 1500);
                    } else {
                        anim_msg_on_demand("QUEUE FILE COULD NOT BE CHANGED ! NOTHING WAS REMOVED", 2500);
                    }
                } else {
                    anim_msg_on_demand("NOTHING WAS CHANGED !", 1200);
                }
                break;
            }
        }
        if(!found) {
            anim_msg_on_demand("NO SUCH TOKEN IN THE QUEUE !", 1800);
        }
    }
}

//// MENU 5 -> [4]: QUEUE SETTINGS (clear the whole queue, with a question first)
void m_5_demand_menu_4_queue_settings() {
    while(true) {
        int choice;
        do {
            clearScreen();
            printf("*********************************************************************************************\n");
            printf("*                                 QUEUE SETTINGS                                            *\n");
            printf("*********************************************************************************************\n");
            printf("\n\n\t\t\t\tMEMBERS WAITING IN THE QUEUE NOW: %d", Waiting::countAll());
            printf("\n\n\n\t\t\t\tPRESS [1] <=   TO CLEAR THE QUEUE COMPLETELY");
            printf("\n\n\t\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t\t=> ");
            choice = read_int();      // -1 when the input is not a number, so the loop repeats
        } while((choice != 1) && (choice != 0));

        if(choice == 0) {
            anim_msg_on_demand("Loading Demand Menu Now.....", 1200);
            return;
        }

        const int waiting_now = Waiting::countAll();
        if(waiting_now == 0) {
            anim_msg_on_demand("THE QUEUE IS ALREADY EMPTY !", 1800);
            continue;
        }
        int sure;
        do {
            clearScreen();
            printf("\n\n\n\n\n\n\t\t\t\tTHIS WILL REMOVE ALL %d MEMBER(S) FROM THE QUEUE !", waiting_now);
            printf("\n\n\t\t\t\tTHE TOKEN NUMBERS START FROM 1 AGAIN AFTER THIS.");
            printf("\n\n\t\t\t\tTHIS CANNOT BE UNDONE. ARE YOU SURE ?");
            printf("\n\n\t\t\t\t[1] YES, CLEAR IT\t[0] NO, KEEP IT ?  ");
            printf("\n\n\t\t\t\t\t=> ");
            sure = read_int();
        } while((sure != 1) && (sure != 0));

        if(sure == 0) {
            anim_msg_on_demand("NOTHING WAS CHANGED !", 1500);
        } else if(Waiting::clearAll()) {
            anim_msg_on_demand("THE QUEUE IS CLEARED COMPLETELY !", 1800);
        } else {
            anim_msg_on_demand("QUEUE FILE COULD NOT BE CHANGED ! NOTHING WAS CLEARED", 2500);
        }
    }
}

void menu_6_account_menu() {
    int account_menu_choice;

    while(true) {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |                   |  F) ACCOUNT & SECURITY MENU  |                        *\n");
        printf("* --------------                     ------------------------------                         *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *        CHANGE LOGIN       *             *        CHANGE LOGIN       *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *          USERNAME         *             *          PASSWORD         *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [1]                                  PRESS [2]                   *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *       CHANGE 4-DIGIT      *             *      CHANGE LIBRARIAN     *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *            PIN            *             *            NAME           *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [3]                                  PRESS [4]                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II SUB  MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [5] FOR NEW SEMESTER / NEW YEAR                    PRESS [9] TO REFRESH            *");
        printf("\n                                PRESS [0] TO OPEN MAIN-MENU                                  ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(account_menu_choice)) {
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,5,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(account_menu_choice) {
        case 1:
            m_6_account_1_change_username();
            break;
        case 2:
            m_6_account_2_change_password();
            break;
        case 3:
            m_6_account_3_change_pin();
            break;
        case 4:
            m_6_account_4_change_librarian_name();
            break;
        case 5:
            m_6_account_5_new_term_menu();
            break;
        case 9:
            collect_count_of_data();
            break;
        case 0:
            return;  // ---- Back to the unlocked MAIN MENU PAGE ----
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSING 1,2,3,4,5,9 or 0\"\n",account_menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}


void m_6_account_1_change_username() {
    Admin admin;
    admin.load();
    if(!verify_current_password(admin)) {
        return;
    }
    string user = ask_new_username("  CHANGE USERNAME", true);
    if(user.empty()) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    if(admin.userMatches(user)) {
        show_problem("THE NEW USERNAME IS THE SAME AS THE OLD ONE");
        return;
    }
    admin.setUsername(user);
    if(save_admin_or_complain(admin)) {
        anim_msg_on_demand("USERNAME IS CHANGED !", 1500);
    }
}

void m_6_account_2_change_password() {
    Admin admin;
    admin.load();
    if(!verify_current_password(admin)) {
        return;
    }
    string pass = ask_new_password("  CHANGE PASSWORD", true);
    if(pass.empty()) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    if(admin.passwordMatches(pass)) {
        show_problem("THE NEW PASSWORD IS THE SAME AS THE OLD ONE");
        return;
    }
    admin.setPassword(pass);
    if(save_admin_or_complain(admin)) {
        anim_msg_on_demand("PASSWORD IS CHANGED !", 1500);
    }
}

void m_6_account_3_change_pin() {
    Admin admin;
    admin.load();
    if(!verify_current_pin(admin)) {
        return;
    }
    string pin = ask_new_pin("  CHANGE PIN", true);
    if(pin.empty()) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    if(admin.pinMatches(pin)) {
        show_problem("THE NEW PIN IS THE SAME AS THE OLD ONE");
        return;
    }
    admin.setPin(pin);
    if(save_admin_or_complain(admin)) {
        anim_msg_on_demand("PIN IS CHANGED !", 1500);
    }
}

void m_6_account_4_change_librarian_name() {
    Admin admin;
    admin.load();
    if(!verify_current_password(admin)) {
        return;
    }
    printf("\n");
    string name = ask_librarian_name("  CHANGE LIBRARIAN NAME  (now: " + admin.getLibrarian() + ")", true);
    if(name.empty()) {
        anim_msg_on_demand("NOTHING WAS CHANGED", 1200);
        return;
    }
    admin.setLibrarian(name);
    if(save_admin_or_complain(admin)) {
        anim_msg_on_demand("LIBRARIAN NAME IS CHANGED !", 1500);
    }
}

//===========================================================================================================
//                                   >>>>>>> D) TEACHERS MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>.>unlocked>TEACHER  .....calls see/edit/add TEACHER   --- handles TEACHER MENU choice
//===========================================================================================================
void menu_4_teacher_menu() {
    int teacher_menu_choice;

    while(true) {                // ---- loop for the [SUB MENU] TEACHERS MENU section ----
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |                   |  D) TEACHERS MENU  |                                  *\n");
        printf("* --------------                     --------------------                                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *     SEE  ALL TEACHERS     *             *      EDIT A TEACHER       *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *        LIST / TABLE       *             *          DETAILS          *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [1]                                  PRESS [2]                   *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *       ADD A TEACHER       *             *       SEE A TEACHER       *         *\n");
        printf("*           *    -------------------    *             *    -------------------    *         *\n");
        printf("*           *          DETAILS          *             *      & PRINT ID CARD      *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [3]                                  PRESS [4]                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II SUB  MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [9] TO REFRESH                                                                     *");
        printf("\n                                PRESS [0] TO OPEN MAIN-MENU                                  ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(teacher_menu_choice)) {                              // handling input choice != INTEGERS
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(teacher_menu_choice) {
        case 1:
            m_4_teach_menu_1_see_teacher_list();
            break;
        case 2:
            m_4_teach_menu_2_edit_teacher_det();
            break;
        case 3:
            m_4_teach_menu_3_add_teacher_det();
            break;
        case 4:
            m_4_teach_menu_4_see_detail_n_print_id();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if changes are there
            break;
        case 0:
            return;  // ---- Back to the unlocked MAIN MENU PAGE ----
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSing 1,2,3,4,9 or 0\"\n",teacher_menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

/////////////////////////////////////////////////////////
//menu choice 4 i.e. menu_4_teacher_menu WITH 4 CHOICES

//// THE COLUMN TITLE LINE OF THE TEACHER TABLE
void print_teacher_columns() {
    printf("\n* %-11s  | %-30s|  %-10s  |  %-7s|  %-10s | %-30s| ROW NO. |","ID","NAME","DEPARTMENT","GENDER","BIRTH-DATE","PHONE");
    printf("\n*********************************************************************************************************************************");
}

//// ONE TEACHER ROW OF THE TABLE
void print_teacher_row(const Teacher& t, int row_no) {
    printf("\n* %-11s  | %-30s|  %-10s  |%6s   |  %s | %-30s| ROW=> %03d",
           t.getId().c_str(), t.getName().c_str(), t.getDepartment().c_str(),
           t.getGender().c_str(), t.getDob().toScreenText().c_str(), t.getPhone().c_str(), row_no);
    printf("\n*-------------------------------------------------------------------------------------------------------------------------------*");
}

//// SEE THE TEACHERS: department "" = all of them, else only the teachers of that department
void show_teachers(const string& department) {
    ifstream fin("teacher.txt");
    int j = 0;
    bool success = false;
    clearScreen();
    printf("*********************************************************************************************************************************\n");
    if(department.empty()) {
        printf("*                                     |  Details of  %03d  Teachers  |                                                           *\n",Teacher::getTotal());
    } else {
        printf("*                                     | Teachers Of Department %-8s |                                                       *\n",department.c_str());
    }
    printf("*********************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF TEACHERS DATA: %03d  |\n",Teacher::CAPACITY);
    printf("\n\n");

    printf("*********************************************************************************************************************************");
    print_teacher_columns();
    Teacher t;
    while(fin >> t) {
        if(department.empty() || t.getDepartment() == department) {
            success = true;
            print_teacher_row(t, j + 1);
        }
        j++;
    }
    print_teacher_columns();
    if(!fin.eof()) {                       // the loop stopped at a broken row, not at the end of the file
        printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", j + 1);
    }
    if(!success) {
        printf("\n\n\t\t\tNO TEACHER RECORD IS AVAILABLE FOR THIS LIST !!!");
    }
    printf("\n           *YOU CAN [SELECT AND COPY] ANY ID NO. AND FIND MORE DETAILS IN [SEE A TEACHER] SUB MENU*");
    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();
    anim_msg_on_demand("Going Back to Options..... ", 1200);
}

//// ALL THE TEACHERS, THEIR NAMES FROM A TO Z (the ROW NO. is still the row of the teacher in teacher.txt)
struct SortedTeacher {
    Teacher t;
    int     fileRow;
};

void show_teachers_sorted_by_name() {
    vector<SortedTeacher> list;
    {
        ifstream fin("teacher.txt");
        Teacher t;
        int row = 0;
        while(fin >> t) {
            row++;
            SortedTeacher one;
            one.t = t;
            one.fileRow = row;
            list.push_back(one);
        }
    }
    sort(list.begin(), list.end(), [](const SortedTeacher& a, const SortedTeacher& b) {
        const string na = to_upper(a.t.getName()), nb = to_upper(b.t.getName());
        if(na != nb) {
            return na < nb;
        }
        return a.fileRow < b.fileRow;
    });

    clearScreen();
    printf("*********************************************************************************************************************************\n");
    printf("*%-127s*\n", centered("Details of All Teachers, Names from A to Z", 127).c_str());
    printf("*********************************************************************************************************************************\n");
    printf("                             |  TOTAL STORAGE CAPACITY OF TEACHERS DATA: %03d  |\n",Teacher::CAPACITY);
    printf("\n\n");

    printf("*********************************************************************************************************************************");
    print_teacher_columns();
    for(size_t i = 0; i < list.size(); i++) {
        print_teacher_row(list[i].t, list[i].fileRow);
    }
    print_teacher_columns();
    printf("\n\n   TEACHERS SHOWN: %03d", static_cast<int>(list.size()));
    printf("\n           *YOU CAN [SELECT AND COPY] ANY ID NO. AND FIND MORE DETAILS IN [SEE A TEACHER] SUB MENU*");
    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();
    anim_msg_on_demand("Going Back to Options..... ", 1200);
}

//// ASKS A LETTER A-E FOR THE DEPARTMENT (same letters as the student programs and the book shelves)
void print_department_letters() {
    printf("\n   ENTER LETTER: \"A\" if BIT,  \"B\" if BBS,  \"C\" if BBA,  \"D\" if +2 Science,  \"E\" if +2 HM  ");
    printf("\n=============================================================================================");
}

void m_4_teach_menu_1_see_teacher_list() {
    int choice;

    {
        ifstream test("teacher.txt");
        if(!test) {
            anim_msg_on_demand("NO TEACHER IS ADDED YET !", 2000);
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }
    }
    anim_msg_on_demand("Storage is Getting ready......", 1200);
    ask_enter_to_proceed();

    while(true) {
        do {
            clearScreen();
            printf("*************************************************************************************************************\n");
            printf("*                         |  HERE YOU CAN SEE DETAILS OF \'%03d\' TEACHERS  |                                  *\n",Teacher::getTotal());
            printf("*************************************************************************************************************\n");
            printf("* YOU CAN ALWAYS PRESS [9] WHILE IN SUB MENU TO REFRESH COUNT !                                              *");
            printf("\n\n\n\n\t\t\t\t");

            printf("PRESS [1] <=   TO SEE TEACHERS OF ALL DEPARTMENTS");
            printf("\n\n\t\t\t\tPRESS [2] <=   TO SEE TEACHERS OF A DEPARTMENT");
            printf("\n\n\t\t\t\tPRESS [3] <=   TO SEE ALL TEACHERS IN ASCENDING ORDER OF NAME ( A to Z )");
            printf("\n\n\t\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t\t            =>");
            choice = read_int();
        } while((choice < 0) || (choice > 3));

        if(choice == 0) {
            anim_msg_on_demand("Going back Now......", 1200);
            return;
        }
        if(choice == 1) {
            show_teachers("");
        } else if(choice == 3) {
            show_teachers_sorted_by_name();
        } else {
            const string department = ask_faculty("SEE TEACHERS OF A DEPARTMENT");     // same A-E question as the students\' faculty
            if(!department.empty()) {
                show_teachers(department);
            }
        }
    }
}

void m_4_teach_menu_2_edit_teacher_det() {
    int ch;
    string find_id;

    ifstream fin("teacher.txt");
    if(!fin) {
        anim_msg_on_demand("NO TEACHER IS ADDED YET !", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }
    ofstream fout("copy.txt");
    if(!fout) {
        anim_msg_on_demand("DESTINATION FILE COULDNOT LOAD !", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }

    anim_msg_on_demand("OPENING EDIT SECTION....", 1000);

    do {
        clearScreen();
        printf("\n                             *TEACHER DETAILS EDIT SECTION*                                  ");
        printf("\n*********************************************************************************************\n");
        printf("*|||||||  DETAILS YOU CAN CHANGE |||||||||    |||||||||  DETAILS YOU CANNOT CHANGE  ||||||||*\n");
        printf("*********************************************************************************************\n");
        printf("*  1. ADDRESS OF THE TEACHER              *   *     1. TEACHERS ID                          *\n");
        printf("==========================================*   *==============================================\n");
        printf("*  2. PHONE NO. OF THE TEACHER            *   *     2. TEACHERS NAME                        *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     3. TEACHERS DEPARTMENT                  *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     4. TEACHERS GENDER                      *\n");
        printf("==========================================*   *==============================================\n");
        printf("*                                         *   *     5. BIRTH YEAR,  MONTH,  DATE            *\n");
        printf("==========================================*===*==============================================\n");

        printf("\n*********************************************************************************************\n");
        printf("*     REMINDER: System needs minimum alteration of collected data to run smoothly!          *\n");
        printf("*===========================================================================================*\n");
        printf("*  Deletion Of Data Is Not Allowed !                                                        *\n");
        printf("*===========================================================================================*\n");
        printf("\n                        PRESS [ENTER] TO PROCEED......");

    } while((ch = getch()) != '\r');

    clearScreen();
    printf(" -------------------------------------------------------------------------");
    printf("\n| TIPS: INPUT DONOT ALLOW [Extra white spaces BEFORE OR AFTER] the ID NO. | ");
    printf("\n -------------------------------------------------------------------------");
    printf("\n\n[eg. KNA/T/001 ] Please Enter The Teachers ID or NAME =>");
    safe_input(find_id, 40);
    if(!find_id.empty() && find_id.find('/') == string::npos) {      // no "/" in it, so it is a name and not an ID
        find_id = pick_member_by_name(find_id, false, true);
        if(find_id.empty()) {
            fin.close();
            fout.close();
            remove("copy.txt");                                      // nothing is changed
            return;
        }
    }

    bool found = false;
    Teacher t;
    while(fin >> t) {
        if(t.getId() == find_id) {
            found = true;

            if(ask_change_choice(t, 1, "DEPARTMENT", t.getDepartment()) == 1) {
                string new_addr;
                printf("\n\n\tOLD ADDRESS=> %s", t.getAddr().c_str());
                printf("\n\n\tNEW ADDRESS=> ");
                safe_input(new_addr, 30);
                t.setAddr(new_addr);
                anim_msg_on_demand("Address Is Now UPDATED!", 1200);
            }

            if(ask_change_choice(t, 2, "DEPARTMENT", t.getDepartment()) == 1) {
                string new_phone;
                printf("\n\n\tOLD PHONE NO.=> %s", t.getPhone().c_str());
                printf("\n\n\tNEW PHONE NO.=> ");
                safe_input(new_phone, 20);
                t.setPhone(new_phone);
                anim_msg_on_demand("Phone No. Is Now UPDATED!", 1200);
            }
        }
        fout << t;
    }
    bool read_whole_file = fin.eof();
    fin.close();
    fout.close();

    if(!read_whole_file) {
        remove("copy.txt");
        anim_msg_on_demand("TEACHER FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3200);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }

    if(found) {
        remove("teacher.txt");
        if(rename("copy.txt","teacher.txt") != 0) {
            anim_msg_on_demand("FILE RENAME AND COPY FAILED !", 3200);
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }
    } else {
        remove("copy.txt");
        anim_msg_on_demand("ID NOT FOUND IN OUR RECORD !", 2000);
    }

    anim_msg_on_demand("Taking You Back Now.....", 1200);
}

void m_4_teach_menu_3_add_teacher_det() {
    int i = Teacher::getTotal();

    {
        ofstream test("teacher.txt", ios::app);     // creates the file if it is not there yet
        if(!test) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }
    }
    anim_msg_on_demand("Storage is Getting ready......", 1200);

    ask_enter_to_proceed();
    while(true) {
        int continue_choice;
        do {
            clearScreen();
            Sleep(f_a);
            printf("*********************************************************************************************\n");
            printf("*                          |  HERE YOU CAN ADD TEACHERS DETAILS  |                          *\n");
            printf("*********************************************************************************************\n");

            printf("\n\n\n\n\n");
            printf("                   TO BEGIN => PRESS [1]         TO LEAVE => PRESS [0]                         ");
            printf("\n\n                                     =>");
            continue_choice = read_int();
            if(continue_choice == 0) {
                collect_count_of_data();
                return;
            }
        } while(continue_choice != 0 && continue_choice != 1);

        if(i >= Teacher::CAPACITY) {
            anim_msg_on_demand("Teachers Records Limit is Full....sorry !", 2500);
            break;
        }

        Teacher t;
        string text, letter;

        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*                    |  PLEASE FILL UP [EVERY] DETAILS CAREFULLY  |                         *\n");
        printf("*********************************************************************************************\n");
        printf("Guideline: YOU WILL BE ASKED TO VERIFY IF EVERY ENTRY OF YOURS IS 100%% CORRECT, AT THE END !\n");

        printf("\n                                    Step 1 of 2                                            \n");
        printf("\n %-30s | Enter Teacher Name: ","eg. Nirmal Pd. Subedi ");
        safe_input(text, 30);
        t.setName(text);
        printf("=============================================================================================");

        printf("\n\n");
        print_department_letters();
        letter = ask_faculty_letter("Enter Department", "eg.  \"A\"   if it\'s BIT ");
        printf("=============================================================================================");

        printf("\n %-30s | Enter Address: ","eg. Kawasoti-02,Nawalpur");
        safe_input(text, 30);
        t.setAddr(text);
        printf("=============================================================================================");

        printf("\n %-30s | Enter Gender: ","eg. \"M\"  for Male  [M/F/O]");
        safe_input(text, 8);
        t.setGender(text);
        printf("=============================================================================================");

        printf("\n %-30s | Enter Teacher Phone No.: ","eg.  +977-9847000000");
        safe_input(text, 20);
        t.setPhone(text);

        clearScreen();

        printf("*********************************************************************************************\n");
        printf("*                    |  PLEASE FILL UP [EVERY] DETAILS CAREFULLY  |                         *\n");
        printf("*********************************************************************************************\n");
        printf("Guideline: YOU WILL BE ASKED TO VERIFY IF EVERY ENTRY OF YOURS IS 100%% CORRECT, AT THE END ! \n");

        printf("\n                                    Step 2 of 2                                            \n");
        printf("=============================================================================================");
        printf("\n                           ****  DETAILS MUST BE IN [BS]  ****                              \n");

        int dob_year, dob_mth, dob_day;
        printf("\n %-30s | Birth Year: ","eg. 2040  Input 4-digits");
        dob_year = read_int();
        printf("=============================================================================================");

        printf("\n %-30s | Birth Month: ","eg.   05  Input 2-digits");
        dob_mth = read_int();
        printf("=============================================================================================");

        printf("\n %-30s | Birth Day: ","eg.   08  Input 2-digits");
        dob_day = read_int();
        printf("=============================================================================================");
        t.setDob(Date(dob_year, dob_mth, dob_day));

        t.setDepartment(Student::programFromLetter(letter));

        int verify;
        do {
            Sleep(f_a);
            printf("\n\n              Do you agree Every Data You Have Filled is 100%% Correct ?\n");
            Sleep(h_a);
            printf("\n                   IF YES => PRESS [1]         IF NO => PRESS [0]   ");
            printf("\n\n                                       =>");
            verify = read_int();
        } while(verify != 0 && verify != 1);

        if(verify == 0) {
            anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1500);
            continue;
        }

        t.generateId();
        if(!t.appendToFile()) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }

        i++;
        if(i >= Teacher::CAPACITY) {
            anim_msg_on_demand("Teacher Records Limit Has Reached !", 2500);
            break;
        }
        anim_msg_on_demand("Your part is Done !", 600);
        printf("\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t Teacher of: %s DEPARTMENT", t.getDepartment().c_str());
        printf("\n\n\t\t\t\t\t Name: \"%s\" ", t.getName().c_str());
        printf("\n\n\t\t\t\t\t Is successfully saved !");
        printf("\n\n\t\t\t\t\t Under, TEACHER ID: %s", t.getId().c_str());
        printf("\n\n\t\t\t\t\t Inside, File name: %s","teacher.txt");
        printf("\n\n\n\n\t\t\t\t\t PRESS [ENTER] TO CONTINUE.....");
        skip_line();
        clearScreen();
    }
}

void m_4_teach_menu_4_see_detail_n_print_id() {
    int row_no = 0;
    string teacher_id;
    int choice;
    int print_now;

    ifstream fin("teacher.txt");
    if(!fin) {
        anim_msg_on_demand("NO TEACHER IS ADDED YET !", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }
    anim_msg_on_demand("DATABASE IS GETTING READY FOR YOU......", 1200);
    ask_enter_to_proceed();
    printf("******************************************************************************************************************");
    printf("\n                                      **** INPUT GUIDELINES  ****                                                ");
    printf("\n================================================================================================================");
    printf("\n 1: YOU CAN SIMPLY [SELECT AND COPY] ANY ID NO. EG. =>KNA/T/001<= FROM [TEACHER LIST TABLE] AND PASTE HERE");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 2: INPUT DONOT ALLOW [Extra white spaces BEFORE OR AFTER] the ID NO. [YOU PASTE HERE] !");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 3: YES, [FALSE INPUT] to [go back to teacher menu] !");
    printf("\n----------------------------------------------------------------------------------------------------------------");
    printf("\n 4: NO ID AT HAND ? TYPE THE TEACHER\'S NAME ( a part of it is enough ) AND CHOOSE FROM THE LIST");
    printf("\n================================================================================================================");

    printf("\n\n %-25s | Enter teacher ID or NAME =>","eg.  =>KNA/T/001  ");
    safe_input(teacher_id, 40);
    printf("\n\n");
    if(!teacher_id.empty() && teacher_id.find('/') == string::npos) {      // no "/" in it, so it is a name and not an ID
        teacher_id = pick_member_by_name(teacher_id, false, true);
        if(teacher_id.empty()) {
            return;
        }
    }

    Teacher t;
    bool success = false;
    while(fin >> t) {
        row_no++;
        if(t.getId() == teacher_id) {
            success = true;
            break;
        }
    }
    fin.close();

    if(!success) {
        anim_msg_on_demand("ID NOT FOUND IN OUR RECORD", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }

    anim_msg_on_demand("\tLOADING DETAILS......", 1200);
    do {
        clearScreen();

        printf("****************************************************************************************************************\n");
        printf("*                                |  HERE IS YOUR TEACHER\'S DETAIL  |                                           *\n");
        printf("****************************************************************************************************************\n");

        printf("\n\n                                      ****  MAIN DETAILS  ****                                                ");
        printf("\n****************************************************************************************************************");
        printf("\n* %-11s  | %-30s|  %-10s  |  %-7s|  %-10s |","ID","NAME","DEPARTMENT","GENDER","BIRTH-DATE");
        printf("\n****************************************************************************************************************");
        printf("\n* %-11s  | %-30s|  %-10s  |%6s   |  %s |",
               t.getId().c_str(), t.getName().c_str(), t.getDepartment().c_str(),
               t.getGender().c_str(), t.getDob().toScreenText().c_str());
        printf("\n*--------------------------------------------------------------------------------------------------------------*");

        printf("\n\n                                   ****  ADDITIONAL DETAILS  ****                                           \n");
        printf("================================================================================================================");
        printf("\n Home Address: %-30s",t.getAddr().c_str());
        printf("\n================================================================================================================");
        printf("\n Phone No:     %-30s",t.getPhone().c_str());
        printf("\n================================================================================================================");

        {   // BOOKS HELD NOW (teachers pay no fine, so there is no fine section)
            int books_held, pending_fine;
            Book::holdingsOf(t.getId(), Date::today(), books_held, pending_fine);
            printf("\n\n                                   ****  BOOKS DETAILS  ****                                           \n");
            printf("================================================================================================================");
            printf("\n Books Held Now:  %d of %d  ( Teachers pay no fine and never renew )", books_held, t.maxBooks());
            printf("\n================================================================================================================");
        }

        printf("\n\nREMEMBER: THIS TEACHER IS IN [ROW NO. \"%03d\"]  OF THE [FULL TEACHERS TABLE] !",row_no);
        printf("\n\n\n");

        printf("\t\t\t\tPRESS [1] <=   TO PRINT TEACHER ID CARD");
        printf("\n\n\t\t\t\tPRESS [2] <=   TO SEE LIST OF BOOKS TAKEN");
        printf("\n\n\t\t\t\tPRESS [0] <=     TO GO BACK NOW");
        printf("\n\n\t\t\t\t    =>");

        choice = read_int();
        if(choice == 2) {
            show_holdings_screen(t);
        }

    } while((choice != 1) && (choice != 0));

    if(choice == 0) {
        anim_msg_on_demand("Going back Now......", 1200);
        return;
    }
    anim_msg_on_demand("Generating ID Card.....", 1200);

    do {
        clearScreen();
        print_teacher_id_card(t, false);

        printf("\n\t\t\t\t\tPRESS [1] <=   TO PRINT NOW");
        printf("\n\n\t\t\t\t\tPRESS [0] <=     TO CANCEL");
        printf("\n\n\t\t\t\t\t      =>");

        print_now = read_int();

    } while((print_now != 1) && (print_now != 0));

    if(print_now == 1) {
        anim_msg_on_demand("PLEASE CONNECT A PRINTER", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
    } else {
        anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1200);
        anim_msg_on_demand("Going back Now......", 1200);
    }
}

//// THE TEACHER ID CARD: full = the printing layout, not full = the small card of the issue / return screen
void print_teacher_id_card(const Teacher& t, bool small) {
    if(!small) {
        printf("================================================================================================================");
        printf("\n                                             \'PNG. LAYOUT OF THE ID CARD\'                                   ");
        printf("\n================================================================================================================");
        printf("\n\n");
    }
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
    if(!small) {
        printf("\t\t\t\t  || ++++++++   ----------------------------------  ||\n");
        printf("\t\t\t\t  || +  PU  +  | LUMBINI AADARSHA  DEGREE COLLEGE | ||\n");
        printf("\t\t\t\t  ||_+ LOGO +   ----------------------------------  ||\n");
        printf("\t\t\t\t  || ++++++++    Kawasoti-08, Nawalparasi(East)     ||\n");
        printf("\t\t\t\t  ||                 (AFFILATED TO PU/NEB)          ||\n");
        printf("\t\t\t\t  ||                                                ||\n");
    }
    printf("\t\t\t\t  ||               -------------------              ||\n");
    printf("\t\t\t\t  ||              |   IDENTITY CARD   |             ||\n");
    printf("\t\t\t\t  || ++++++++      -------------------              ||\n");
    printf("\t\t\t\t  || + scan +         +++++++++++++                 ||\n");
    printf("\t\t\t\t  || +  QR  +         +   FORMAL  +                 ||\n");
    printf("\t\t\t\t  || ++++++++         +  PP SIZE  +                 ||\n");
    printf("\t\t\t\t  ||                  +  PHOTO OF +                 ||\n");
    printf("\t\t\t\t  ||                  +  TEACHER  +                 ||\n");
    printf("\t\t\t\t  ||                  +++++++++++++                 ||\n");
    printf("\t\t\t\t  ||                 %-30s ||\n",t.getName().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  DEPARTMENT: %-11s                       ||\n",t.getDepartment().c_str());
    printf("\t\t\t\t  ||  ADDRESS:   %-30s     ||\n",t.getAddr().c_str());
    printf("\t\t\t\t  ||  PHONE:     %-20s               ||\n",t.getPhone().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  POST:       TEACHER                           ||\n");
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||            ID NO:  %-11s                 ||\n",t.getId().c_str());
    printf("\t\t\t\t  ||----------------- ------------------------------||\n");
    if(!small) {
        printf("\t\t\t\t  ||               / /       Phone: 078-540405      ||\n");
        printf("\t\t\t\t  ||              / /   lumbiniadarsha2@gmail.com   ||\n");
        printf("\t\t\t\t  ||             / /    www.lumbiniadarsha.edu.np   ||\n");
        printf("\t\t\t\t  ||            / /                                 ||\n");
    }
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
}

//===========================================================================================================
//                                   >>>>>>> B) BOOKS LIST MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>.>unlocked>BOOK  .....calls see/add/search BOOK                         --- handles BOOK MENU choice
//===========================================================================================================
void menu_2_book_list_menu() {
    int book_list_menu_choice;

    while(true) {                // ---- loop for the [SUB MENU] BOOK_LIST MENU section ----
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*  LADC COLLEGE |                  |  B) BOOKS LIST MENU  |                                 *\n");
        printf("* --------------                    ----------------------                                  *\n");
        printf("*                                                                                           *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *       SEE ALL BOOKS       *             *       RECENT ISSUES       *         *\n");
        printf("*           *    -------------------    *             *   ---------------------   *         *\n");
        printf("*           *     IN  LIST / TABLE      *             *       AND  RETURNS        *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [1]                                  PRESS [2]                   *\n");
        printf("*                                                                                           *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*           *       ADD A NEW BOOK      *             *       SEARCH  BOOKS       *         *\n");
        printf("*           *    -------------------    *             *   ---------------------   *         *\n");
        printf("*           *        IN THE LIST        *             *    AUTHOR / ID / NAME     *         *\n");
        printf("*             *  *  *  *  *  *  *  *  *                 *  *  *  *  *  *  *  *  *           *\n");
        printf("*                    PRESS [3]                                  PRESS [4]                   *\n");
        printf("*                                                                                           *\n");
        printf("*                                       IIIIIIIIIIIIIII                                     *\n");
        printf("*                                       II SUB  MENU II                                     *\n");
        printf("****************************************IIIIIIIIIIIIIII**************************************\n");
        printf("*  PRESS [9] TO REFRESH                                                                     *");
        printf("\n                                PRESS [0] TO OPEN MAIN-MENU                                  ");

        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        if(!try_read_int(book_list_menu_choice)) {                         // handling input choice != INTEGERS
            printf("\n\t\t\t\"Your Input is invalid ! Try PRESSING 1,2,3,4,9 or 0\"\n");
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
            continue;
        }

        switch(book_list_menu_choice) {          // ---- from Book List Menu to Book List's sub menu ----
        case 1:
            m_2_book_menu_1_see_book_list();
            break;
        case 2:
        	m_2_book_menu_2_recent_activity();
            break;
        case 3:
        	m_2_book_menu_3_add_a_book();
            break;
        case 4:
        	m_2_book_menu_4_search_a_book();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if chagesa are there
            break;
        case 0:
            return;    // ---- Back to the unlocked MAIN MENU PAGE ----
        default:
            printf("\n\t\t\t\"Choice [%d] is not available ! Try PRESSing 1,2,3,4,9 or 0\"\n",book_list_menu_choice);
            printf("\n\t\t\t\t****Press [ENTER] to RETRY****");
            skip_line();
        }
    }
}

/////////////////////////////////////////////////////////
//menu choice 2 i.e. menu_2_book_list_menu WITH 3 CHOICES

//// RETURNS THE NUMBER THE NEXT NEW BOOK WILL GET (was generate_unique_bk_no in the C version)
int generate_unique_bk_no() {
    int row_count, last_book_no;
    if(!Book::tableInfo(row_count, last_book_no)) {        // bk_table.txt is missing
        anim_msg_on_demand( "PROGRAM IS RUNNING WITHOUT THE DATABASE ! Can't proceed...", 2000);   // DATABASE COULD NOT LOAD
        anim_msg_on_demand("PLEASE CORRECT FILE FROM THE BACK END !", 2500);
        anim_msg_on_demand("PROGRAM IS TERMINTING AFTER THIS MESSAGE !", 4000);
        exit(1);
    }
    if(last_book_no > row_count) {   ///message system if some reoves row from the data file
        clearScreen();
        printf("\n\n\n\n\n\n\n\n\n");
        printf("\t\tWarning:\'%d\' Book\'s Data is missing in the Data File !",last_book_no-row_count);
        anim_msg_on_demand("PLEASE CORRECT FILE FROM THE BACK END !", 2500);
        anim_msg_on_demand("PROGRAM IS TERMINTING AFTER THIS MESSAGE !", 4000);
        exit(1);
    }
    return row_count + 1;
}

//// SEE ALL BOOKS - one full table, can be seen again and again
//// READS EVERY ROW OF bk_table.txt. whole_file_read = false when a broken row stopped the reading early.
vector<Book> load_all_books(bool& whole_file_read) {
    vector<Book> all;
    ifstream fin("bk_table.txt");
    Book b;
    while(fin >> b) {
        all.push_back(b);
    }
    whole_file_read = fin.eof();
    return all;
}

//// ONE TABLE OF BOOKS (used by every list and search result of the books menu)
void show_book_table(const vector<Book>& books, const string& title) {
    clearScreen();
    printf("*******************************************************************************************************************\n");
    printf("*%-113s*\n", centered(title, 113).c_str());
    printf("*******************************************************************************************************************\n");
    printf("\n\n");

    printf("\n\n*******************************************************************************************************************");
    printf("\n* ROW | %-10s| %-30s| %-30s| %-6s |  %-7s | %-9s *","UNIQUE ID","TITLE","AUTHOR","SHELF","COPIES","AVAILABLE");  //ROW no is not from file
    printf("\n*******************************************************************************************************************");
    for(size_t i = 0; i < books.size(); i++) {
        const Book& b = books[i];
        const int free_now = Book::availableOf(b.getUniqueNo());       // copies on the shelf now (read from the copies file of the book)
        char free_text[12];
        if(free_now < 0) {
            sprintf(free_text, "?");
        } else {
            sprintf(free_text, "%d", free_now);
        }
        printf("\n* %03d |    %5d  | %-30s| %-30s| %-6s |   %-5d  | %-9s *",
               static_cast<int>(i) + 1, b.getUniqueNo(), b.getTitle().c_str(), b.getAuthor().c_str(), b.getShelf().c_str(), b.getCopies(), free_text);
        printf("\n*-----------------------------------------------------------------------------------------------------------------*");
    }
    printf("\n* ROW | %-10s| %-30s| %-30s| %-6s |  %-7s | %-9s *","UNIQUE ID","TITLE","AUTHOR","SHELF","COPIES","AVAILABLE");
    printf("\n*******************************************************************************************************************");
}

//// THE BOOKS OF ONE FACULTY (shelf), faculty "" = ALL OF THEM
void show_books_of(const string& faculty) {
    bool whole_file_read = true;
    const vector<Book> all = load_all_books(whole_file_read);
    vector<Book> shown;
    for(size_t i = 0; i < all.size(); i++) {
        if(faculty.empty() || all[i].getShelf() == faculty) {
            shown.push_back(all[i]);
        }
    }
    show_book_table(shown, faculty.empty() ? "Details of Books of ALL Faculty" : "Details of Books of Faculty " + faculty);
    if(!whole_file_read) {                 // WILL CHECK IF ANY FILE ROW HAS INAPPROPRIATE AMT OF DATA
        printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", static_cast<int>(all.size()) + 1);
    }
    if(shown.empty()) {
        printf("\n\n\n                            ------THERE IS NO BOOKS TO SHOW ! ------                                  ");
    } else {
        printf("\n\n   BOOKS SHOWN: %03d", static_cast<int>(shown.size()));
    }
    Sleep(f_a);
    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();
}

void m_2_book_menu_1_see_book_list() {
    int choice;
    {
        ifstream test("bk_table.txt");
        if(!test) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
            return;
        }
    }
    anim_msg_on_demand( "DATABASE IS GETTING READY FOR YOU......", 1200);  // DATABASE IS LOADING
    ask_enter_to_proceed(); // has its own pre-system cls in function, ask enter to start

    while(true) {
        do {
            clearScreen();
            printf("**************************************************************************************************************\n");
            printf("*                         |  HERE YOU CAN SEE DETAILS OF \'%03d\' BOOKS  |                                    \n",Book::getTotal());
            printf("**************************************************************************************************************\n");
            printf("* YOU CAN ALWAYS PRESS [9] WHILE IN SUB MENU TO REFRESH COUNT !                                              *\n");
            printf("\n   NOTE: \"Finding Books written by a Specific author for a Faculty\" is available inside");
            printf("\n         \"SEARCH BOOKS\" ( option [3] of the BOOKS LIST menu ).");
            printf("\n\n\n\t\t\t\tPRESS [1] <=   TO SEE BOOKS OF ALL FACULTY");
            printf("\n\n\t\t\t\tPRESS [2] <=   TO SEE BOOKS OF A FACULTY");
            printf("\n\n\t\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t\t            =>");
            choice = read_int();      // -1 when the input is not a number, so the loop repeats
        } while((choice < 0) || (choice > 2));

        if(choice == 0) {
            anim_msg_on_demand( "Loading Books List Menu Now.....", 1200);   // Loading Students Menu Now...
            return;
        }
        if(choice == 1) {
            show_books_of("");
        } else {
            const string faculty = ask_faculty("SEE BOOKS OF A FACULTY");
            if(!faculty.empty()) {
                show_books_of(faculty);
            }
        }
    }
}

//// KEEPS ONE LINE IN history.txt (issue / return / renew). The book is already saved, so a failure here only warns.
void keep_activity(const char* action, const Person& member, int book_no, int copy_no, int fine) {
    if(!Activity::now(action, member.getId(), book_no, copy_no, fine).appendToFile()) {
        anim_msg_on_demand("HISTORY LINE COULD NOT BE SAVED IN history.txt !", 2500);
    }
}

//// BOOK MENU [4]: THE NEWEST ISSUES / RETURNS / RENEWALS (at most 5000 lines), SORTED THE WAY THE LIBRARIAN ASKS
//// One screen line = the log row + the words found from the other files (member name, book title, faculty = shelf of the book).
struct ActivityLine {
    Activity    row;
    std::string memberName;
    std::string title;
    std::string faculty;
    int         seq;                  // 0 = the newest row; keeps equal rows in the "newest first" order after sorting
};

void m_2_book_menu_2_recent_activity() {
    // ---- the PERIOD is chosen first (from which month to which month the history is opened), then the way of sorting ----
    // a month is kept as one number:  year * 12 + month   (so October 2025 comes after September 2025 and before January 2026)
    const char* month_names[12] = { "JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE", "JULY",
                                    "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER" };
    const int this_year  = Date::today().getYear();
    const int first_year = 2020;                                  // the college records start after this year
    int from_key = 0;                     // 0 = from the first record
    int to_key   = 999999;                // 999999 = up to today
    string period_text = "ALL RECORDS (FROM THE FIRST ONE UP TO TODAY)";
    bool period_chosen = false;
    while(!period_chosen) {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*                 |  RECENT ISSUES AND RETURNS : WHICH MONTHS TO OPEN ?  |                  *\n");
        printf("*********************************************************************************************\n");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [1]  ALL RECORDS         : from the first record up to today");
        printf("* %-89s *\n", "   [2]  FROM A MONTH ONWARD : from a month and year you type up to today");
        printf("* %-89s *\n", "   [3]  BETWEEN TWO MONTHS  : from a month and year up to the END of another month");
        printf("* %-89s *\n", "                              (e.g. from 8 / 2025 to 10 / 2026)");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [0]  GO BACK");
        printf("*********************************************************************************************");
        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        const int period_pick = read_int();
        if(period_pick == 0) {
            anim_msg_on_demand("Loading Books List Menu Now.....", 1200);
            return;
        }
        if(period_pick == 1) {
            period_chosen = true;
        } else if(period_pick == 2 || period_pick == 3) {
            int m1 = -1, y1 = -1, m2 = -1, y2 = -1;
            printf("\n   FROM  MONTH (1 to 12)     => ");
            m1 = read_int();
            if(m1 < 1 || m1 > 12) {
                anim_msg_on_demand("MONTH MUST BE A NUMBER FROM 1 TO 12 !", 1800);
                continue;
            }
            printf("   FROM  YEAR  (e.g. 2025)   => ");
            y1 = read_int();
            if(y1 < first_year || y1 > this_year) {
                printf("\n   YEAR MUST BE FROM %d TO %d !\n", first_year, this_year);
                anim_msg_on_demand("PLEASE TRY AGAIN", 1800);
                continue;
            }
            if(period_pick == 3) {
                printf("\n   UP TO MONTH (1 to 12)     => ");
                m2 = read_int();
                if(m2 < 1 || m2 > 12) {
                    anim_msg_on_demand("MONTH MUST BE A NUMBER FROM 1 TO 12 !", 1800);
                    continue;
                }
                printf("   UP TO YEAR  (e.g. 2026)   => ");
                y2 = read_int();
                if(y2 < first_year || y2 > this_year) {
                    printf("\n   YEAR MUST BE FROM %d TO %d !\n", first_year, this_year);
                    anim_msg_on_demand("PLEASE TRY AGAIN", 1800);
                    continue;
                }
                if(y2 * 12 + m2 < y1 * 12 + m1) {
                    anim_msg_on_demand("THE LAST MONTH CANNOT BE BEFORE THE FIRST MONTH !", 2200);
                    continue;
                }
            }
            from_key = y1 * 12 + m1;
            const string from_text = string(month_names[m1 - 1]) + " " + batch_text(y1);
            if(period_pick == 2) {
                to_key = 999999;
                period_text = "FROM THE START OF " + from_text + " ONWARD, UP TO TODAY";
            } else {
                to_key = y2 * 12 + m2;
                const string to_text = string(month_names[m2 - 1]) + " " + batch_text(y2);
                if(from_key == to_key) {
                    period_text = "THE WHOLE MONTH OF " + from_text;
                } else {
                    period_text = "FROM THE START OF " + from_text + " TO THE END OF " + to_text;
                }
            }
            period_chosen = true;
        }
    }

    // ---- the way of showing is chosen BEFORE the table opens, so the first screen is already the one that is needed ----
    int sort_choice = -1;
    while(sort_choice < 0) {
        clearScreen();
        printf("*********************************************************************************************\n");
        printf("*                  |  RECENT ISSUES AND RETURNS : HOW TO SHOW THE LIST ?  |                 *\n");
        printf("*********************************************************************************************\n");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [1]  NEWEST FIRST       : what happened lately (the usual choice)");
        printf("* %-89s *\n", "   [2]  BY FACULTY         : the shelf of the book, to see the use of each faculty");
        printf("* %-89s *\n", "   [3]  BY BOOK ID         : to follow the history of one book");
        printf("* %-89s *\n", "   [4]  BY MEMBER ID       : to follow the history of one student or teacher");
        printf("* %-89s *\n", "");
        printf("* %-89s *\n", "   [0]  GO BACK");
        printf("*********************************************************************************************");
        printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
        const int first_pick = read_int();
        if(first_pick == 0) {
            anim_msg_on_demand("Loading Books List Menu Now.....", 1200);
            return;
        }
        if(first_pick >= 1 && first_pick <= 4) {
            sort_choice = first_pick;
        }
    }

    anim_msg_on_demand( "DATABASE IS GETTING READY FOR YOU......", 1200);

    // ---- the log + the words that are not stored in it ----
    const vector<Activity> rows = Activity::loadNewest();           // oldest first
    map<string, string> names;                                      // member id -> name
    {
        ifstream sin("student.txt");
        Student s;
        while(sin >> s) {
            names[s.getId()] = s.getName();
        }
        ifstream tin("teacher.txt");
        Teacher t;
        while(tin >> t) {
            names[t.getId()] = t.getName();
        }
    }
    map<int, Book> books;                                           // book no -> book
    {
        ifstream bin("bk_table.txt");
        Book b;
        while(bin >> b) {
            books[b.getUniqueNo()] = b;
        }
    }

    vector<ActivityLine> lines;
    for(size_t i = rows.size(); i > 0; i--) {                       // the newest row comes first
        const int month_key = rows[i - 1].getDate().getYear() * 12 + rows[i - 1].getDate().getMth();
        if(month_key < from_key || month_key > to_key) {
            continue;                                               // outside the chosen months
        }
        ActivityLine l;
        l.row = rows[i - 1];
        l.seq = static_cast<int>(rows.size() - i);
        const map<string, string>::const_iterator nm = names.find(l.row.getMemberId());
        l.memberName = (nm == names.end()) ? "(not in list)" : nm->second;
        const map<int, Book>::const_iterator bk = books.find(l.row.getBookNo());
        l.title   = (bk == books.end()) ? "(not in list)" : bk->second.getTitle();
        l.faculty = (bk == books.end()) ? "?" : bk->second.getShelf();
        lines.push_back(l);
    }

    while(true) {
        // std::sort with a LAMBDA: the small function in [] tells sort when line "a" must stand before line "b"
        if(sort_choice == 1) {
            sort(lines.begin(), lines.end(), [](const ActivityLine& a, const ActivityLine& b) {
                return a.seq < b.seq;
            });
        } else if(sort_choice == 2) {
            sort(lines.begin(), lines.end(), [](const ActivityLine& a, const ActivityLine& b) {
                if(a.faculty != b.faculty) {
                    return a.faculty < b.faculty;
                }
                return a.seq < b.seq;
            });
        } else if(sort_choice == 3) {
            sort(lines.begin(), lines.end(), [](const ActivityLine& a, const ActivityLine& b) {
                if(a.row.getBookNo() != b.row.getBookNo()) {
                    return a.row.getBookNo() < b.row.getBookNo();
                }
                return a.seq < b.seq;
            });
        } else {                                                    // 4 : member ID (an ID is never repeated, a name can be), the same member's newest row first
            sort(lines.begin(), lines.end(), [](const ActivityLine& a, const ActivityLine& b) {
                if(a.row.getMemberId() != b.row.getMemberId()) {
                    return a.row.getMemberId() < b.row.getMemberId();
                }
                return a.seq < b.seq;
            });
        }

        clearScreen();
        const char* star = "************************************************************************************************************************************";
        printf("%s\n", star);
        printf("*  RECENT ISSUES AND RETURNS   |  SHOWING %05d OF THE NEWEST %d  |  SORTED: %-30s%21s*", static_cast<int>(lines.size()), Activity::MAX_SHOWN,
               sort_choice == 1 ? "NEWEST FIRST" : (sort_choice == 2 ? "BY FACULTY (SHELF OF THE BOOK)" : (sort_choice == 3 ? "BY BOOK ID" : "BY MEMBER ID")), "");
        printf("\n*  PERIOD: %-120s*", period_text.c_str());
        printf("\n%s\n", star);
        const char* head_fmt = "* %-5s | %-16s | %-6s | %-11s | %-18s | %-7s | %-22s | %-4s | %-7s | %-5s *\n";
        printf(head_fmt, "NO","DATE AND TIME","ACTION","MEMBER ID","MEMBER NAME","BOOK ID","BOOK TITLE","COPY","FACULTY","FINE");
        printf("%s", star);
        if(lines.empty()) {
            printf("\n*%-130s*", (from_key == 0 && to_key == 999999) ? "                                      NOTHING IS ISSUED OR RETURNED YET" : "                                  NOTHING IS ISSUED OR RETURNED IN THIS PERIOD");
        }
        for(size_t i = 0; i < lines.size(); i++) {
            const ActivityLine& l = lines[i];
            printf("\n* %-5d | %-16s | %-6s | %-11s | %-18.18s | %-7d | %-22.22s | %-4d | %-7.7s | %-5d *",
                   static_cast<int>(i) + 1, l.row.whenText().c_str(), l.row.getAction().c_str(), l.row.getMemberId().c_str(),
                   l.memberName.c_str(), l.row.getBookNo(), l.title.c_str(), l.row.getCopyNo(), l.faculty.c_str(), l.row.getFine());
        }
        printf("\n%s\n", star);                                     // the column names again at the bottom of a long list
        printf(head_fmt, "NO","DATE AND TIME","ACTION","MEMBER ID","MEMBER NAME","BOOK ID","BOOK TITLE","COPY","FACULTY","FINE");
        printf("%s\n", star);

        printf("\n\t\t\tSORT:  [1] NEWEST FIRST    [2] BY FACULTY    [3] BY BOOK ID    [4] BY MEMBER ID    [0] GO BACK");
        printf("\n\n\t\t\t=> ");
        const int pick = read_int();      // -1 when the input is not a number, the screen is simply drawn again
        if(pick == 0) {
            anim_msg_on_demand("Loading Books List Menu Now.....", 1200);
            return;
        }
        if(pick >= 1 && pick <= 4) {
            sort_choice = pick;
        }
    }
}

//// ADD A NEW BOOK (and its file with one row for every copy)
void m_2_book_menu_3_add_a_book() {
    int uniqueness_verify, verify;
    string text;

    {   // only checks that the table file can be opened for adding (it is created if it does not exist)
        ofstream test("bk_table.txt", ios::app);
        if(!test) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand( "Taking You Back Now.....", 1500);   // Loading Students Menu Now...
            return;
        }
    }
    Book::countFromFile();
    if(Book::isFull()) {                       // the C version let one book too many in
        anim_msg_on_demand("Books Records Limit is Full....sorry !", 2500);
        return;
    }
    anim_msg_on_demand( "Storage is Getting ready......", 1200);  // DATABASE IS LOADING

    ask_enter_to_proceed();
    Book b;
    while(true) {
        do {
            clearScreen();
            Sleep(f_a);
            printf("*********************************************************************************************\n");
            printf("*                              |  HERE YOU CAN ADD NEW BOOKS  |                             *\n");
            printf("*********************************************************************************************\n");
            printf("\n\n\t\tPRESS [1] <=   ADD A BOOK NEW & UNIQUE TO THE COLLECTION");
            printf("\n\n\t\tPRESS [0] <=   GO BACK FOR NOW !");
            printf("\n\n\t\t               =>");
            uniqueness_verify = read_int();
        } while((uniqueness_verify != 0) && (uniqueness_verify != 1));

        if(uniqueness_verify == 0) {
            anim_msg_on_demand("Going back Now......", 1200);
            return;
        }

        clearScreen();
        ask_enter_to_proceed();
        printf("*********************************************************************************************\n");
        printf("*                    |  PLEASE FILL UP [EVERY] DETAILS CAREFULLY  |                         *\n");
        printf("*********************************************************************************************\n");
        printf("Guideline: YOU WILL BE ASKED TO VERIFY IF EVERY ENTRY OF YOURS IS 100%% CORRECT, AT THE END !\n");
        
        
        printf("\n==================================== Step 1 of 1 ============================================\n");
        printf("\n %-30s | Enter Book Title: ","eg.  Programming In C");								//  2nd value
        safe_input(text, 32);   				 //SAFE INPUT FUNC IS USED FOR GETLINE
        b.setTitle(text);
        printf("=============================================================================================");

        printf("\n %-30s | Enter Author Name: ","eg.  Ram Babu Shrestha");		 						//  3rd value
        safe_input(text, 32);
        b.setAuthor(text);
        printf("=============================================================================================");

        printf("\n\n\n   YOU MAY INPUT: A if BIT || B if BBS || C if BBA || D if +2 Science || E if +2 HM       ");
        printf("\n=============================================================================================");
        b.setShelf(ask_faculty_letter("Enter Shelf Name", "eg.  \"A\"    for BIT "));
        printf("=============================================================================================");

        int copies;
        do {
            printf("\n %-30s | Enter Copies Quantity: ","eg. \"12\"  for 12 nos.[max 99] ");			//  6th value
            copies = read_int();
            printf("\n=============================================================================================");
            if(copies < 1 || copies > Book::MAX_COPIES) {   // the C version accepted 0 and negative copies
                printf("\n\n   Copies must be a number from 1 to %d ! Try again.\n", Book::MAX_COPIES);
            }
        } while(copies < 1 || copies > Book::MAX_COPIES);
        b.setCopies(copies);                   //controlling overflow of data as max limit is 99 for copies

        do {
            Sleep(f_a);
            printf("\n\n           Do you agree Every Data You Have Filled is 100%% Correct ?\n");
            printf("\n                   IF YES => PRESS [1]         IF NO => PRESS [0]   ");
            printf("\n\n                                       =>");
            verify = read_int();
        } while(verify != 0 && verify != 1);

        if(verify == 0) {
            anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1200);
            anim_msg_on_demand("Going Back to Options..... ", 1200);
            continue;                          // back to the first question (was goto REFILL_ALL_DATA)
        }
        break;
    }

    // >>>> A => BIT || B => BBS || C => BBA || D => +2 SCI || E => +2 HM  <<<<
    b.setShelf(Book::shelfFromLetter(b.getShelf()));
    b.setUniqueNo(generate_unique_bk_no());   // JUST SAYING WILL RUN if every data filling is well done

    //saving to the file
    if(!b.appendToTable()) {
        anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);
        anim_msg_on_demand( "Taking You Back Now.....", 1500);
        return;
    }

    //making unique file name and start the file, one default row for every copy
    string new_book_filename = Book::copiesFileName(b.getUniqueNo());
    if(!b.createCopiesFile()) {
        anim_msg_on_demand( "New Book File could not begin... !", 2000);   // DATABASE COULD NOT LOAD
        anim_msg_on_demand( "Taking You Back Now.....", 1500);
        return;
    }

    if(Book::getTotal() + 1 >= Book::CAPACITY) {
        anim_msg_on_demand("Books Records Limit Has Reached !", 2500);
    } else {
        anim_msg_on_demand("\tYour part is Done !", 1000);
    }
    clearScreen();
    printf("\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t Total Copies: [%d] of Book ",b.getCopies());
    printf("\n\n\t\t\t\t\t Name: \"%s\" ",b.getTitle().c_str());
    printf("\n\n\t\t\t\t\t Is successfully saved !");
    printf("\n\n\t\t\t\t\t Under, Unique id: [%d]",b.getUniqueNo());
    printf("\n\n\t\t\t\t\t Inside, File name: %s",new_book_filename.c_str());
    printf("\n\n\n\n\t\t\t\t\t PRESS [ENTER] TO CONTINUE.....");
    skip_line();
    clearScreen();
    collect_count_of_data();    //TO scan data if chagesa are there
}

//// SEARCH A BOOK BY UNIQUE ID AND SEE ALL ITS COPIES
//// DOES THE TEXT HAVE EVERY WORD OF THE QUERY IN IT ? (any letter case, any place:  "physics" is found in "Principle Physics" and "Physics Vol 2")
bool contains_all_words(const string& text, const string& query) {
    const string big = to_upper(text);
    istringstream words(to_upper(query));
    string word;
    bool any_word = false;
    while(words >> word) {
        any_word = true;
        if(big.find(word) == string::npos) {
            return false;
        }
    }
    return any_word;
}

//// SEARCH [1]: THE BOOKS OF ONE AUTHOR IN ONE FACULTY
void search_books_by_author_for_faculty() {
    const string faculty = ask_faculty("FIND BOOKS WRITTEN BY AN AUTHOR FOR A FACULTY");
    if(faculty.empty()) {
        return;
    }
    string author;
    clearScreen();
    printf("\n\n\n\t\t\tFACULTY: %s", faculty.c_str());
    printf("\n\n\t\t\tEnter the AUTHOR\'S NAME (a part of it is enough, eg. Sunita) ( [0] TO GO BACK ) =>");
    safe_input(author, 30);
    if(author == "0" || to_upper(author).find_first_not_of(" ") == string::npos) {
        return;
    }

    bool whole_file_read = true;
    const vector<Book> all = load_all_books(whole_file_read);
    vector<Book> found;
    for(size_t i = 0; i < all.size(); i++) {
        if(all[i].getShelf() == faculty && contains_all_words(all[i].getAuthor(), author)) {
            found.push_back(all[i]);
        }
    }
    show_book_table(found, "Books of author \'" + author + "\' for Faculty " + faculty);
    if(found.empty()) {
        printf("\n\n\n                       ------NO BOOK OF THIS AUTHOR IS FOUND FOR THIS FACULTY ! ------");
    } else {
        printf("\n\n   BOOKS FOUND: %03d", static_cast<int>(found.size()));
    }
    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();
}

//// SEARCH [3]: BOOKS BY A WORD OF THE TITLE
void search_books_by_name() {
    string word;
    clearScreen();
    printf("\n\n\n\t\t\tSEARCH BOOKS BY NAME");
    printf("\n\n\t\t\tA WORD IS ENOUGH: \"physics\" SHOWS \"Principle Physics\" AND \"Physics Vol 2\" TOGETHER.");
    printf("\n\n\t\t\tEnter the BOOK NAME OR A WORD OF IT ( [0] TO GO BACK ) =>");
    safe_input(word, 30);
    if(word == "0" || to_upper(word).find_first_not_of(" ") == string::npos) {
        return;
    }

    bool whole_file_read = true;
    const vector<Book> all = load_all_books(whole_file_read);
    vector<Book> found;
    for(size_t i = 0; i < all.size(); i++) {
        if(contains_all_words(all[i].getTitle(), word)) {
            found.push_back(all[i]);
        }
    }
    show_book_table(found, "Books with \'" + word + "\' in the name");
    if(found.empty()) {
        printf("\n\n\n                       ------NO BOOK WITH THIS NAME IS FOUND ! ------");
    } else {
        printf("\n\n   BOOKS FOUND: %03d      ( their copies: SEARCH BY UNIQUE ID )", static_cast<int>(found.size()));
    }
    printf("\n\nPRESS [ENTER] TO CONTINUE.....");
    skip_line();
}

//// SEARCH [2]: ONE BOOK BY ITS UNIQUE ID, WITH ALL ITS COPIES. After the result [ENTER] brings back the ID question, [0] goes back.
void search_book_by_id() {
    while(true) {
        int unique_id;
        clearScreen();
        printf("***********************************************************************************************************");
        printf("\n                                      **** INPUT GUIDELINES  ****                                          ");
        printf("\n===========================================================================================================");
        printf("\n 1: SEE FOR THE BOOK\'S UNIQUE NO. EG. => 1 <= IN [BOOKS LIST TABLE] (OR FIND IT WITH [SEARCH BY NAME])");
        printf("\n-----------------------------------------------------------------------------------------------------------");
        printf("\n 2: AFTER THE RESULT, [ENTER] BRINGS YOU BACK HERE TO TRY ANOTHER ID");
        printf("\n-----------------------------------------------------------------------------------------------------------");
        printf("\n 3: PRESS [0] TO GO BACK TO THE SEARCH MENU");
        printf("\n===========================================================================================================");
        printf("\n\n\n\tBOOKS AVAILABLE TO SEARCH:  FROM [1] TO [%d] !",Book::getTotal());

        printf("\n\n\tEnter BOOK\'S UNIQUE ID ( eg. 1 ) ( [0] TO GO BACK ) =>"); // ID entered by user is saved temporarily
        unique_id = read_int();            // -1 when the input is not a number
        if(unique_id == 0) {
            return;
        }
        if((unique_id < 1 ) || (unique_id > Book::CAPACITY)) {
            anim_msg_on_demand("THIS IS NOT A VALID BOOK ID ! TRY AGAIN", 1500);
            continue;
        }

        Book copiesOfBook;                     // only used to read the copies file of this id
        copiesOfBook.setUniqueNo(unique_id);
        Book::LoadResult loaded = copiesOfBook.loadCopies();
        if(loaded == Book::LOAD_NO_FILE) {
            anim_msg_on_demand( "THIS BOOK IS NOT IN FILES !", 2000);   // DATABASE COULD NOT LOAD
            continue;
        }

        //to collect the title, author ... form main book file bk_table here
        Book row;
        Book::TableResult found = Book::find(unique_id, row);
        if(found == Book::NO_FILE) {
            anim_msg_on_demand( "LOADING BOOKS TABLE FILED", 2000);   // DATABASE COULD NOT LOAD
            return;
        }
        if(found == Book::NOT_FOUND) {
            anim_msg_on_demand("ID NOT MATCHED With Anyone !", 2000);  // ID not matched
            continue;
        }

        clearScreen();
        const vector<Copy>& list = copiesOfBook.getCopyList();
        const Date today = Date::today();
        int row_no = static_cast<int>(list.size());
        print_book_header(row);

        for(size_t i = 0; i < list.size(); i++) {
            print_copy_row(list[i], today);
        }
        print_copy_columns();
        if(loaded == Book::LOAD_BROKEN_ROW) {                       // WILL CHECK IF ANY FILE ROW HAS INAPPROPRIATE AMT OF DATA
            printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", row_no + 1);
        }
        Sleep(s_a);
        printf("\n\n\nTOTAL COPIES LIVE COUNT => %03d",row_no);
        printf("\n--------------------------------");
        Sleep(s_a);
        printf("\nTOTAL AVAILABLE COPIES  => %03d",copiesOfBook.availableCount());
        printf("\n--------------------------------");
        Sleep(s_a);
        printf("\n\nPRESS [ENTER] TO TRY ANOTHER BOOK ID.....");
        skip_line();
    }
}

void m_2_book_menu_4_search_a_book() {
    int choice;
    while(true) {
        do {
            clearScreen();
            printf("*********************************************************************************************\n");
            printf("*                                      SEARCH BOOKS                                         *\n");
            printf("*********************************************************************************************\n");
            printf("\n\n\t\t\tPRESS [1] <=   TO FIND BOOKS WRITTEN BY AN AUTHOR FOR A FACULTY");
            printf("\n\n\t\t\tPRESS [2] <=   TO SEARCH A BOOK BY UNIQUE ID");
            printf("\n\n\t\t\tPRESS [3] <=   TO SEARCH BOOKS BY NAME ( a word of the title is enough )");
            printf("\n\n\t\t\tPRESS [0] <=   TO GO BACK");
            printf("\n\n\t\t\t            =>");
            choice = read_int();      // -1 when the input is not a number, so the loop repeats
        } while((choice < 0) || (choice > 3));

        if(choice == 0) {
            anim_msg_on_demand("Loading Books List Menu Now.....", 1200);
            return;
        }
        if(choice == 1) {
            search_books_by_author_for_faculty();
        } else if(choice == 2) {
            search_book_by_id();
        } else {
            search_books_by_name();
        }
    }
}

//===========================================================================================================
//                                >>>>>>> C) ISSUE AND RETURNS MENU <<<<<<
//-----------------------------------------------------------------------------------------------------------
//Addr: ..>.>.>unlocked>ISU/RETU   ......calls Search Members by ID              --- handles BOOKS issue/return
//===========================================================================================================
void menu_3_issue_return_menu() {
    int issue_return_menu_choice;

    while(true) {                       // ---- loop for the [SUB MENU] ISSUE_RETURN MENU selection ----
        do {
            clearScreen();
            printf("*********************************************************************************************\n");
            printf("*  LADC COLLEGE |               |  C) ISSUE AND RETURNS MENU  |                             *\n");
            printf("* --------------                 -----------------------------                              *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*             *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *           *\n");
            printf("*           *     YOU WILL BE ASKED TO ENTER THE STUDENTS ID ON THE NEXT STEP     *         *\n");
            printf("*           *    -------------------------------------------------------------    *         *\n");
            printf("*             *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *  *           *\n");
            printf("*                                                                                           *\n");
            printf("*                                          PRESS [1]                                        *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                                                                           *\n");
            printf("*                                       IIIIIIIIIIIIIII                                     *\n");
            printf("*                                       II SUB  MENU II                                     *\n");
            printf("****************************************IIIIIIIIIIIIIII**************************************\n");
            printf("*  PRESS [9] TO REFRESH                                                                     *");
            printf("\n                                 PRESS [0] TO OPEN MAIN-MENU                                  ");
            
            printf("\n\nPRESS [ENTER] AFTER YOUR CHOICE [no.] => ");
            issue_return_menu_choice = read_int();      // -1 when the input is not a number

        } while(issue_return_menu_choice != 0 && issue_return_menu_choice != 1 && issue_return_menu_choice != 9);

        switch(issue_return_menu_choice) {          // ---- to get in or out of this menu ----
        case 1:
            m_3_issue_return_1_search_mem_by_id();
            break;
        case 9:
            collect_count_of_data();    //TO scan data if chagesa are there
            break;
        case 0:
            return;    // ---- Back to the unlocked MAIN MENU PAGE ----
        }
    }
}

/////////////////////////////////////////////////////////
//menu choice 3 i.e. menu_3_issue_return_menu WITH 1 CHOICES

//// THE TABLE OF BOOKS A MEMBER HOLDS NOW + HOW MANY MORE THE MEMBER CAN TAKE
//// (used by the issue/return screen, "see a student" and "see a teacher")
void print_holdings_table(const Person& member, const Date& today) {
    const vector<Holding> held = Book::listHeldBy(member.getId(), today);
    const bool has_fine = Fine::appliesTo(member.getId());       // teachers have no due date and no fine
    const char* line = "**********************************************************************************************************************************";
    int total_fine = 0;

    printf("%s", line);
    printf("\n* %-3s | %-30s | %-30s | %-7s | %-7s | %-10s | %-10s | %-8s *","NO","BOOK TITLE","AUTHOR","BOOK ID","COPY NO","DATE TAKEN","DUE DATE","FINE (Rs)");
    printf("\n%s", line);
    if(held.empty()) {
        printf("\n*%-128s*","                                              NO BOOK IS HELD NOW");
    }
    for(size_t i = 0; i < held.size(); i++) {
        const Holding& h = held[i];
        const string due = has_fine ? Fine::dueDate(h.issuedOn).toScreenText() : "N/A";
        printf("\n* %-3d | %-30s | %-30s | %-7d | %-7d | %-10s | %-10s | %-9d *",
               static_cast<int>(i) + 1, h.title.c_str(), h.author.c_str(), h.bookNo, h.copyNo,
               h.issuedOn.toScreenText().c_str(), due.c_str(), h.fine);
        total_fine += h.fine;
    }
    printf("\n%s", line);

    const int left = member.maxBooks() - static_cast<int>(held.size());
    printf("\n   BOOKS HELD NOW: %02d OF %02d", static_cast<int>(held.size()), member.maxBooks());
    if(left > 0) {
        printf("        CAN TAKE %02d MORE", left);
    } else {
        printf("        LIMIT REACHED, RETURN A BOOK TO TAKE A NEW ONE");
    }
    printf("        PENDING FINE: Rs %d\n", total_fine);
}

//// A CLEAR WINDOW WITH THE BOOKS TAKEN BY ONE MEMBER (from the "see a student / teacher" screens)
void show_holdings_screen(const Person& member) {
    clearScreen();
    printf("**********************************************************************************************************************************\n");
    printf("*  BOOKS TAKEN BY %s: %-30s  ID: %-11s\n", member.kind().c_str(), member.getName().c_str(), member.getId().c_str());
    printf("**********************************************************************************************************************************\n\n");
    print_holdings_table(member, Date::today());
    printf("\n\n\t\t\tPRESS [ENTER] TO GO BACK.....");
    skip_line();
}

//// THE SMALL IDENTITY CARD SHOWN AFTER THE STUDENT IS FOUND (not the same drawing as the printing layout)
void print_small_id_card(const Student& s) {
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
    printf("\t\t\t\t  ||               -------------------              ||\n");
    printf("\t\t\t\t  ||              |   IDENTITY CARD   |             ||\n");
    printf("\t\t\t\t  || ++++++++      -------------------              ||\n");
    printf("\t\t\t\t  || + scan +         +++++++++++++                 ||\n");
    printf("\t\t\t\t  || +  QR  +         +   FORMAL  +                 ||\n");
    printf("\t\t\t\t  || ++++++++         +  PP SIZE  +                 ||\n");
    printf("\t\t\t\t  ||                  +  PHOTO OF +                 ||\n");
    printf("\t\t\t\t  ||                  +  STUDENT  +                 ||\n");
    printf("\t\t\t\t  ||                  +++++++++++++                 ||\n");
    printf("\t\t\t\t  ||                 %-30s ||\n",s.getName().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  PROGRAM:   %-11s                        ||\n",s.getProgram().c_str());
    printf("\t\t\t\t  ||  ADDRESS:   %-30s     ||\n",s.getAddr().c_str());
    printf("\t\t\t\t  ||  PHONE:     %-20s               ||\n",s.getPhone().c_str());
    printf("\t\t\t\t  ||------------------------------------------------||\n");
    printf("\t\t\t\t  ||  VALID TILL: %-4d-03-30                        ||\n",s.getBatch()+2);
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||        ||| |||| |||||| ||| || ||||||           ||\n");
    printf("\t\t\t\t  ||                                                ||\n");
    printf("\t\t\t\t  ||            ID NO:  %-11s                 ||\n",s.getId().c_str());
    printf("\t\t\t\t  ||----------------- ------------------------------||\n");
    printf("\t\t\t\t  IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII\n");
}

//// FIRST ASKS FOR THE STUDENT, THEN THE BOOK. A BOOK THE STUDENT HOLDS IS RETURNED, ANY OTHER BOOK IS ISSUED
void m_3_issue_return_1_search_mem_by_id() {
    {   // at least one member file must exist (teacher.txt only exists after the first teacher was added)
        ifstream test_stu("student.txt");
        ifstream test_tea("teacher.txt");
        if(!test_stu && !test_tea) {
            anim_msg_on_demand("ERROR! FILES COULDNOT PREPARE FOR YOU", 2000);   // FILES ERROR MSZ
            anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
            return;
        }
    }
    const Date today = Date::today();           // replaces get_year_mth_day(&d, &m, &y)

    Student stu;                                // the member who takes or returns the book is ONE of these two,
    Teacher tea;                                // and "member" points to it (a Person* can point to both)
    const Person* member = &stu;
    string entered_student_id;
    int proceed_to_bk_id = -1, retry_decision;

    while(true) {         // handling the ID CHECK at the entry
        int row_no_stu = 0;
        bool student_id_matched = false;
        clearScreen();
        printf("******************************************************************************************************************");
        printf("\n                                    ****  ISSUE AND RETURNS  ****                                                ");
        printf("\n==================================================================================================================");
        printf("\n\n   NO ID AT HAND ? TYPE THE NAME ( a part of it is enough ) AND CHOOSE FROM THE LIST.   [0] TO GO BACK");
        printf("\n\n %-25s | Enter student / teacher ID or NAME =>","eg.  =>KNA/025/001  "); // ID entered by user is saved temporarily
        safe_input(entered_student_id, 40);
        printf("\n\n");
        if(entered_student_id == "0") {
            anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1500);
            return;
        }
        if(!entered_student_id.empty() && entered_student_id.find('/') == string::npos) {   // a name was typed, not an ID
            entered_student_id = pick_member_by_name(entered_student_id, true, true);
            if(entered_student_id.empty()) {
                continue;                                  // nobody chosen: the ID question comes again
            }
        }
        if(is_teacher_id(entered_student_id)) {         // KNA/T/001 is looked up in teacher.txt, anything else in student.txt
            ifstream fin("teacher.txt");
            while(fin >> tea) {
                row_no_stu++;
                if(tea.getId() == entered_student_id) {
                    student_id_matched = true;
                    member = &tea;
                    break;
                }
            }
        } else {
            ifstream fin("student.txt");
            while(fin >> stu) {
                row_no_stu++;
                if(stu.getId() == entered_student_id) {
                    student_id_matched = true;
                    member = &stu;
                    break;                      // stu now holds this student
                }
            }
        }

        if(student_id_matched) {
            anim_msg_on_demand( "\tLOADING DETAILS......", 1200);   // SHOWING SUCCESS MSZ
            do {
                clearScreen();
                printf("==================================================================================================================");
                printf("\n                                | %s DETAILS FOUND ON ROW: %03d OF REGISTERY RECORD |                      ",member->kind().c_str(),row_no_stu);
                printf("\n==================================================================================================================");
                printf("\n\n");
                if(member == &tea) {
                    print_teacher_id_card(tea, true);
                } else {
                    print_small_id_card(stu);
                }
                printf("\n");
                print_holdings_table(*member, today);     // the books this member holds now and how many more can be taken

                printf("\n\t\t\t\t\tPRESS [1] <=   TO PROCEED");
                printf("\n\n\t\t\t\t\tPRESS [0] <=   TO GO BACK");
                printf("\n\n\t\t\t\t\t             =>");

                proceed_to_bk_id = read_int();      // -1 when the input is not a number

            } while((proceed_to_bk_id != 1 ) && (proceed_to_bk_id != 0 ));
        } else {
            anim_msg_on_demand( "ID NOT MATCHED With Anyone !", 2000);  // ID not matched
            do {
                clearScreen();
                printf("\n\n\n\n\n\n\n\n");
                printf("\t\t\t\t\t Do You Want to Retry ?");    //QN comes form functions directly
                printf("\n\n\t\t\t\t          [1] YES     [0] NO ");
                printf("\n\n\t\t\t\t                 =>");
                retry_decision = read_int();
            } while((retry_decision != 0) && (retry_decision != 1));

            if(retry_decision == 0) {
                anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1500); // USER WANTS TO CANCEL
                return;
            }
        }  //LOOP CLOSES WITH RETRY ALLOW DECISION

        if(proceed_to_bk_id == 1) {
            anim_msg_on_demand( "Proceeding.....", 900);    // Loading issue return Menu Now...
            break;
        }
        if(proceed_to_bk_id == 0) {
            anim_msg_on_demand( "Returning Now.....", 900);   // Loading issue return Menu Now...
            return;
        }
    }

    collect_count_of_data();    //TO scan data if chagesa are there
    anim_msg_on_demand( "NOW, YOU ARE IN !", 900);   // Loading Students Menu Now...

    if(Book::getTotal() == 0) {                 // the C version asked for a number from 1 to 0 for ever here
        anim_msg_on_demand("THERE IS NO BOOKS RECORDED YET !", 2000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return;
    }

    //---------------------------------------- WHICH BOOK(S) ? ------------------------------------------
    // ONE book id: the book is returned if the member holds it, otherwise a copy is issued.
    // SEVERAL ids separated by commas (eg. 1,5,12): all of them are RETURNED at once.
    while(true) {
        string typed;
        clearScreen();
        printf("******************************************************************************************************************");
        printf("\n           ****  PLEASE ENTER THE BOOKS \'UNIQUE ID\' HERE *** [\'COPY NUMBER\' ONLY IF WE ASK] ****                                                ");
        printf("\n==================================================================================================================");
        printf("\n\n\tUNIQUE BOOKS NO LIES FORM: [1] TO [%d] !",Book::getTotal());
        printf("\n\n\tTO RETURN BOOKS: type the ID of every book the member gives back, separated by commas ( eg. 1,5,12 )");
        printf("\n\tTO ISSUE A BOOK: type the ONE book ID");
        printf("\n\n\tEnter BOOK\'S UNIQUE ID ( [0] TO GO BACK ) =>"); // ID entered by user is saved temporarily
        safe_input(typed, 80);

        // ---- the typed text is cut at the commas ----
        vector<int> ids;
        bool typed_ok = true;
        istringstream pieces(typed);
        string piece;
        while(getline(pieces, piece, ',')) {
            const size_t first = piece.find_first_not_of(' ');
            const size_t last  = piece.find_last_not_of(' ');
            int id;
            if(first == string::npos || !to_int(piece.substr(first, last - first + 1), id) ||
               id < 0 || id > Book::getTotal() || (id == 0 && typed.find(',') != string::npos)) {
                typed_ok = false;
                break;
            }
            if(find(ids.begin(), ids.end(), id) == ids.end()) {        // the same ID twice counts once
                ids.push_back(id);
            }
        }
        if(typed_ok && ids.size() == 1 && ids[0] == 0) {
            anim_msg_on_demand("Taking You Back Now.....", 1200);
            return;
        }
        if(!typed_ok || ids.empty() || ids.size() > static_cast<size_t>(s_max_return(*member))) {
            anim_msg_on_demand("THIS IS NOT A VALID BOOK ID LIST ! TRY AGAIN", 1800);
            continue;
        }

        if(ids.size() == 1) {
            Book book;                              // title, author, copies from bk_table.txt, then its copy rows
            Book::TableResult found = Book::find(ids[0], book);
            if(found == Book::NO_FILE) {
                anim_msg_on_demand("UNIQUE BOOKS DATABASE NOT LOADED", 2000);   // DATABASE COULD NOT LOAD
                anim_msg_on_demand("Taking You Back Now.....", 1200);   // Going back incase of error
                return;
            }
            if(found == Book::NOT_FOUND) {              // the C version went on with the data of the last row here
                anim_msg_on_demand("ID NOT MATCHED With Anyone !", 2000);
                anim_msg_on_demand("Taking You Back Now.....", 1200);
                return;
            }
            anim_msg_on_demand( "\tLOADING DETAILS......", 1200);   // SHOWING SUCCESS MSZ

            Book::LoadResult loaded = book.loadCopies();
            if(loaded == Book::LOAD_NO_FILE) {          // the C version crashed here
                anim_msg_on_demand( "THIS BOOK IS NOT IN FILES !", 2000);
                anim_msg_on_demand("Taking You Back Now.....", 1200);
                return;
            }

            ///checking if student ID is attached to any copy no in the unique id of book !
            int held = book.indexOfHolder(member->getId());

            if(held >= 0) {
                return_selected_copies(*member, ids, today);
            } else {
                issue_a_copy(*member, book, loaded, today);
            }
            return;
        }

        // several IDs: every one of them must be a book the member holds
        if(return_selected_copies(*member, ids, today)) {
            return;
        }
        // a message was shown (or the member cancelled): the question comes again
    }
}

//// "STU ID" for a student, "TEACHER ID" for a teacher (the text of the success screens)
string id_label(const Person& p) {
    return p.kind() == "TEACHER" ? "TEACHER ID" : "STU ID";
}

//// SHOWS WHAT THE STUDENT MUST PAY AND ASKS IF THE MONEY WAS RECEIVED (true = yes, go on)

//// THE STUDENT ALREADY HOLDS COPY "held" OF THIS BOOK: RETURN IT (or renew it, fine first if there is one)
//// ONE COPY THAT THE MEMBER IS RETURNING NOW (all the facts of the "return table")
struct ReturnItem {
    Book         book;               // title, author and the copies of the book (the copy is changed here, then saved)
    Book::LoadResult loaded;
    int          held;               // position of the member's copy in book.getCopyList()
    Copy         before;             // the copy as it was when the member came (the fine is counted from it)
    int          days;               // days since the issue
    int          fine;               // Rs, 0 for a teacher
    ReturnItem() : loaded(Book::LOAD_OK), held(-1), days(0), fine(0) {}
};

//// READS THE BOOKS OF THE TYPED IDS. false = a message was shown (not found / not held / broken file), nothing is returned
bool load_return_items(const Person& s, const vector<int>& ids, const Date& today, vector<ReturnItem>& items) {
    items.clear();
    for(size_t i = 0; i < ids.size(); i++) {
        ReturnItem it;
        if(Book::find(ids[i], it.book) != Book::FOUND) {
            ostringstream text;
            text << "BOOK ID " << ids[i] << " IS NOT IN THE BOOKS TABLE !";
            anim_msg_on_demand(text.str(), 2200);
            return false;
        }
        it.loaded = it.book.loadCopies();
        if(it.loaded == Book::LOAD_NO_FILE) {
            anim_msg_on_demand("THE FILE OF A BOOK IS MISSING !", 2200);
            return false;
        }
        if(it.loaded == Book::LOAD_BROKEN_ROW) {       // saving would cut the rest of the file away
            anim_msg_on_demand("BOOK FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3000);
            return false;
        }
        it.held = it.book.indexOfHolder(s.getId());
        if(it.held < 0) {
            ostringstream text;
            text << "THIS " << s.kind() << " DOES NOT HOLD BOOK ID " << ids[i] << " ! ( ISSUE AND RETURN CANNOT BE MIXED )";
            anim_msg_on_demand(text.str(), 3200);
            return false;
        }
        it.before = it.book.getCopyList()[it.held];
        it.days = Date::daysBetween(it.before.getIssuedOn(), today);
        if(it.days < 0) {
            it.days = 0;
        }
        it.fine = Fine::amountFor(it.before, today);
        items.push_back(it);
    }
    return true;
}

//// THE TOTAL FINE OF ALL THE BOOKS IS ASKED ONCE. false = not received, nothing is returned
bool ask_total_fine_received(const vector<ReturnItem>& items, int total_fine, bool renewing) {
    int received;
    do {
        clearScreen();
        printf("\n\n\n\n\n\n");
        printf("\t\t\t\t\t BOOKS WITH A LATE FINE:");
        for(size_t i = 0; i < items.size(); i++) {
            if(items[i].fine > 0) {
                printf("\n\t\t\t\t\t   BOOK ID %-3d  %-24.24s  Rs %d", items[i].book.getUniqueNo(), items[i].book.getTitle().c_str(), items[i].fine);
            }
        }
        printf("\n\n\t\t\t\t\t TOTAL FINE TO PAY: Rs %d", total_fine);
        printf("\n\n\n\t\t\t\t\t Fine received ?    [1] YES      [0] NO ");
        printf("\n\n\t\t\t\t\t                  =>");
        received = read_int();      // -1 when the input is not a number
    } while((received != 0) && (received != 1));

    if(received == 0) {
        anim_msg_on_demand("FINE NOT RECEIVED !", 1200);
        anim_msg_on_demand(renewing ? "BOOK NOT RENEWED !" : "BOOKS NOT RETURNED !", 1200);
        anim_msg_on_demand("TAKING YOU BACK NOW.... !", 1200);
        return false;
    }
    return true;
}

//// RETURNS (or, for ONE book of a student, RENEWS) THE COPIES OF THE TYPED BOOK IDS. true = the member's books were changed
bool return_selected_copies(const Person& s, const vector<int>& ids, const Date& today) {
    vector<ReturnItem> items;
    if(!load_return_items(s, ids, today, items)) {
        return false;
    }
    const bool can_renew = !is_teacher_id(s.getId()) && items.size() == 1;    // teachers never renew; a renewal is for ONE book at a time
    int total_fine = 0;
    for(size_t i = 0; i < items.size(); i++) {
        total_fine += items[i].fine;
    }

    int return_decision;
    do {
        clearScreen();
        printf("**************************************************************************************\n");
        printf("*  >>>>>> RETURN MENU <<<<<                    == SEVERAL BOOKS CAN BE RETURNED AT ONCE ==  *");
        printf("\n**************************************************************************************\n\n");
        printf("   %s: %s  ( %s )\n\n", s.kind().c_str(), s.getName().c_str(), s.getId().c_str());
        const char* line = "****************************************************************************************";
        printf("%s", line);
        printf("\n* %-3s | %-7s | %-30s | %-7s | %-12s | %-10s *","NO","BOOK ID","BOOK NAME","COPY NO","TAKEN FOR","FINE (Rs)");
        printf("\n%s", line);
        for(size_t i = 0; i < items.size(); i++) {
            char days_text[24];
            sprintf(days_text, "%d DAY(S)", items[i].days);
            printf("\n* %-3d | %-7d | %-30.30s | %-7d | %-12s | %-10d *", static_cast<int>(i) + 1, items[i].book.getUniqueNo(),
                   items[i].book.getTitle().c_str(), items[i].before.getCopyNo(), days_text, items[i].fine);
        }
        printf("\n%s", line);
        printf("\n   BOOKS TO RETURN: %02d        TOTAL FINE: Rs %d", static_cast<int>(items.size()), total_fine);
        printf("\n\n   IS %s: \'%s\' READY TO RETURN %s NOW ?", s.kind().c_str(), to_upper(s.getName()).c_str(),
               items.size() == 1 ? "THIS BOOK" : "THESE BOOKS");

        if(can_renew) {
            printf("\n\n\t\t\t\t   [1] RETURN\t[2] RENEW\t[0] NO ?  ");
        } else {
            printf("\n\n\t\t\t\t          [1] YES\t[0] NO ?  ");
        }
        printf("\n\n\t\t\t\t\t          =>");
        return_decision = read_int();      // -1 when the input is not a number

    } while((return_decision != 0) && (return_decision != 1) && !(can_renew && return_decision == 2));

    if(return_decision == 0) {
        anim_msg_on_demand("CANCEL COMMAND ACCEPTED !", 1200);
        anim_msg_on_demand(items.size() == 1 ? "BOOK NOT RETURNED !" : "BOOKS NOT RETURNED !", 1200);
        anim_msg_on_demand("TAKING YOU BACK NOW.... !", 1200);
        return false;
    }
    const bool renewing = (return_decision == 2);

    // THE FINES MUST BE PAID BEFORE THE RETURN OR THE RENEWAL (one question for all the books)
    if(total_fine > 0 && !ask_total_fine_received(items, total_fine, renewing)) {
        return false;
    }

    // LAST STEP: the 4-digit PIN, once for all the books (a wrong PIN cancels everything, nothing is saved)
    ostringstream pin_details;
    pin_details << "\n\n\t\t\t\t\t BOOKS: " << items.size();
    for(size_t i = 0; i < items.size(); i++) {
        pin_details << "\n\t\t\t\t\t   " << items[i].book.getTitle() << "  ( COPY " << items[i].before.getCopyNo() << " )";
    }
    if(!ask_pin_to_complete(renewing ? "RENEW" : "RETURN", pin_details.str(), s)) {
        return false;
    }

    int done = 0, fine_received = 0;
    for(size_t i = 0; i < items.size(); i++) {
        ReturnItem& it = items[i];
        if(renewing) {
            it.book.copyAt(it.held).renewOn(today);        // same student, the month starts again today, free
        } else {
            it.book.copyAt(it.held).giveBack();            // AVAILABLE again, nobody holds it, no date
        }
        if(!save_changed_copies(it.book, it.loaded)) {
            break;                                         // the message was shown; the books before this one are already saved
        }
        done++;
        fine_received += it.fine;
        keep_activity(renewing ? "RENEW" : "RETURN", s, it.book.getUniqueNo(), it.before.getCopyNo(), it.fine);   // one line for the recent-activity screen
        if(it.fine > 0) {                                  // keep the paid fine so the student's detail screen can show it
            Fine paid(s.getId(), it.book.getUniqueNo(), it.before.getCopyNo(), it.before.getIssuedOn(), today,
                      Fine::daysLate(it.before.getIssuedOn(), today), it.fine);
            if(!paid.appendToFile()) {
                anim_msg_on_demand("FINE COULD NOT BE SAVED IN fines.txt ! NOTE IT DOWN !", 3500);
            }
        }
    }
    if(done == 0) {
        return false;
    }

    clearScreen();
    anim_msg_on_demand(renewing ? "RENEW COMMAND ACCEPTED !" : "RETURN COMMAND ACCEPTED !", 1200);
    clearScreen();
    printf("\n\n\n\n\n\n\n");
    printf("\n\n\t\t\t\t\t%s: %s", s.kind().c_str(), s.getName().c_str());
    printf("\n\n\t\t\t\t\tOF %s: %s", id_label(s).c_str(), s.getId().c_str());
    printf("\n\n\t\t\t\t\t%d BOOK(S) SUCCESSFULLY %s", done, renewing ? "RENEWED" : "RETURNED");
    if(done < static_cast<int>(items.size())) {
        printf("\n\n\t\t\t\t\tWARNING: %d BOOK(S) COULD NOT BE SAVED, SEE THE HOLDINGS TABLE", static_cast<int>(items.size()) - done);
    }
    printf("\n\n\t\t\t\t\tFINE RECEIVED: Rs %d", fine_received);
    if(renewing) {
        printf("\n\n\t\t\t\t\tRETURN BEFORE: %s", Fine::dueDate(today).toScreenText().c_str());
    } else {
        for(int i = 0; i < done; i++) {                   // tell the librarian when somebody waits for a book that just came back
            const int waiting_now = Waiting::countForBook(items[i].book.getUniqueNo());
            if(waiting_now > 0) {
                printf("\n\n\t\t\t\t\tINFO: %d MEMBER(S) WAIT IN THE QUEUE FOR \'%s\'", waiting_now, items[i].book.getTitle().c_str());
            }
        }
    }
    printf("\n\n\n\n\t\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
    skip_line();
    return true;
}

//// THE STUDENT HOLDS NO COPY OF THIS BOOK: SHOW THE FREE COPIES AND ISSUE ONE
void issue_a_copy(const Person& s, Book& book, Book::LoadResult loaded, const Date& today) {
    int issue_decision;
    bool no_copy_free = false;         // true when every copy of the book is issued out (the member can only join the queue)

    // THE BORROWING LIMIT: 10 books for a student, 15 for a teacher (maxBooks() answers differently for each class)
    int books_held, pending_fine;
    Book::holdingsOf(s.getId(), today, books_held, pending_fine);
    if(books_held >= s.maxBooks()) {
        clearScreen();
        printf("\n\n\n\n\n\n\n");
        printf("\n\n\t\t\t\t\t%s: %s", s.kind().c_str(), s.getName().c_str());
        printf("\n\n\t\t\t\t\tALREADY HOLDS %d BOOKS", books_held);
        printf("\n\n\t\t\t\t\tTHE LIMIT OF A %s IS %d BOOKS !", s.kind().c_str(), s.maxBooks());
        printf("\n\n\t\t\t\t\tRETURN A BOOK FIRST TO TAKE A NEW ONE.");
        printf("\n\n\n\n\t\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
        skip_line();
        return;
    }

    do {
        clearScreen();
        printf("**************************************************************************************\n");
        printf("*  >>>>>> ISSUE MENU <<<<<                      == SHOWING [AVAILABLE] BOOKS ONLY==  *");
        printf("\n**************************************************************************************\n");
        print_book_header(book);

        const vector<Copy>& list = book.getCopyList();
        int available_count = 0;
        for(size_t i = 0; i < list.size(); i++) {
            if(list[i].isAvailable()) {
                available_count++;
                print_copy_row(list[i], today);
            }
        }
        if(available_count == 0) {
            printf("\n*----  ------  ------  -----   NO COPIES AVAILABLE   -----  ------  -----  ----  ----*");
            printf("\n*------------------------------------------------------------------------------------*");
        }
        print_copy_columns();

        if(loaded == Book::LOAD_BROKEN_ROW) {                       // WILL CHECK IF ANY FILE ROW HAS INAPPROPRIATE AMT OF DATA
            printf("\nINFO : Row no #%d is Empty or Unfinished, skipping rest of File !", static_cast<int>(list.size()) + 1);
        }
        printf("\nTOTAL AVAILABLE COPIES  => %03d", available_count);
        printf("\n--------------------------------");
        printf("\nBOOKS HELD BY THIS %s => %02d OF %02d", s.kind().c_str(), books_held, s.maxBooks());
        printf("\n--------------------------------");

        no_copy_free = (available_count == 0);
        if(no_copy_free) {
            // ALL COPIES ARE OUT: instead of "ready to take a copy" the member is offered a place in the queue
            printf("\n\n   ALL COPIES ARE ISSUED OUT. DOES %s: \'%s\' WISH TO WAIT FOR A RETURNED COPY ?", s.kind().c_str(), to_upper(s.getName()).c_str());
            printf("\n\n\t\t     [1] WISH TO BE IN THE QUEUE (to get notified)\t[2] NO, THANK YOU ");
            printf("\n\n\t\t\t\t\t          =>");
            issue_decision = read_int();      // -1 when the input is not a number
            if(issue_decision == 2) {
                issue_decision = 0;           // [2] NO, THANK YOU works like [0]
            }
        } else {
            printf("\n\n   IS %s: \'%s\' READY TO TAKE A COPY NOW ?", s.kind().c_str(), to_upper(s.getName()).c_str());
            printf("\n\n\t\t\t\t          [1] YES\t[0] NO ?  ");
            printf("\n\n\t\t\t\t\t          =>");
            issue_decision = read_int();      // -1 when the input is not a number
        }

    } while((issue_decision != 0) && (issue_decision != 1));

    if(no_copy_free && issue_decision == 1) {
        join_queue_screen(s, book, today);
        return;
    }

    if(issue_decision == 0) {
        anim_msg_on_demand("THANK YOU FOR YOUR DECISION", 1200);  // STUDENT EDITING MENU IS CLOSING
        anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER !", 1200);  // STUDENT EDITING MENU IS CLOSING
        anim_msg_on_demand("TAKING YOU BACK NOW.... !", 1200);  // STUDENT EDITING MENU IS CLOSING
        return;
    }

    int issue_copy_no = -1;
    while(true) {                      // loop runs till success
        do {
            if(issue_copy_no == 0) {
                anim_msg_on_demand("CANCEL COMMAND ACCEPTED !", 1200);  // STUDENT EDITING MENU IS CLOSING
                anim_msg_on_demand("YOU CAN ALWAYS DO IT LATER ", 1500); // USER WANTS TO CANCEL
                anim_msg_on_demand("TAKING YOU BACK NOW.... !", 1200);  // STUDENT EDITING MENU IS CLOSING
                return;
            }
            clearScreen();
            printf("\nINPUT [0] TO CANCEL !");
            printf("\n\n\n\n\n\n\n");
            printf("\n\n\t\tTotal Books REGISTERED = %3d",book.getCopies());
            printf("\n\n\n\t\tEnter AVAILABLE [COPY NUMBER] TO ISSUE NOW ( eg. 1 ) =>");
            issue_copy_no = read_int();      // -1 when the input is not a number
        } while((issue_copy_no < 1) || (issue_copy_no > Book::MAX_COPIES));

        // the copy number is looked up in the list (the C version used "copy no - 1" as the row, wrong for a number past the last row)
        int pos = book.indexOfCopy(issue_copy_no);
        if(pos >= 0 && book.getCopyList()[pos].isAvailable()) {
            ostringstream pin_details;
            pin_details << "\n\n\t\t\t\t\t BOOK: " << book.getTitle() << "\n\n\t\t\t\t\t COPY NO: " << issue_copy_no;
            if(!ask_pin_to_complete("ISSUE", pin_details.str(), s)) {       // LAST STEP: the 4-digit PIN
                return;
            }
            book.copyAt(pos).issueTo(s.getId(), today);
            if(!save_changed_copies(book, loaded)) {
                return;
            }
            keep_activity("ISSUE", s, book.getUniqueNo(), issue_copy_no);      // one line for the recent-activity screen
            const bool left_queue = Waiting::removeFor(s.getId(), book.getUniqueNo());   // the member got the book, so the waiting row is not needed any more
            clearScreen();
            printf("\n\n\n\n\n\n\n");
            printf("\n\n\n\t\t\t\t\tBOOK TITLE: %s", book.getTitle().c_str());
            printf("\n\n\t\t\t\t\tCOPY NO: %d", issue_copy_no);
            printf("\n\n\t\t\t\t\tIS SUCCESSFULLY ISSUED TO");
            printf("\n\n\t\t\t\t\t%s: %s", s.kind().c_str(), s.getName().c_str());
            printf("\n\n\t\t\t\t\tOF %s: %s", id_label(s).c_str(), s.getId().c_str());
            if(Fine::appliesTo(s.getId())) {
                printf("\n\n\t\t\t\t\tRETURN BEFORE: %s", Fine::dueDate(today).toScreenText().c_str());
            }
            if(left_queue) {
                printf("\n\n\t\t\t\t\tREMOVED FROM THE QUEUE OF THIS BOOK");
            }
            printf("\n\n\n\n\t\t\t\t\tPRESS [ENTER] TO CONTINUE.....");
            skip_line();
            break;
        }
        clearScreen();
        printf("\n\n\n\n\n\n");
        Sleep(700);
        printf("\n\n\t\t\t\t> LOOK INSIDE BOOK COVER");
        Sleep(1200);
        printf("\n\n\t\t\t\t> AND");
        Sleep(700);
        printf("\n\n\t\t\t\t> TRY");
        Sleep(300);
        printf("\n\n\t\t\t\t> AGAIN");
        Sleep(300);
        printf("\n\n\t\t\t\t> PLEASE");
        Sleep(300);
        printf("\n\n\t\t\t\t !!!!!!");
        Sleep(1000);
    }
    printf("\n\n\n\n\n\n\n\n\n\n\t\t>>> Designed and Coded by KRISHNA SUBEDI * LADC 2082 * NAWALPUR <<<");
    Sleep(4000);
}

//// SAVES THE COPIES OF THE BOOK AFTER ONE COPY CHANGED, SHOWS THE ERROR AND GIVES false IF IT FAILED
bool save_changed_copies(Book& book, Book::LoadResult loaded) {
    if(loaded == Book::LOAD_BROKEN_ROW) {       // saving would cut the rest of the file away (the C version did)
        anim_msg_on_demand("BOOK FILE HAS A BROKEN ROW ! NOTHING WAS CHANGED", 3000);
        anim_msg_on_demand("Taking You Back Now.....", 1200);
        return false;
    }
    Book::SaveResult result = book.saveCopies();
    if(result == Book::SAVE_CANT_WRITE) {
        anim_msg_on_demand( "Returning book data couldnot save !", 2000);   // DATABASE COULD NOT LOAD
        anim_msg_on_demand( "Loading Return Issue Menu Now.....", 1500);   // Loading Students Menu Now...
        return false;
    }
    if(result == Book::SAVE_RENAME_FAILED) {
        anim_msg_on_demand( "FILE RENAME AND COPY FAILED !", 3200);  // STUDENT EDITING MENU IS CLOSING
        return false;
    }
    return true;
}
