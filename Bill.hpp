// Bill.hpp
// The bill of one completed appointment.
//  - An Appointment OWNS its Bill (composition).
//  - Function overloading: two versions of addCharge().
//  - Operator overloading: << prints the bill.
//  - Static member: nextId gives every bill a unique ID.
#ifndef BILL_HPP
#define BILL_HPP

#include <string>
#include <iostream>
#include <fstream>
#include "Constants.hpp"
using namespace std;

class Bill
{
private:
    int id;
    int appointmentId;

    // Two "parallel" arrays: itemNames[0] goes with itemAmounts[0], etc.
    string itemNames[MAX_BILL_ITEMS];
    double itemAmounts[MAX_BILL_ITEMS];
    int itemCount;

    bool paid;
    string paymentMethod;  // "None" or "Cash"

    static int nextId;

public:
    Bill(int appointmentId);
    ~Bill();

    // ----- Function overloading -----
    bool addCharge(double amount);                      // adds "Extra charge"
    bool addCharge(string description, double amount);  // adds a named charge

    double getTotal() const;
    bool isPaid() const;
    int getId() const;
    int getAppointmentId() const;
    string getPaymentMethod() const;
    void setId(int newId); // used when loading

    // ----- Paying -----
    bool payByCash();

    void display() const;
    friend ostream& operator<<(ostream& out, const Bill& bill);

    void saveToFile(ofstream& out) const;
    void loadFromFile(ifstream& in);
};

#endif
