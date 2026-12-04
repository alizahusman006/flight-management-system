#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype>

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
        PriorityScore = 100;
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
        ofstream file("flights.txt");

        if (!file)
        {
            cout << "Could not update flights.txt." << endl;
            return false;
        }

        saveInorder(root, file);
        file.close();

        return static_cast<bool>(file);
    }

    void addAirportName(const string& name, string names[], int& count, int maxCount) const
    {
        if (name.empty() || count >= maxCount)
            return;

        for (int i = 0; i < count; i++)
        {
            if (names[i] == name)
                return;
        }

        names[count++] = name;
    }

    void collectAirports(Node* x, string names[], int& count, int maxCount) const
    {
        if (x != nullptr)
        {
            collectAirports(x->left, names, count, maxCount);
            addAirportName(x->Source, names, count, maxCount);
            addAirportName(x->Destination, names, count, maxCount);
            collectAirports(x->right, names, count, maxCount);
        }
    }

public:
    FlightManagementSystem()
    {
        root = nullptr;
    }

    bool isEmpty() const
    {
        return root == nullptr;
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
            cout << "Flight saved to flights.txt in inorder." << endl;
    }

     void LoadFlights()
    {
        ifstream file("flights.txt");

        if (!file)
        {
            cout << "flights.txt not found." << endl;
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
            int priorityScore = 100;
            double durationHours = 0;
            string source;
            string destination;
            string airline;
            string status;

            stringstream record(line);

            if (!(record >> id >> source >> destination >> airline
                         >> departureTime >> arrivalTime >> ticketPrice >> status))
                continue;

            record >> durationHours >> delayMinutes >> priorityScore;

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

            int baseScore = 100;
            if (status == "Delayed")
                baseScore = 200;
            else if (status == "Emergency")
                baseScore = 300;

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
            flight->PriorityScore = baseScore + delayMinutes;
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
            cout << "Flight cancelled and flights.txt updated." << endl;
    }

    void displayFlights() const
    {
        if (root == nullptr)
        {
            cout << "No flights have been added." << endl;
            return;
        }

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

    // Fills names[] with every distinct airport that appears in the BST.
    int GetAirports(string names[], int maxCount) const
    {
        int count = 0;
        collectAirports(root, names, count, maxCount);
        return count;
    }

    bool updateDetails(const Flight& updatedFlight)
    {
        Node* node = searchFlight(updatedFlight.FlightID);
        if (node == nullptr)
            return false;

        node->Source = updatedFlight.Source;
        node->Destination = updatedFlight.Destination;
        node->Airline = updatedFlight.Airline;
        node->DepartureTime = updatedFlight.DepartureTime;
        node->ArrivalTime = updatedFlight.ArrivalTime;
        node->DurationHours = updatedFlight.DurationHours;
        node->TicketPrice = updatedFlight.TicketPrice;
        node->Status = updatedFlight.Status;
        node->DelayMinutes = updatedFlight.DelayMinutes;
        node->PriorityScore = updatedFlight.PriorityScore;
        return saveFlights();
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

struct Edge
{
    int FlightID;
    int To;
    Edge* next;
};

class AirportNetwork
{
private:
    static const int MAX_AIRPORTS = 200;
    static const int MAX_LEGS = 4;
    static const int MAX_ROUTES = 500;

    struct Route
    {
        int airports[MAX_LEGS + 1];
        int flights[MAX_LEGS];
        int legs;
        int fare;
    };

    string airportName[MAX_AIRPORTS];
    Edge* adj[MAX_AIRPORTS];
    int airportCount;
    int edgeCount;
    FlightManagementSystem& database;

    string lowerCase(const string& text) const
    {
        string result = text;
        for (size_t i = 0; i < result.size(); i++)
            result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
        return result;
    }

    int getIndex(const string& name) const
    {
        string wanted = lowerCase(name);
        for (int i = 0; i < airportCount; i++)
        {
            if (lowerCase(airportName[i]) == wanted)
                return i;
        }
        return -1;
    }

    int getOrCreateIndex(const string& name)
    {
        int index = getIndex(name);
        if (index != -1)
            return index;

        if (airportCount >= MAX_AIRPORTS)
            return -1;

        airportName[airportCount] = name;
        adj[airportCount] = nullptr;
        airportCount++;
        return airportCount - 1;
    }

    int askAirport(const string& prompt) const
    {
        string name;
        cout << prompt;
        cin >> name;

        int index = getIndex(name);
        if (index == -1)
            cout << "Airport \"" << name << "\" not found in the network." << endl;

        return index;
    }

    int fareOf(int flightID) const
    {
        Node* node = database.searchFlight(flightID);
        if (node == nullptr)
            return 0;
        return node->TicketPrice;
    }

    // BFS from source. d[v] = legs from the source (-1 if unreachable),
    // parent[v] = airport visited before v, via[v] = Flight ID used to reach v.
    // bfsQueue is an array queue; it also records the order airports are visited.
    void bfs(int source, int d[], int parent[], int via[],
             int bfsQueue[], int& queueSize) const
    {
        for (int i = 0; i < airportCount; i++)
        {
            d[i] = -1;
            parent[i] = -1;
            via[i] = -1;
        }

        int head = 0;
        queueSize = 0;

        d[source] = 0;
        bfsQueue[queueSize++] = source;

        while (head < queueSize)
        {
            int u = bfsQueue[head++];

            for (Edge* e = adj[u]; e != nullptr; e = e->next)
            {
                int v = e->To;
                if (d[v] == -1)
                {
                    d[v] = d[u] + 1;
                    parent[v] = u;
                    via[v] = e->FlightID;
                    bfsQueue[queueSize++] = v;
                }
            }
        }
    }

    // DFS with backtracking: records every route of at most MAX_LEGS legs
    // that stops at the destination and never repeats an airport.
    void dfs(int u, int destination, int legs, bool onPath[],
             int pathAirports[], int pathFlights[],
             Route routes[], int& routeCount) const
    {
        if (u == destination)
        {
            if (routeCount < MAX_ROUTES)
            {
                Route& route = routes[routeCount++];
                route.legs = legs;
                route.fare = 0;

                for (int k = 0; k <= legs; k++)
                    route.airports[k] = pathAirports[k];

                for (int k = 0; k < legs; k++)
                {
                    route.flights[k] = pathFlights[k];
                    route.fare += fareOf(pathFlights[k]);
                }
            }
            return;
        }

        if (legs == MAX_LEGS)
            return;

        for (Edge* e = adj[u]; e != nullptr; e = e->next)
        {
            if (onPath[e->To])
                continue;

            onPath[e->To] = true;
            pathAirports[legs + 1] = e->To;
            pathFlights[legs] = e->FlightID;

            dfs(e->To, destination, legs + 1, onPath,
                pathAirports, pathFlights, routes, routeCount);

            onPath[e->To] = false;
        }
    }

public:
    AirportNetwork(FlightManagementSystem& flightDatabase)
        : airportCount(0),
          edgeCount(0),
          database(flightDatabase)
    {
        for (int i = 0; i < MAX_AIRPORTS; i++)
            adj[i] = nullptr;
    }

    ~AirportNetwork()
    {
        for (int i = 0; i < MAX_AIRPORTS; i++)
        {
            Edge* current = adj[i];
            while (current != nullptr)
            {
                Edge* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    // Every airport in the BST is a vertex, even if none of its flights
    // is currently in the heap.
    void AddAirportsFromBST()
    {
        string names[MAX_AIRPORTS];
        int count = database.GetAirports(names, MAX_AIRPORTS);

        for (int i = 0; i < count; i++)
            getOrCreateIndex(names[i]);
    }

    // One directed edge per heap flight, kept in ascending Flight ID order.
    bool addEdge(int flightID)
    {
        Node* node = database.searchFlight(flightID);
        if (node == nullptr)
            return false;

        int from = getOrCreateIndex(node->Source);
        int to = getOrCreateIndex(node->Destination);
        if (from == -1 || to == -1)
        {
            cout << "The airport network is full." << endl;
            return false;
        }

        Edge* previous = nullptr;
        Edge* current = adj[from];
        while (current != nullptr && current->FlightID < flightID)
        {
            previous = current;
            current = current->next;
        }

        if (current != nullptr && current->FlightID == flightID)
            return false;

        Edge* edge = new Edge;
        edge->FlightID = flightID;
        edge->To = to;
        edge->next = current;

        if (previous == nullptr)
            adj[from] = edge;
        else
            previous->next = edge;

        edgeCount++;
        return true;
    }

    bool removeEdge(int flightID)
    {
        for (int i = 0; i < airportCount; i++)
        {
            Edge* previous = nullptr;
            Edge* current = adj[i];

            while (current != nullptr && current->FlightID != flightID)
            {
                previous = current;
                current = current->next;
            }

            if (current != nullptr)
            {
                if (previous == nullptr)
                    adj[i] = current->next;
                else
                    previous->next = current->next;

                delete current;
                edgeCount--;
                return true;
            }
        }

        return false;
    }

    void DisplayNetwork() const
    {
        if (airportCount == 0)
        {
            cout << "The airport network is empty." << endl;
            return;
        }

        cout << "===== AIRPORT NETWORK =====" << endl;
        for (int i = 0; i < airportCount; i++)
        {
            cout << airportName[i] << " -> ";

            if (adj[i] == nullptr)
                cout << "(no outgoing flights)";

            for (Edge* e = adj[i]; e != nullptr; e = e->next)
            {
                cout << e->FlightID << " (" << airportName[e->To] << ")";
                if (e->next != nullptr)
                    cout << ", ";
            }
            cout << endl;
        }

        cout << "Airports: " << airportCount
             << " | Flights (edges): " << edgeCount << endl;
    }

    void ReachableAirports() const
    {
        int source = askAirport("Enter source airport: ");
        if (source == -1)
            return;

        int d[MAX_AIRPORTS];
        int parent[MAX_AIRPORTS];
        int via[MAX_AIRPORTS];
        int bfsQueue[MAX_AIRPORTS];
        int queueSize;

        bfs(source, d, parent, via, bfsQueue, queueSize);

        if (queueSize == 1)
        {
            cout << "No airports are reachable from "
                 << airportName[source] << "." << endl;
            return;
        }

        cout << "Airports reachable from " << airportName[source] << ":" << endl;
        for (int k = 1; k < queueSize; k++)
        {
            int v = bfsQueue[k];
            cout << "  " << airportName[v] << " (" << d[v]
                 << (d[v] == 1 ? " leg)" : " legs)") << endl;
        }
    }

    void FewestLegRoute() const
    {
        int source = askAirport("Enter source airport: ");
        if (source == -1)
            return;

        int destination = askAirport("Enter destination airport: ");
        if (destination == -1)
            return;

        if (source == destination)
        {
            cout << "Source and destination are the same airport." << endl;
            return;
        }

        int d[MAX_AIRPORTS];
        int parent[MAX_AIRPORTS];
        int via[MAX_AIRPORTS];
        int bfsQueue[MAX_AIRPORTS];
        int queueSize;

        bfs(source, d, parent, via, bfsQueue, queueSize);

        if (d[destination] == -1)
        {
            cout << "No route from " << airportName[source]
                 << " to " << airportName[destination] << "." << endl;
            return;
        }

        // Walk back from the destination to the source (no recursion).
        int routeAirports[MAX_AIRPORTS];
        int routeFlights[MAX_AIRPORTS];
        int count = 0;

        int v = destination;
        while (v != source)
        {
            routeAirports[count] = v;
            routeFlights[count] = via[v];
            count++;
            v = parent[v];
        }

        // Display from source to destination.
        cout << "Fewest-leg route from " << airportName[source]
             << " to " << airportName[destination] << ":" << endl;

        cout << "Airports: " << airportName[source];
        for (int k = count - 1; k >= 0; k--)
            cout << " -> " << airportName[routeAirports[k]];
        cout << endl;

        int totalFare = 0;
        cout << "Flights: ";
        for (int k = count - 1; k >= 0; k--)
        {
            cout << routeFlights[k];
            if (k > 0)
                cout << ", ";
            totalFare += fareOf(routeFlights[k]);
        }
        cout << endl;

        cout << "Legs: " << d[destination] << endl;
        cout << "Total fare: " << totalFare << " PKR" << endl;
    }

    void AllRoutes() const
    {
        int source = askAirport("Enter source airport: ");
        if (source == -1)
            return;

        int destination = askAirport("Enter destination airport: ");
        if (destination == -1)
            return;

        if (source == destination)
        {
            cout << "Source and destination are the same airport." << endl;
            return;
        }

        Route routes[MAX_ROUTES];
        int routeCount = 0;

        bool onPath[MAX_AIRPORTS];
        for (int i = 0; i < MAX_AIRPORTS; i++)
            onPath[i] = false;

        int pathAirports[MAX_LEGS + 1];
        int pathFlights[MAX_LEGS];

        onPath[source] = true;
        pathAirports[0] = source;

        dfs(source, destination, 0, onPath, pathAirports, pathFlights,
            routes, routeCount);

        if (routeCount == 0)
        {
            cout << "No route from " << airportName[source] << " to "
                 << airportName[destination] << " within " << MAX_LEGS
                 << " legs." << endl;
            return;
        }

        int lowestFare = routes[0].fare;
        for (int i = 1; i < routeCount; i++)
        {
            if (routes[i].fare < lowestFare)
                lowestFare = routes[i].fare;
        }

        cout << "All routes from " << airportName[source] << " to "
             << airportName[destination] << " (maximum " << MAX_LEGS
             << " legs):" << endl;

        for (int i = 0; i < routeCount; i++)
        {
            const Route& route = routes[i];

            cout << "Route " << i + 1 << ": ";
            for (int k = 0; k <= route.legs; k++)
            {
                cout << airportName[route.airports[k]];
                if (k < route.legs)
                    cout << " -> ";
            }

            cout << " | Flights: ";
            for (int k = 0; k < route.legs; k++)
            {
                cout << route.flights[k];
                if (k < route.legs - 1)
                    cout << ", ";
            }

            cout << " | Legs: " << route.legs
                 << " | Fare: " << route.fare << " PKR";

            if (route.fare == lowestFare)
                cout << "  <-- LOWEST FARE";

            cout << endl;
        }

        cout << "Total routes found: " << routeCount << endl;
        if (routeCount == MAX_ROUTES)
            cout << "Only the first " << MAX_ROUTES << " routes are shown." << endl;
    }
};

class RunwayCommand
{
private:
    Flight A[101];
    int heapSize;
    FlightManagementSystem& database;
    AirportNetwork& network;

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

    Flight copyFromBST(const Node* node) const
    {
        Flight flight;
        flight.FlightID = node->FlightID;
        flight.Source = node->Source;
        flight.Destination = node->Destination;
        flight.Airline = node->Airline;
        flight.DepartureTime = node->DepartureTime;
        flight.ArrivalTime = node->ArrivalTime;
        flight.DurationHours = node->DurationHours;
        flight.TicketPrice = node->TicketPrice;
        flight.Status = node->Status;
        flight.DelayMinutes = node->DelayMinutes;
        flight.PriorityScore = node->PriorityScore;
        return flight;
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

    // Removes a flight from the heap and its edge from the network.
    // The BST record is not touched. Returns false if it is not in the heap.
    bool RemoveFromHeap(int flightID)
    {
        int i = 1;
        while (i <= heapSize && A[i].FlightID != flightID)
            i++;

        if (i > heapSize)
            return false;

        A[i] = A[heapSize];
        heapSize--;

        BuildHeap(A, heapSize, heapSize);
        network.removeEdge(flightID);
        return true;
    }

    bool saveQueue() const
    {
        ofstream file("priority_flights.txt");
        if (!file)
        {
            cout << "Could not update priority_flights.txt." << endl;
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
RunwayCommand(FlightManagementSystem& flightDatabase, AirportNetwork& airportNetwork)
    : heapSize(0),
      database(flightDatabase),
      network(airportNetwork)
{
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
        ifstream file("priority_flights.txt");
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
                cout << "Skipped an invalid flight record in priority_flights.txt." << endl;
                continue;
            }

            // Read the stored score if present; it is recalculated below.
            record >> flight.PriorityScore;

            if (heapSize >= 100)
            {
                cout << "Queue is full; remaining saved flights were not loaded." << endl;
                break;
            }

            Node* master = database.searchFlight(flight.FlightID);

            bool duplicate = false;
            for (int i = 1; i <= heapSize; i++)
            {
                if (A[i].FlightID == flight.FlightID)
                    duplicate = true;
            }

            if (flight.FlightID <= 0 || duplicate || master == nullptr ||
                flight.DelayMinutes < 0 || flight.DelayMinutes > 99)
            {
                cout << "Skipped an invalid flight record in priority_flights.txt." << endl;
                continue;
            }

            if (flight.Status != "Scheduled" &&
                flight.Status != "Delayed" &&
                flight.Status != "Emergency")
            {
                cout << "Skipped a flight with an invalid status in priority_flights.txt." << endl;
                continue;
            }

            if (flight.Status == "Scheduled" &&
                flight.DelayMinutes != 0)
            {
                cout << "Skipped a Scheduled flight with a nonzero delay." << endl;
                continue;
            }

            flight.Source = master->Source;
            flight.Destination = master->Destination;
            flight.Airline = master->Airline;
            flight.DepartureTime = master->DepartureTime;
            flight.ArrivalTime = master->ArrivalTime;
            flight.DurationHours = master->DurationHours;
            flight.TicketPrice = master->TicketPrice;
            flight.PriorityScore = calculatePriority(flight);

            A[++heapSize] = flight;
        }

        BuildHeap(A, heapSize, heapSize);
    }

    void RegisterFlight()
    {
        if (database.isEmpty())
        {
            cout << "Add a flight to the BST before registering one in the departure queue." << endl;
            return;
        }

        if (heapSize >= 100)
        {
            cout << "The departure queue is full." << endl;
            return;
        }

        int flightID;
        cout << "Enter Flight ID: ";
        cin >> flightID;

        if (flightID <= 0)
        {
            cout << "Invalid Flight ID." << endl;
            return;
        }

        Node* node = database.searchFlight(flightID);
        if (node == nullptr)
        {
            cout << "Flight not found in the BST." << endl;
            return;
        }

        for (int i = 1; i <= heapSize; i++)
        {
            if (A[i].FlightID == flightID)
            {
                cout << "Flight is already in the departure queue." << endl;
                return;
            }
        }

        if (node->Status != "Scheduled" && node->Status != "Delayed")
        {
            cout << "Only Scheduled or Delayed flights can be registered." << endl;
            return;
        }

             if (node->Status == "Scheduled" && node->DelayMinutes != 0)
        {
            cout << "The flight has an invalid delay value." << endl;
            return;
        }

        Flight flight = copyFromBST(node);
        flight.PriorityScore = calculatePriority(flight);
        MaxHeapInsert(A, heapSize, flight);

        bool wasRegistered = false;
        for (int i = 1; i <= heapSize; i++)
        {
            if (A[i].FlightID == flightID)
                wasRegistered = true;
        }

        if (wasRegistered)
            network.addEdge(flightID);

        if (wasRegistered && saveQueue())
            cout << "Flight registered and saved to priority_flights.txt. Score: "   << flight.PriorityScore << endl;
    }

    void RemoveFlightForCancellation(int flightID)
    {
        if (RemoveFromHeap(flightID))
            saveQueue();
    }

    void ClearFlightByID()
    {
        if (heapSize == 0)
        {
            cout << "The departure queue is empty." << endl;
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

        Flight cleared = A[i];
        RemoveFromHeap(flightID);
        // The flight remains in the Module 1 BST.
        if (saveQueue())
        {
            cout << "Flight cleared for takeoff and priority_flights.txt updated: ";
            printFlight(cleared);
        }
    }

    // Builds the graph from the BST airports and the flights now in the heap.
    void BuildNetwork()
    {
        network.AddAirportsFromBST();
        for (int i = 1; i <= heapSize; i++)
            network.addEdge(A[i].FlightID);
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
        network.removeEdge(cleared.FlightID);
        // The flight remains in the Module 1 BST.
        if (saveQueue())
        {
            cout << "Flight cleared for takeoff and priority_flights.txt updated: ";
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
        if (i == 0)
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

        int duration = database.CalculateDuration(
            updated.DepartureTime, updated.ArrivalTime);
        if (duration == -1)
        {
            cout << "Could not calculate ETA because the flight times are invalid." << endl;
            return;
        }

        int eta = database.CalculateDelayETA(
            updated.DepartureTime, duration, updated.DelayMinutes);
        if (eta == -1)
        {
            cout << "Could not calculate ETA." << endl;
            return;
        }

        increaseKey(A, i, updated);
        database.updateDetails(updated);

        if (saveQueue())
        {
            cout << "Emergency declared and saved. New score: "
                 << updated.PriorityScore << endl;
            cout << "New ETA: ";
            database.PrintTime(eta);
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
        if (i == 0)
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

        int duration = database.CalculateDuration(
            updated.DepartureTime, updated.ArrivalTime);
        if (duration == -1)
        {
            cout << "Could not calculate ETA because the flight times are invalid." << endl;
            return;
        }

        int eta = database.CalculateDelayETA(
            updated.DepartureTime, duration, updated.DelayMinutes);
        if (eta == -1)
        {
            cout << "Could not calculate ETA." << endl;
            return;
        }

        increaseKey(A, i, updated);
        database.updateDetails(updated);

        if (saveQueue())
        {
            cout << "Delay updated and saved. Total delay: " << updated.DelayMinutes
                 << " minutes; new score: " << updated.PriorityScore << endl;
            cout << "New ETA: ";
            database.PrintTime(eta);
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
    FlightManagementSystem Flight;
    Flight.LoadFlights();
    AirportNetwork network(Flight);
    RunwayCommand runway(Flight, network);
    runway.LoadQueue();
    runway.BuildNetwork();

    int choice;
    int flightID;

    do
    {
        cout << "===== FLIGHT MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add new flight" << endl;
        cout << "2. Search by flight ID" << endl;
        cout << "3. Cancel flight" << endl;
        cout << "4. Display all flight IDs" << endl;
        cout << "5. Calculate duration by flight" << endl;
        cout << "6. Choose ticket type" << endl;
        cout << "7. Register flight in departure queue" << endl;
        cout << "8. View next flight" << endl;
        cout << "9. Clear next flight for takeoff" << endl;
        cout << "10. Declare Emergency" << endl;
        cout << "11. Report delay in departure queue" << endl;
        cout << "12. Display departure board" << endl;
        cout << "13. Clear a specific flight by ID" << endl;
        cout << "14. Display airport network" << endl;
        cout << "15. Reachable airports (BFS)" << endl;
        cout << "16. Fewest-leg route (BFS)" << endl;
        cout << "17. All routes (DFS)" << endl;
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
           cout << "Enter Flight ID: ";
           cin >> flightID;

          runway.RemoveFlightForCancellation(flightID);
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

        case 7:
            runway.RegisterFlight();
            break;

        case 8:
            runway.ViewNextFlight();
            break;

        case 9:
            runway.ClearNextFlight();
            break;

        case 10:
            runway.DeclareEmergency();
            break;

        case 11:
            runway.ReportDelay();
            break;

        case 12:
            runway.DisplayBoard();
            break;

        case 13:
            runway.ClearFlightByID();
            break;

        case 14:
            network.DisplayNetwork();
            break;

        case 15:
            network.ReachableAirports();
            break;

        case 16:
            network.FewestLegRoute();
            break;

        case 17:
            network.AllRoutes();
            break;

        case 0:
            runway.SaveQueueOnExit();
            cout << "Exit" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}