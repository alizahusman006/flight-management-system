#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

struct Flight
{
    int FlightID = 0;
    string Source;
    string Destination;
    string Airline;
    int DepartureTime = 0;
    int ArrivalTime = 0;
    double DurationHours = 0;
    int TicketPrice = 0;
    string Status = "Scheduled";
    int DelayMinutes = 0;
    int PriorityScore = 100;
};

class RunwayCommand
{
private:
    Flight A[101];
    int heapSize;

    int basePriority(const string& status) const
    {
        if (status == "Emergency")
            return 300;
        if (status == "Delayed")
            return 200;
        return 100;
    }

    int calculatePriority(const Flight& flight) const
    {
        return basePriority(flight.Status) + flight.DelayMinutes;
    }

    bool hasHigherPriority(const Flight& a, const Flight& b) const
    {
        if (a.PriorityScore != b.PriorityScore)
            return a.PriorityScore > b.PriorityScore;

        if (a.DepartureTime != b.DepartureTime)
            return a.DepartureTime < b.DepartureTime;

        return a.FlightID < b.FlightID;
    }

    bool validTime(int time) const
    {
        int hours = time / 100;
        int minutes = time % 100;
        return hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59;
    }

    // Stand-ins for the Module 1 time helpers (the integrated code calls
    // these on the BST database object).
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

    void printFlight(const Flight& flight) const
    {
        cout << "Flight ID: " << flight.FlightID
             << " | Destination: " << flight.Destination
             << " | Airline: " << flight.Airline
             << " | Departure: " << flight.DepartureTime
             << " | Status: " << flight.Status
             << " | Delay: " << flight.DelayMinutes << " minutes"
             << " | Score: " << flight.PriorityScore << endl;
    }

    bool saveQueue() const
    {
        ofstream file("runway.txt");
        if (!file)
        {
            cout << "Could not update runway.txt." << endl;
            return false;
        }

        for (int i = 1; i <= heapSize; i++)
        {
            const Flight& flight = A[i];
            file << flight.FlightID << ' '
                 << flight.Source << ' '
                 << flight.Destination << ' '
                 << flight.Airline << ' '
                 << flight.DepartureTime << ' '
                 << flight.ArrivalTime << ' '
                 << fixed << setprecision(2) << flight.DurationHours << ' '
                 << flight.TicketPrice << ' '
                 << flight.Status << ' '
                 << flight.DelayMinutes << ' '
                 << flight.PriorityScore << endl;
        }

        file.close();
        return static_cast<bool>(file);
    }

public:
    RunwayCommand()
    {
        heapSize = 0;
    }

    void Heapify(Flight A[], int i, int heapSize) const
    {
        int Left = 2 * i;
        int Right = (2 * i) + 1;
        int Largest = i;

        if (Left <= heapSize && hasHigherPriority(A[Left], A[Largest]))
            Largest = Left;
        if (Right <= heapSize && hasHigherPriority(A[Right], A[Largest]))
            Largest = Right;

        if (Largest != i)
        {
            Flight temp = A[i];
            A[i] = A[Largest];
            A[Largest] = temp;
            Heapify(A, Largest, heapSize);
        }
    }

    void BuildHeap(Flight A[], int n, int& heapSize) const
    {
        heapSize = n;
        for (int i = n / 2; i >= 1; i--)
            Heapify(A, i, heapSize);
    }

    Flight HeapMaximum(const Flight A[]) const
    {
        if (heapSize < 1)
        {
            cout << "The departure queue is empty." << endl;
        }
        return A[1];
    }

    Flight ExtractMax(Flight A[], int& heapSize) const
    {
        if (heapSize < 1)
        {
            cout << "Heap underflow." << endl;
        }

        Flight maxFlight = A[1];
        A[1] = A[heapSize];
        heapSize--;

        if (heapSize >= 1)
            Heapify(A, 1, heapSize);

        return maxFlight;
    }

    void increaseKey(Flight A[], int i, const Flight& key) const
    {
        if (hasHigherPriority(A[i], key))
        {
            cout << "New flight priority is lower than its current priority." << endl;
            return;
        }

        A[i] = key;
        while (i > 1 && hasHigherPriority(A[i], A[i / 2]))
        {
            int parent = i / 2;
            Flight temp = A[parent];
            A[parent] = A[i];
            A[i] = temp;
            i = parent;
        }
    }

    void MaxHeapInsert(Flight A[], int& heapSize, const Flight& key)
    {
        if (heapSize >= 100)
        {
            cout << "The departure queue is full." << endl;
            return;
        }

        for (int i = 1; i <= heapSize; i++)
        {
            if (A[i].FlightID == key.FlightID)
            {
                cout << "Flight is already in the departure queue." << endl;
                return;
            }
        }

        heapSize++;
        A[heapSize] = key;

        int i = heapSize;
        while (i > 1 && hasHigherPriority(A[i], A[i / 2]))
        {
            int parent = i / 2;
            Flight temp = A[parent];
            A[parent] = A[i];
            A[i] = temp;
            i = parent;
        }
    }

