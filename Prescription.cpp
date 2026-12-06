#include "Prescription.hpp"
#include "Utils.hpp"
// done by Ahmad

Prescription::Prescription()
{
    count = 0;
    for (int i = 0; i < MAX_MEDICINES; i++){
        prices[i] = 0;}
}

bool Prescription::addMedicine(string name, string directions, double price)
{
    if (count >= MAX_MEDICINES || name.empty() || price < 0)
        return false;
    medicines[count] = name;
    instructions[count] = directions;
    prices[count] = price;
    count++;
    return true;
}

// The bill uses this total instead of asking for medicine charges again.
double Prescription::getTotal() const
{
    double total = 0;
    for (int i = 0; i < count; i++)
        total += prices[i];
    return total;
}

string Prescription::getSummary() const
{
    if (count == 0) return "No medicines prescribed";
    string result;
    for (int i = 0; i < count; i++)
    {
        if (i > 0) result += "; ";
        result += medicines[i] + " (" + instructions[i] + ")";
    }
    return result;
}

void Prescription::display(ostream& out) const
{
    if (count == 0) out << "  No medicines prescribed." << endl;
    for (int i = 0; i < count; i++)
        out << "  " << medicines[i] << " | " << instructions[i]
            << " | Rs " << prices[i] << endl;
    out << "  Medicine total: Rs " << getTotal() << endl;
}

void Prescription::saveToFile(ofstream& out) const
{
    out << count << endl;
    for (int i = 0; i < count; i++)
        out << medicines[i] << endl << instructions[i] << endl << prices[i] << endl;
}

void Prescription::loadFromFile(ifstream& in)
{
    count = 0;
    int n = readInt(in);
    for (int i = 0; i < n; i++)
    {
        string name = readLine(in);
        string directions = readLine(in);
        double price = readDouble(in);
        addMedicine(name, directions, price);
    }
}
