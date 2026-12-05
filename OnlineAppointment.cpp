#include "OnlineAppointment.hpp"
#include "Utils.hpp"

OnlineAppointment::OnlineAppointment(Patient* patient, Doctor* doctor, string date, string slot) // Calls the parent constructor. bookedBy is nullptr because the patient booked it from the portal, not a receptionist.
    : Appointment(patient, doctor, nullptr, date, slot)
{
    
    sessionStatus = "Waiting"; // A pretend (simulated) meeting link made from the appointment ID
    messageCount = 0;
}

string OnlineAppointment::getMeetingLink() const { return "https://meet.hms-pk.com/room-" + to_string(getId()); }
string OnlineAppointment::getSessionStatus() const { return getStatus() == "Scheduled" ? sessionStatus : "Ended"; }
int OnlineAppointment::getMessageCount() const { return messageCount; }

string OnlineAppointment::getType() const
{
    return "Online";
}

void OnlineAppointment::display() const
{
    Appointment::display(); // print the common part first
    cout << "  Link    : " << getMeetingLink() << endl;
    cout << "  Session : " << getSessionStatus() << " (" << messageCount << " messages)" << endl;
}

bool OnlineAppointment::complete(double consultationFee, double medicineCharges, double testCharges) // Same as the parent, but also ends the online session
{
    bool done = Appointment::complete(consultationFee, medicineCharges, testCharges);
    if (done)
    {
        sessionStatus = "Ended";
    }
    return done;
}

bool OnlineAppointment::addMessage(string sender, string text)
{
    if (getStatus() != "Scheduled")
    {
        cout << "Chat is closed because this appointment is " << getStatus() << "." << endl;
        return false;
    }
    if (text == "")
    {
        cout << "Empty message not sent." << endl;
        return false;
    }
    if (messageCount >= MAX_MESSAGES)
    {
        cout << "Chat is full." << endl;
        return false;
    }
    messages[messageCount] = ChatMessage(sender, text);
    messageCount++;
    sessionStatus = "In Progress";
    return true;
}

void OnlineAppointment::showChat() const
{
    cout << endl << "--- Chat for appointment #" << getId() << " (" << getMeetingLink() << ") ---" << endl;
    if (messageCount == 0)
    {
        cout << "  (no messages yet)" << endl;
    }
    for (int i = 0; i < messageCount; i++)
    {
        messages[i].display();
    }
    cout << "---------------------------------------------" << endl;
}

void OnlineAppointment::saveToFile(ofstream& out) const // Saves the normal appointment data first, then the online data
{
    Appointment::saveToFile(out);
    out << getMeetingLink() << endl;
    out << getSessionStatus() << endl;
    out << messageCount << endl;
    for (int i = 0; i < messageCount; i++)
    {
        messages[i].saveToFile(out);
    }
}

void OnlineAppointment::loadExtraFromFile(ifstream& in) // Loads the bill (parent part) first, then the online data
{
    Appointment::loadExtraFromFile(in);
    readLine(in); // Room link is derived from the saved ID.
    sessionStatus = readLine(in);
    int count = readInt(in);
    messageCount = 0;
    for (int i = 0; i < count && i < MAX_MESSAGES; i++)
    {
        messages[i].loadFromFile(in);
        messageCount++;
    }
}
