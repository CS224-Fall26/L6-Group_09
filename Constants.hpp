// Constants.hpp
// All the fixed numbers (sizes of arrays) used in the program.
// We use simple fixed-size arrays instead of vectors, so every
// array needs a maximum size. Change a number here and the whole
// program will use the new size.
#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <string>
using namespace std;

// ----- Hospital storage limits -----
const int MAX_PATIENTS = 200;
const int MAX_DOCTORS = 50;
const int MAX_RECEPTIONISTS = 20;
const int MAX_DEPARTMENTS = 20;
const int MAX_APPOINTMENTS = 500;

// ----- Limits inside other classes -----
const int MAX_DOCTORS_PER_DEPT = 50;     // doctors in one department
const int MAX_DOCTOR_APPOINTMENTS = 200; // appointments one doctor can have
const int MAX_RECORDS = 50;              // medical records per patient
const int MAX_BILL_ITEMS = 10;           // charges on one bill

// ----- Time slots that can be booked every day -----
const int SLOT_COUNT = 6;
const string SLOTS[SLOT_COUNT] = { "09:00 AM", "10:00 AM", "11:00 AM",
                                   "12:00 PM", "02:00 PM", "03:00 PM" };

// ----- Administrator login -----
const string ADMIN_PASSWORD = "admin123";

#endif
