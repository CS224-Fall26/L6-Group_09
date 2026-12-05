#ifndef ONLINEAPPOINTMENT_HPP
#define ONLINEAPPOINTMENT_HPP

#include "Appointment.hpp"
#include "ChatMessage.hpp"
#include "Constants.hpp"

class OnlineAppointment : public Appointment // An OnlineAppointment IS AN Appointment (inheritance). It adds a meeting link, a session status, and OWNS its chat messages (composition: an array of ChatMessage objects).
{
private:

    string sessionStatus; // "Waiting", "In Progress", "Ended"

    ChatMessage messages[MAX_MESSAGES];
    int messageCount;

public:
    OnlineAppointment(Patient* patient, Doctor* doctor, string date, string slot);

    string getMeetingLink() const;
    string getSessionStatus() const;
    int getMessageCount() const;

    string getType() const;
    void display() const;
    bool complete(double consultationFee, double medicineCharges, double testCharges);
    bool addMessage(string sender, string text);
    void showChat() const;
    void saveToFile(ofstream& out) const;
    void loadExtraFromFile(ifstream& in);
};

#endif
