/*
 * C-067 : Function Hall Booking  (PPS Hackathon A.Y. 2026-27)
 * Local Community | Batch B-03
 *
 * Functions:
 *  1) showBookedDates()  - show the booked dates of a month
 *  2) bookHall()         - book the hall for a date, refuse double booking
 *  3) recordPayment()    - record the advance and the balance
 *  4) cancelBooking()    - cancel a booking with a refund rule
 *  Level up:
 *     listFreeDates()    - list the free dates of a month
 *
 * Bookings are saved in "bookings.txt" so they stay after the program closes.
 */

#include <stdio.h>
#include <string.h>

#define MAX_BOOKINGS 500
#define FILE_NAME    "bookings.txt"

struct Booking {
    int  day, month, year;
    char name[50];
    double total;      /* total hall charge          */
    double advance;    /* advance paid so far        */
    int  active;       /* 1 = booked, 0 = cancelled  */
};

struct Booking list[MAX_BOOKINGS];
int count = 0;

/* ---------- helper functions ---------- */

int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

/* convert a date to a day number so we can subtract two dates */
long dayNumber(int d, int m, int y) {
    long n = d;
    int i;
    for (i = 1; i < y; i++) n += isLeap(i) ? 366 : 365;
    for (i = 1; i < m; i++) n += daysInMonth(i, y);
    return n;
}

int validDate(int d, int m, int y) {
    if (y < 2000 || y > 2100) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > daysInMonth(m, y)) return 0;
    return 1;
}

/* returns index of an ACTIVE booking on this date, or -1 */
int findBooking(int d, int m, int y) {
    int i;
    for (i = 0; i < count; i++)
        if (list[i].active && list[i].day == d &&
            list[i].month == m && list[i].year == y)
            return i;
    return -1;
}

void readDate(int *d, int *m, int *y) {
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", d, m, y);
}

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ---------- file save / load ---------- */

void saveData(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;
    if (fp == NULL) { printf("Could not save data!\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d %d %d %.2f %.2f %d %s\n",
                list[i].day, list[i].month, list[i].year,
                list[i].total, list[i].advance, list[i].active,
                list[i].name);
    fclose(fp);
}

void loadData(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) return;          /* first run - no file yet */
    while (count < MAX_BOOKINGS &&
           fscanf(fp, "%d %d %d %lf %lf %d %49s",
                  &list[count].day, &list[count].month, &list[count].year,
                  &list[count].total, &list[count].advance,
                  &list[count].active, list[count].name) == 7)
        count++;
    fclose(fp);
}

/* ---------- FUNCTION 1 : show booked dates of a month ---------- */

void showBookedDates(void) {
    int m, y, i, found = 0;
    printf("Enter month and year (MM YYYY): ");
    scanf("%d %d", &m, &y);
    if (m < 1 || m > 12 || y < 2000) { printf("Invalid month/year.\n"); return; }

    printf("\n--- Booked dates for %02d/%d ---\n", m, y);
    for (i = 0; i < count; i++) {
        if (list[i].active && list[i].month == m && list[i].year == y) {
            printf("%02d-%02d-%d  | %-15s | Total: %.2f | Advance: %.2f | Balance: %.2f\n",
                   list[i].day, m, y, list[i].name,
                   list[i].total, list[i].advance,
                   list[i].total - list[i].advance);
            found = 1;
        }
    }
    if (!found) printf("No bookings in this month.\n");
}

/* ---------- FUNCTION 2 : book the hall (no double booking) ---------- */

void bookHall(void) {
    int d, m, y;
    struct Booking b;

    if (count >= MAX_BOOKINGS) { printf("Booking list is full!\n"); return; }

    readDate(&d, &m, &y);
    if (!validDate(d, m, y)) { printf("Invalid date.\n"); return; }

    if (findBooking(d, m, y) != -1) {
        printf("Sorry! The hall is already booked on %02d-%02d-%d. Double booking refused.\n", d, m, y);
        return;
    }

    clearInput();
    printf("Customer name (no spaces, e.g. Ravi_Kumar): ");
    scanf("%49s", b.name);
    printf("Total hall charge: ");
    scanf("%lf", &b.total);
    if (b.total <= 0) { printf("Invalid amount.\n"); return; }

    b.day = d; b.month = m; b.year = y;
    b.advance = 0;
    b.active = 1;
    list[count++] = b;
    saveData();
    printf("Hall booked for %s on %02d-%02d-%d.\n", b.name, d, m, y);
    printf("Please record the advance using option 3.\n");
}

