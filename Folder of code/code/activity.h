// activity.h
// Activity = one line of the recent-activity log (history.txt): "who issued / returned / renewed which copy, when".
//
// ROW:  year|mth|day|hour|minute|ACTION|memberId|bookNo|copyNo|fine
//       ACTION is ISSUE, RETURN or RENEW; fine = Rs received at that moment (0 when none).
// The file only GROWS (rows are appended, nothing is ever edited), so the newest row is the last one.
// The screen shows at most MAX_SHOWN (15000) of the newest rows.

#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <string>
#include <vector>
#include <iostream>
#include "date.h"

class Activity {
public:
    static const int MAX_SHOWN = 15000;         // the screen never shows more than the newest 15000 rows

private:
    Date        on_;                            // AD date, same clock as the issue date of a copy
    int         hour_;
    int         minute_;
    std::string action_;                        // "ISSUE", "RETURN" or "RENEW"
    std::string memberId_;
    int         bookNo_;
    int         copyNo_;
    int         fine_;

public:
    Activity();
    // Activity::now("ISSUE", id, 3, 2) stamps the row with today's date and the time of the computer clock
    static Activity now(const std::string& action, const std::string& memberId, int bookNo, int copyNo, int fine = 0);

    const Date&        getDate()     const { return on_;       }
    int                getHour()     const { return hour_;     }
    int                getMinute()   const { return minute_;   }
    const std::string& getAction()   const { return action_;   }
    const std::string& getMemberId() const { return memberId_; }
    int                getBookNo()   const { return bookNo_;   }
    int                getCopyNo()   const { return copyNo_;   }
    int                getFine()     const { return fine_;     }

    std::string whenText() const;                // "2026/07/05 14:30"

    bool appendToFile(const std::string& file = "history.txt") const;

    // the newest "maxRows" rows in the order of the file (oldest first). A missing file gives an empty list.
    static std::vector<Activity> loadNewest(int maxRows = MAX_SHOWN, const std::string& file = "history.txt");

    friend std::istream& operator>>(std::istream& in, Activity& a);
    friend std::ostream& operator<<(std::ostream& out, const Activity& a);
};

#endif
