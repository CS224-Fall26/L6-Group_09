#ifndef PRESCRIPTION_HPP
#define PRESCRIPTION_HPP
#include <string>
#include <fstream>
using namespace std;

// A medical record owns one prescription with up to eight medicines.
class Prescription
{
private:
    static const int MAX_MEDICINES = 8;
    string medicines[MAX_MEDICINES];
    string instructions[MAX_MEDICINES];
    double prices[MAX_MEDICINES];
    int count;
public:
    Prescription();
    bool addMedicine(string name, string directions, double price);
    double getTotal() const;
    string getSummary() const;
    void display(ostream& out) const;
    void saveToFile(ofstream& out) const;
    void loadFromFile(ifstream& in);
};
#endif
