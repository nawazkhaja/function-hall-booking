FUNCTION HALL BOOKING (C-067) - How to run
==========================================

VS Code / any terminal:
  1. Install a C compiler (MinGW gcc on Windows, gcc on Linux/Mac).
  2. Open this folder in VS Code, open the terminal (Ctrl + `).
  3. Compile :  gcc hall_booking.c -o hall_booking
  4. Run     :  Windows -> hall_booking.exe     Linux/Mac -> ./hall_booking

Code::Blocks / Dev-C++ : open hall_booking.c, press F9 (Build & Run).

Bookings are saved in bookings.txt (created automatically).
Customer name: type without spaces, e.g. Ravi_Kumar

Refund rule (on advance paid):
  30+ days before function -> 100%
  15-29 days               -> 50%
  7-14 days                -> 25%
  less than 7 days         -> no refund