    void LoadQueue()
    {
        ifstream file("runway.txt");
        if (!file)
            return;

        string line;
        while (getline(file, line))
        {
            Flight flight;
            stringstream record(line);

            if (!(record >> flight.FlightID
                         >> flight.Source
                         >> flight.Destination
                         >> flight.Airline
                         >> flight.DepartureTime
                         >> flight.ArrivalTime
                         >> flight.DurationHours
                         >> flight.TicketPrice
                         >> flight.Status
                         >> flight.DelayMinutes))
            {
                cout << "Skipped an invalid flight record in runway.txt." << endl;
                continue;
            }

            // Read the stored score if present; it is recalculated below.
            record >> flight.PriorityScore;

            if (heapSize >= 100)
            {
                cout << "Queue is full; remaining saved flights were not loaded." << endl;
                break;
            }

            bool duplicate = false;
            for (int i = 1; i <= heapSize; i++)
            {
                if (A[i].FlightID == flight.FlightID)
                    duplicate = true;
            }

            if (flight.FlightID <= 0 || duplicate ||
                !validTime(flight.DepartureTime) || !validTime(flight.ArrivalTime) ||
                flight.DelayMinutes < 0 || flight.DelayMinutes > 99)
            {
                cout << "Skipped an invalid flight record in runway.txt." << endl;
                continue;
            }

            if (flight.Status != "Scheduled" &&
                flight.Status != "Delayed" &&
                flight.Status != "Emergency")
            {
                cout << "Skipped a flight with an invalid status in runway.txt." << endl;
                continue;
            }

            if (flight.Status == "Scheduled" &&
                flight.DelayMinutes != 0)
            {
                cout << "Skipped a Scheduled flight with a nonzero delay." << endl;
                continue;
            }

            flight.PriorityScore = calculatePriority(flight);

            A[++heapSize] = flight;
        }

        BuildHeap(A, heapSize, heapSize);
    }

    void RegisterFlight()
    {
        if (heapSize >= 100)
        {
            cout << "The departure queue is full." << endl;
            return;
        }

        Flight flight;
        cout << "Enter Flight ID: ";
        cin >> flight.FlightID;

        if (flight.FlightID <= 0)
        {
            cout << "Invalid Flight ID." << endl;
            return;
        }

        for (int i = 1; i <= heapSize; i++)
        {
            if (A[i].FlightID == flight.FlightID)
            {
                cout << "Flight is already in the departure queue." << endl;
                return;
            }
        }

        cout << "Enter source: ";
        cin >> flight.Source;

        cout << "Enter destination: ";
        cin >> flight.Destination;

        cout << "Enter airline: ";
        cin >> flight.Airline;

        cout << "Enter ticket price: ";
        cin >> flight.TicketPrice;
        if (flight.TicketPrice < 0)
        {
            cout << "Invalid ticket price." << endl;
            return;
        }

        cout << "Enter departure time in HHMM: ";
        cin >> flight.DepartureTime;
        if (!validTime(flight.DepartureTime))
        {
            cout << "Invalid departure time." << endl;
            return;
        }

        cout << "Enter arrival time in HHMM: ";
        cin >> flight.ArrivalTime;
        if (!validTime(flight.ArrivalTime))
        {
            cout << "Invalid arrival time." << endl;
            return;
        }

        flight.DurationHours =
            CalculateDuration(flight.DepartureTime, flight.ArrivalTime) / 60.0;
        flight.Status = "Scheduled";
        flight.DelayMinutes = 0;
        flight.PriorityScore = calculatePriority(flight);

        MaxHeapInsert(A, heapSize, flight);

        bool wasRegistered = false;
        for (int i = 1; i <= heapSize; i++)
        {
            if (A[i].FlightID == flight.FlightID)
                wasRegistered = true;
        }

        if (wasRegistered && saveQueue())
            cout << "Flight registered and saved to runway.txt. Score: "
                 << flight.PriorityScore << endl;
    }

    void ViewNextFlight() const
    {
        if (heapSize == 0)
        {
            cout << "The departure queue is empty." << endl;
            return;
        }

        cout << "Next flight: ";
        printFlight(HeapMaximum(A));
    }

    void ClearNextFlight()
    {
        if (heapSize == 0)
        {
            cout << "The departure queue is empty." << endl;
            return;
        }

        Flight cleared = ExtractMax(A, heapSize);
        if (saveQueue())
        {
            cout << "Flight cleared for takeoff and runway.txt updated: ";
            printFlight(cleared);
        }
    }

