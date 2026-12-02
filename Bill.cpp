// Bill.cpp
#include "Bill.hpp"
#include "Utils.hpp"
#include <iomanip> // for setprecision

int Bill::nextId = 1;

Bill::Bill(int appointmentId)
{
    id = nextId;
    nextId++;
    this->appointmentId = appointmentId;
    itemCount = 0;
    paid = false;
    paymentMethod = "None";
}

Bill::~Bill()
{
    // No dynamic memory to free inside Bill.
}

// ----- Overload 1: only an amount -----
bool Bill::addCharge(double amount)
{
    // just call the other version with a default description
    return addCharge("Extra charge", amount);
}

// ----- Overload 2: a description and an amount -----
bool Bill::addCharge(string description, double amount)
{
    if (paid)
    {
        cout << "Cannot add a charge: this bill is already paid.\n";
        return false;
    }
    if (amount <= 0)
    {
        cout << "Charge must be more than 0.\n";
        return false;
    }
    if (itemCount >= MAX_BILL_ITEMS)
    {
        cout << "Cannot add more charges to this bill.\n";
        return false;
    }
    itemNames[itemCount] = description;
    itemAmounts[itemCount] = amount;
    itemCount++;
    return true;
}

double Bill::getTotal() const
{
    double total = 0;
    for (int i = 0; i < itemCount; i++)
    {
        total = total + itemAmounts[i];
    }
    return total;
}

bool Bill::isPaid() const {
    return paid;
}
int Bill::getId() const {
    return id;
}
int Bill::getAppointmentId() const {
    return appointmentId;
}
string Bill::getPaymentMethod() const {
    return paymentMethod;
}

void Bill::setId(int newId)
{
    id = newId;
    if (newId >= nextId)
    {
        nextId = newId + 1;
    }
}

bool Bill::payByCash()
{
    if (paid)
    {
        cout << "This bill is already paid.\n";
        return false;
    }
    paid = true;
    paymentMethod = "Cash";
    cout << "Cash payment of Rs " << fixed << setprecision(2) << getTotal() << " recorded.\n";
    return true;
}

void Bill::display() const
{
    cout << *this; // uses the operator<< below
}

// ------------------------------------------------------------
// Lets us write:  cout << someBill;
// ------------------------------------------------------------
ostream& operator<<(ostream& out, const Bill& bill)
{
    out << fixed << setprecision(2); // always show 2 decimal places
    out << "------------- BILL #" << bill.id << " -------------\n";
    out << "Appointment #" << bill.appointmentId << "\n";
    for (int i = 0; i < bill.itemCount; i++)
    {
        out << "  " << left << setw(20) << bill.itemNames[i]
            << " Rs " << right << setw(10) << bill.itemAmounts[i] << "\n";
    }
    out << "  ----------------------------------\n";
    out << "  " << left << setw(20) << "TOTAL"
        << " Rs " << right << setw(10) << bill.getTotal() << "\n";
    if (bill.paid)
    {
        out << "  Status: PAID (" << bill.paymentMethod << ")\n";
    }
    else
    {
        out << "  Status: UNPAID\n";
    }
    out << "------------------------------------\n";
    return out;
}

// Save order:
// id, appointmentId, itemCount, [name, amount]..., paid, paymentMethod
void Bill::saveToFile(ofstream& out) const
{
    out << id << "\n";
    out << appointmentId << "\n";
    out << itemCount << "\n";
    for (int i = 0; i < itemCount; i++)
    {
        out << itemNames[i] << "\n";
        out << itemAmounts[i] << "\n";
    }
    if (paid)
    {
        out << 1 << "\n";
    }
    else
    {
        out << 0 << "\n";
    }
    out << paymentMethod << "\n";
}

// Load in the SAME order as saveToFile.
void Bill::loadFromFile(ifstream& in)
{
    setId(readInt(in));
    appointmentId = readInt(in);

    int count = readInt(in);
    itemCount = 0;
    for (int i = 0; i < count; i++)
    {
        string itemName = readLine(in);
        double itemAmount = readDouble(in);
        addCharge(itemName, itemAmount);
    }

    int paidValue = readInt(in);
    if (paidValue == 1)
    {
        paid = true;
    }
    else
    {
        paid = false;
    }

    paymentMethod = readLine(in);
}
