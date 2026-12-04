#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

struct Node
{
    int FlightID;
    string Source;
    string Destination;
    string Airline;
    int DepartureTime;
    int ArrivalTime;
    double DurationHours;
    int TicketPrice;
    string Status;
    int DelayMinutes;
    int PriorityScore;

    Node* left;
    Node* right;
    Node* p;

    Node(int id)
    {
        FlightID = id;
        DepartureTime = 0;
        ArrivalTime = 0;
        DurationHours = 0;
        TicketPrice = 0;
        Status = "Scheduled";
        DelayMinutes = 0;
        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};

class FlightManagementSystem
{
private:
    Node* root;

    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
    }

    void transplant(Node* u, Node* v)
    {
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void displayInorder(Node* x) const
    {
        if (x != nullptr)
        {
            displayInorder(x->left);
            cout << x->FlightID << " ";
            displayInorder(x->right);
        }
    }

    void saveInorder(Node* x, ostream& output) const
    {
        if (x != nullptr)
        {
            saveInorder(x->left, output);

            output << x->FlightID << ' '
                   << x->Source << ' '
                   << x->Destination << ' '
                   << x->Airline << ' '
                   << x->DepartureTime << ' '
                   << x->ArrivalTime << ' '
                   << x->TicketPrice << ' '
                   << x->Status << ' '
                   << fixed << setprecision(2) << x->DurationHours << ' '
                   << x->DelayMinutes << ' '
                   << x->PriorityScore << endl;

            saveInorder(x->right, output);
        }
    }

    bool saveFlights() const
    {
        ofstream file("output.txt");

        if (!file)
        {
            cout << "Could not update output.txt." << endl;
            return false;
        }

        saveInorder(root, file);
        file.close();

        return static_cast<bool>(file);
    }

public:
    FlightManagementSystem()
    {
        root = nullptr;
    }

    Node* insert(int key)
    {
        Node* z = new Node(key);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr)
        {
            y = x;
            if (z->FlightID < x->FlightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->FlightID < y->FlightID)
            y->left = z;
        else
            y->right = z;

        return z;
    }

    Node* searchFlight(int FlightID)
    {
        Node* x = root;

        while (x != nullptr && x->FlightID != FlightID)
        {
            if (FlightID < x->FlightID)
                x = x->left;
            else
                x = x->right;
        }
        return x;
    }

    int timeToMinutes(int time) const
{
    int hours = time / 100;
    int minutes = time % 100;

    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59)
    {
        cout << "Enter a valid time in HHMM format." << endl;
        return -1;
    }

    return hours * 60 + minutes;
}

    int CalculateDuration(int departureTime, int arrivalTime) const
    {
        int departure = timeToMinutes(departureTime);
        int arrival = timeToMinutes(arrivalTime);

        if (departure == -1 || arrival == -1)
            return -1;

        if (arrival < departure)
            arrival += 24 * 60;

        return arrival - departure;
    }

    int CalculateDelayETA(
        int departureTime, int durationMinutes, int delayMinutes) const
    {
        int departure = timeToMinutes(departureTime);

        if (departure == -1 || durationMinutes < 0 || delayMinutes < 0)
            return -1;

        int eta = (departure + durationMinutes + delayMinutes) % (24 * 60);
        return (eta / 60) * 100 + (eta % 60);
    }

    void PrintTime(int time) const
    {
        int hours = time / 100;
        int minutes = time % 100;

        if (hours < 10)
            cout << '0';
        cout << hours << ':';

        if (minutes < 10)
            cout << '0';
        cout << minutes;
    }

    void AddFlight(int FlightID)
    {
        if (FlightID <= 0 || searchFlight(FlightID) != nullptr)
        {
            cout << "Invalid or duplicate Flight ID." << endl;
            return;
        }

        string source;
        string destination;
        string airline;
        int ticketPrice;
        int departureTime;
        int arrivalTime;

        cout << "Enter flight source: ";
        cin >> source;

        cout << "Enter flight destination: ";
        cin >> destination;

        cout << "Enter ticket price: ";
        cin >> ticketPrice;

        cout << "Enter airline: ";
        cin >> airline;

        cout << "Enter departure time (HHMM): ";
        cin >> departureTime;
        if (timeToMinutes(departureTime) == -1)
            return;

        cout << "Enter arrival time (HHMM): ";
        cin >> arrivalTime;
        if (timeToMinutes(arrivalTime) == -1)
            return;

        int duration = CalculateDuration(departureTime, arrivalTime);

        if (duration == -1 || ticketPrice < 0)
        {
            cout << "Invalid time or ticket price." << endl;
            return;
        }

        Node* flight = insert(FlightID);
        flight->Source = source;
        flight->Destination = destination;
        flight->Airline = airline;
        flight->DepartureTime = departureTime;
        flight->ArrivalTime = arrivalTime;
        flight->TicketPrice = ticketPrice;
        flight->Status = "Scheduled";
        flight->DurationHours = duration / 60.0;
        flight->DelayMinutes = 0;
        flight->PriorityScore = 100;

        if (saveFlights())
            cout << "Flight saved to output.txt in inorder." << endl;
    }