    void DeclareEmergency()
    {
        if (heapSize == 0)
        {
            cout << "No flights are waiting in the departure queue." << endl;
            return;
        }

        int flightID;
        cout << "Enter Flight ID: ";
        cin >> flightID;

        int i = 1;
        while (i <= heapSize && A[i].FlightID != flightID)
            i++;

        if (i > heapSize)
        {
            cout << "Flight not found in the departure queue." << endl;
            return;
        }

        if (A[i].Status == "Emergency")
        {
            cout << "This flight is already an Emergency." << endl;
            return;
        }

        Flight updated = A[i];
        updated.Status = "Emergency";
        updated.PriorityScore = calculatePriority(updated);

        int duration = CalculateDuration(
            updated.DepartureTime, updated.ArrivalTime);
        if (duration == -1)
        {
            cout << "Could not calculate ETA because the flight times are invalid." << endl;
            return;
        }

        int eta = CalculateDelayETA(
            updated.DepartureTime, duration, updated.DelayMinutes);
        if (eta == -1)
        {
            cout << "Could not calculate ETA." << endl;
            return;
        }

        increaseKey(A, i, updated);

        if (saveQueue())
        {
            cout << "Emergency declared and saved. New score: "
                 << updated.PriorityScore << endl;
            cout << "New ETA: ";
            PrintTime(eta);
            cout << endl;
        }
    }

    void ReportDelay()
    {
        if (heapSize == 0)
        {
            cout << "No flights are waiting in the departure queue." << endl;
            return;
        }

        int flightID;
        int addedMinutes;

        cout << "Enter Flight ID: ";
        cin >> flightID;

        int i = 1;
        while (i <= heapSize && A[i].FlightID != flightID)
            i++;

        if (i > heapSize)
        {
            cout << "Flight not found in the departure queue." << endl;
            return;
        }

        if (A[i].Status == "Emergency")
        {
            cout << "You cannot report a delay for an Emergency flight." << endl;
            return;
        }

        cout << "Enter additional delay minutes (at least 1): ";
        cin >> addedMinutes;

        if (addedMinutes < 1)
        {
            cout << "Delay must be at least 1 minute." << endl;
            return;
        }

        Flight updated = A[i];
        updated.DelayMinutes += addedMinutes;
        if (updated.DelayMinutes > 99)
        {
            cout << "Total delay cannot exceed 99 minutes." << endl;
            return;
        }
        if (updated.Status == "Scheduled")
            updated.Status = "Delayed";
        updated.PriorityScore = calculatePriority(updated);

        int duration = CalculateDuration(
            updated.DepartureTime, updated.ArrivalTime);
        if (duration == -1)
        {
            cout << "Could not calculate ETA because the flight times are invalid." << endl;
            return;
        }

        int eta = CalculateDelayETA(
            updated.DepartureTime, duration, updated.DelayMinutes);
        if (eta == -1)
        {
            cout << "Could not calculate ETA." << endl;
            return;
        }

        increaseKey(A, i, updated);

        if (saveQueue())
        {
            cout << "Delay updated and saved. Total delay: " << updated.DelayMinutes
                 << " minutes; new score: " << updated.PriorityScore << endl;
            cout << "New ETA: ";
            PrintTime(eta);
            cout << endl;
        }
    }

    void DisplayBoard() const
    {
        if (heapSize == 0)
        {
            cout << "The departure queue is empty." << endl;
            return;
        }

        Flight copy[101];
        for (int i = 1; i <= heapSize; i++)
            copy[i] = A[i];

        int copySize = heapSize;
        cout << "Position | Flight ID | Destination | Airline | Status | Score" << endl;

        for (int position = 1; position <= heapSize; position++)
        {
            Flight next = ExtractMax(copy, copySize);
            cout << position << " | " << next.FlightID << " | "
                 << next.Destination << " | " << next.Airline << " | "
                 << next.Status << " | " << next.PriorityScore << endl;
        }
    }

    void SaveQueueOnExit() const
    {
        saveQueue();
    }
};

int main()
{
    RunwayCommand runway;
    runway.LoadQueue();

    int choice;
    do
    {
        cout << "1. Register Flight"<<endl;
        cout << "2. View Next Flight"<<endl;
        cout << "3. Clear Flight for Takeoff"<<endl;
        cout << "4. Declare Emergency"<<endl;
        cout << "5. Report Flight Delay"<<endl;
        cout << "6. Display Departure Board"<<endl;
        cout << "7. Exit"<<endl;
        cout << "Enter your choice: "<<endl;
        cin >> choice;

        switch (choice)
        {
        case 1:
            runway.RegisterFlight();
            break;
        case 2:
            runway.ViewNextFlight();
            break;
        case 3:
            runway.ClearNextFlight();
            break;
        case 4:
            runway.DeclareEmergency();
            break;
        case 5:
            runway.ReportDelay();
            break;
        case 6:
            runway.DisplayBoard();
            break;
        case 7:
            runway.SaveQueueOnExit();
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 7);

    return 0;
}
