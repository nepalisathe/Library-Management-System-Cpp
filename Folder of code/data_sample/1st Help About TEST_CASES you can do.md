# Small test data (10 students, 3 teachers, 18 books)

All names are made up. Use: build the program, run it once so the `data` folder exists, close it,
copy the `.txt` files into `data`, and run again. There is no `admin.txt`, so the default login works
and you set your own login and PIN.

**The dates are made for 20 Dec 2026.** Every overdue fine grows by Rs 1 each day, and the two
"boundary" cases (Due Today, One Day Late) move by one day each day. The expected values below
were checked by running the program on 20 Dec 2026.

## Members

| ID | Name | Holds | Case it tests |
|---|---|---|---|
| KNA/026/001 | Limit Ten | 10 books | Student limit: the 11th book is refused ("limit reached") |
| KNA/026/002 | Due Today | Book 11 (issued 20 Nov) | Due date is today: fine Rs 0, return is free |
| KNA/026/003 | One Day Late | Book 12 (issued 19 Nov) | One day late: fine Rs 1 |
| KNA/026/004 | Sita Rai | Book 13 (issued 20 Sep) | Fine Rs 61, must be paid before return or renew; one book so RENEW is offered |
| KNA/025/001 | Multi Return | Books 11, 12, 13 | Multi-return (type 11,12,13): fines 96 + 51 + 0 = Rs 147 |
| KNA/026/005 | Sita Rana | none | Name search "Sita" shows two members; has a paid fine in fines.txt (Rs 12); waits in the queue |
| KNA/026/006 | Month End | Book 14 (issued 31 Oct) | Month-end rule: due 30 Nov (not 31), fine Rs 20 |
| KNA/023/001 | Final Year | Book 16 | BIT semester 8: stays as it is at New Semester; holds the only copy of book 16 |
| KNA/025/002 | Last Year Plus Two | none | +2 SCI year 2 (last year): stays at New Year |
| KNA/023/002 | Passing Out | none | BBS year 4 (last year): stays at New Year |
| KNA/T/001 | Fifteen Books | 15 books (all overdue) | Teacher limit 15; teachers pay no fine (Pending fine Rs 0) |
| KNA/T/002 | Teacher Overdue | Book 15 (issued 1 Aug) | Overdue but no fine; RENEW is not offered to a teacher |
| KNA/T/003 | Teacher Free | none | Teacher can issue a free book |

## Books

| Book | Copies | State | Case it tests |
|---|---|---|---|
| 1 to 10 | 2 each | copy 1 with T/001, copy 2 with Limit Ten | Same title held by two members at once |
| 11 to 14 | 3 each | mixed | Different fines on copies of one title |
| 15 | 3 | copy 1 T/001, copy 2 T/002, copy 3 free | Issue a free copy by copy number |
| 16 Single Copy Book | 1 | issued to Final Year | All copies out: the queue is used (2 waiting: Sita Rana, One Day Late) |
| 17 Physics Basics | 1 | free | Search by name "physics" finds 17 and 18 |
| 18 Applied Physics | 2 | free | Issue with the choice of copy 1 or 2 |
| Authors | | Ram Mahato (books 1, 2, 3, 18), Hari Bhatta (4, 5, 17) | Search by author for a faculty |

## Quick checks

1. Issue and Returns, ID `KNA/026/001`: the table shows 10 of 10 and "LIMIT REACHED".
2. ID `KNA/025/001`, type `11,12,13`: return table shows Rs 96, 51, 0; the fine question asks for Rs 147.
3. Issue book 16 to someone: "no copy free", you can join the queue; Sita Rana is already in the queue, so joining again is refused.
4. ID `KNA/T/002`: Pending fine Rs 0, and only Return is offered.
5. Wrong PIN 3 times, or empty Enter at the PIN step: nothing is saved.
6. Menu 6, New Semester (running half EVEN): Final Year stays at semester 8.

## Not in this data (test by changing the files)

- Empty library: delete `bk_table.txt` and the `bk_*.txt` files ("THERE IS NO BOOKS RECORDED YET").
- Missing student file: delete `student.txt` ("PROGRAM IS RUNNING WITHOUT [STUDENT] FILE").
- Fine limit Rs 9999, a title with 99 copies, 2000 students: too big for a small file.