    void LoadFlights()
    {
        ifstream file("output.txt");

        if (!file)
        {
            cout << "output.txt not found." << endl;
            return;
        }

        string line;

        while (getline(file, line))
        {
            int id;
            int departureTime;
            int arrivalTime;
            int ticketPrice;
            int delayMinutes = 0;
            double durationHours = 0;

            string source;
            string destination;
            string airline;
            string status;

            stringstream record(line);

            if (!(record >> id >> source >> destination >> airline
                         >> departureTime >> arrivalTime >> ticketPrice >> status))
                continue;

            record >> durationHours >> delayMinutes;

            if (id <= 0 || ticketPrice < 0 ||
                timeToMinutes(departureTime) == -1 ||
                timeToMinutes(arrivalTime) == -1)
                continue;

            if (searchFlight(id) != nullptr)
            {
                cout << "Duplicate flight ID: " << id << endl;
                continue;
            }

            int duration = CalculateDuration(departureTime, arrivalTime);
            if (duration == -1)
                continue;

            if (status != "Scheduled" && status != "Delayed" &&
                status != "Cancelled" && status != "Emergency")
                status = "Scheduled";

            if (delayMinutes < 0 || delayMinutes > 99)
                delayMinutes = 0;

            Node* flight = insert(id);
            flight->Source = source;
            flight->Destination = destination;
            flight->Airline = airline;
            flight->DepartureTime = departureTime;
            flight->ArrivalTime = arrivalTime;
            flight->TicketPrice = ticketPrice;
            flight->Status = status;
            flight->DurationHours = duration / 60.0;
            flight->DelayMinutes = delayMinutes;
        }
    }

    void cancelFlight(int FlightID)
    {
        Node* z = searchFlight(FlightID);

        if (z == nullptr)
        {
            cout << "Flight ID not found." << endl;
            return;
        }

        if (z->left == nullptr)
            transplant(z, z->right);
        else if (z->right == nullptr)
            transplant(z, z->left);
        else
        {
            Node* y = minimum(z->right);

            if (y->p != z)
            {
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->p = y;
        }

        delete z;

        if (saveFlights())
            cout << "Flight cancelled and output.txt updated." << endl;
    }

    void displayFlights() const
    {
        cout << "Flight IDs in order: ";
        displayInorder(root);
        cout << endl;
    }

    void CalculateDurationForFlight()
    {
        int flightID;
        cout << "Enter Flight ID: ";
        cin >> flightID;

        Node* flight = searchFlight(flightID);

        if (flight == nullptr)
        {
            cout << "Flight not found." << endl;
            return;
        }

        int duration = CalculateDuration(
            flight->DepartureTime, flight->ArrivalTime);

        if (duration == -1)
        {
            cout << "This flight has invalid departure or arrival times." << endl;
            return;
        }

        cout << "Duration: " << duration / 60 << " hours "
             << duration % 60 << " minutes." << endl;
    }

    void updateStatus(int flightID)
    {
        Node* flight = searchFlight(flightID);

        if (flight == nullptr)
        {
            cout << "Flight not found." << endl;
            return;
        }

        int delayMinutes;
        cout << "Enter delay minutes (1-99): ";
        cin >> delayMinutes;


        int duration = CalculateDuration(
            flight->DepartureTime, flight->ArrivalTime);

        if (duration == -1)
        {
            cout << "This flight has invalid times." << endl;
            return;
        }

        int eta = CalculateDelayETA(
            flight->DepartureTime, duration, delayMinutes);

        if (eta == -1)
        {
            cout << "Could not calculate ETA." << endl;
            return;
        }

        flight->Status = "Delayed";
        flight->DelayMinutes = delayMinutes;
        flight->PriorityScore = 200 + delayMinutes;

        if (!saveFlights())
        {
            cout << "The status changed, but output.txt could not be updated." << endl;
            return;
        }

        cout << "Flight status updated and saved." << endl;
        cout << "New ETA: ";
        PrintTime(eta);
        cout << endl;
    }

    void TicketType()
    {
        int flightID;
        int choice;

        cout << "Enter flight ID: ";
        cin >> flightID;

        Node* flight = searchFlight(flightID);

        if (flight == nullptr)
        {
            cout << "Flight not found." << endl;
            return;
        }

        cout << "Choose ticket type: 1. Economy  2. Business: ";
        cin >> choice;

        if (choice == 1)
            cout << "Your ticket price is: " << flight->TicketPrice << endl;
        else if (choice == 2)
        {
            int businessPrice =
                flight->TicketPrice + (flight->TicketPrice * 20 / 100);
            cout << "Your business ticket price is: "
                 << businessPrice << endl;
        }
        else
            cout << "Invalid ticket type." << endl;
    }
};

int main()
{
    FlightManagementSystem Flight;
    Flight.LoadFlights();

    int choice;
    int flightID;

    do
    {
        cout << "===== FLIGHT MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add new flight" << endl;
        cout << "2. Search by flight ID" << endl;
        cout << "3. Cancel bu flight ID" << endl;
        cout << "4. Display all flight IDs" << endl;
        cout << "5. Calculate duration by flight" << endl;
        cout << "6. Choose ticket type" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter the flight ID: ";
            cin >> flightID;
            Flight.AddFlight(flightID);
            break;

        case 2:
            cout << "Enter the flight ID to search: ";
            cin >> flightID;

            if (Flight.searchFlight(flightID) != nullptr)
                cout << "Flight found." << endl;
            else
                cout << "Flight not found." << endl;
            break;

        case 3:
        {
           Flight.cancelFlight(flightID);
            break;
        }

        case 4:
            Flight.displayFlights();
            break;

        case 5:
            Flight.CalculateDurationForFlight();
            break;

        case 6:
            Flight.TicketType();
            break;

        case 0:
            cout << "Exit" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