/* ---------- FUNCTION 3 : record advance and balance ---------- */

void recordPayment(void) {
    int d, m, y, i;
    double amt;

    readDate(&d, &m, &y);
    i = findBooking(d, m, y);
    if (i == -1) { printf("No booking found on that date.\n"); return; }

    printf("Customer: %s | Total: %.2f | Paid: %.2f | Balance: %.2f\n",
           list[i].name, list[i].total, list[i].advance,
           list[i].total - list[i].advance);

    printf("Enter amount received now: ");
    scanf("%lf", &amt);
    if (amt <= 0 || amt > list[i].total - list[i].advance) {
        printf("Invalid amount (cannot be more than the balance).\n");
        return;
    }
    list[i].advance += amt;
    saveData();
    printf("Payment recorded.\n");
    printf("Paid so far: %.2f | Balance left: %.2f\n",
           list[i].advance, list[i].total - list[i].advance);
}

/* ---------- FUNCTION 4 : cancel booking with refund rule ----------
 * Refund rule (on the advance paid):
 *   30 or more days before the function  -> 100% refund
 *   15 to 29 days before                 ->  50% refund
 *   7 to 14 days before                  ->  25% refund
 *   less than 7 days before              ->   no refund
 */

void cancelBooking(void) {
    int d, m, y, i, td, tm, ty;
    long gap;
    double percent, refund;

    printf("Function date to cancel:\n");
    readDate(&d, &m, &y);
    i = findBooking(d, m, y);
    if (i == -1) { printf("No booking found on that date.\n"); return; }

    printf("Today's date:\n");
    readDate(&td, &tm, &ty);
    if (!validDate(td, tm, ty)) { printf("Invalid date.\n"); return; }

    gap = dayNumber(d, m, y) - dayNumber(td, tm, ty);
    if (gap < 0) { printf("The function date has already passed.\n"); return; }

    if (gap >= 30)      percent = 100;
    else if (gap >= 15) percent = 50;
    else if (gap >= 7)  percent = 25;
    else                percent = 0;

    refund = list[i].advance * percent / 100.0;
    list[i].active = 0;
    saveData();

    printf("\nBooking cancelled for %s (%ld days before the function).\n", list[i].name, gap);
    printf("Advance paid : %.2f\n", list[i].advance);
    printf("Refund (%.0f%%): %.2f\n", percent, refund);
}

/* ---------- LEVEL UP : list free dates of a month ---------- */

void listFreeDates(void) {
    int m, y, d, free_count = 0;
    printf("Enter month and year (MM YYYY): ");
    scanf("%d %d", &m, &y);
    if (m < 1 || m > 12 || y < 2000) { printf("Invalid month/year.\n"); return; }

    printf("\n--- Free dates for %02d/%d ---\n", m, y);
    for (d = 1; d <= daysInMonth(m, y); d++) {
        if (findBooking(d, m, y) == -1) {
            printf("%02d ", d);
            free_count++;
        }
    }
    printf("\nTotal free dates: %d\n", free_count);
}

/* ---------- main menu ---------- */

int main(void) {
    int choice;
    loadData();

    do {
        printf("\n===== FUNCTION HALL BOOKING =====\n");
        printf("1. Show booked dates of a month\n");
        printf("2. Book the hall\n");
        printf("3. Record advance / balance payment\n");
        printf("4. Cancel a booking (with refund)\n");
        printf("5. List free dates of a month\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) { clearInput(); choice = -1; }

        switch (choice) {
            case 1: showBookedDates(); break;
            case 2: bookHall();        break;
            case 3: recordPayment();   break;
            case 4: cancelBooking();   break;
            case 5: listFreeDates();   break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}
