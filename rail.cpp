#include <iostream>
#include <string>
using namespace std;

// Ticket Class
class Ticket
{
public:
    int pnr;
    string passengerName;
    string source;
    string destination;
    int seatNumber;

    void display()
    {
        cout << "\n----------------------------";
        cout << "\nPNR           : " << pnr;
        cout << "\nPassenger Name: " << passengerName;
        cout << "\nSource        : " << source;
        cout << "\nDestination   : " << destination;
        cout << "\nSeat Number   : " << seatNumber;
        cout << "\n----------------------------\n";
    }
};

// Function to check whether seat is already booked
bool isSeatBooked(Ticket ticket[], int count, int seat)
{
    for (int i = 0; i < count; i++)
    {
        if (ticket[i].seatNumber == seat)
        {
            return true;
        }
    }
    return false;
}

// Function to check duplicate passenger booking
bool isDuplicatePassenger(Ticket ticket[],
                          int count,
                          string name,
                          string source,
                          string destination)
{
    for (int i = 0; i < count; i++)
    {
        if (ticket[i].passengerName == name &&
            ticket[i].source == source &&
            ticket[i].destination == destination)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    const int MAX_TICKET = 7;

    Ticket ticket[MAX_TICKET];

    int count = 0;

    // Starting PNR
    int pnr_counter = 10000001;

    cout << "\n====================================";
    cout << "\n  WELCOME TO INDIAN RAILWAY SYSTEM";
    cout << "\n====================================\n";

    while (true)
    {
        cout << "\n1. Book Ticket";
        cout << "\n2. Show Tickets";
        cout << "\n3. Exit";
        cout << "\nEnter Choice : ";

        int choice;
        cin >> choice;
        cin.ignore();

        // BOOK TICKET
        if (choice == 1)
        {
            if (count >= MAX_TICKET)
            {
                cout << "\nSorry! All tickets are booked.\n";
                continue;
            }

            Ticket temp;

            cout << "\nEnter Passenger Name : ";
            getline(cin, temp.passengerName);

            cout << "Enter Source Station : ";
            getline(cin, temp.source);

            cout << "Enter Destination Station : ";
            getline(cin, temp.destination);

            // Check duplicate passenger
            if (isDuplicatePassenger(ticket,
                                     count,
                                     temp.passengerName,
                                     temp.source,
                                     temp.destination))
            {
                cout << "\nPassenger already booked on this route!\n";
                continue;
            }

            cout << "Enter Seat Number : ";
            cin >> temp.seatNumber;
            cin.ignore();

            // Check duplicate seat
            if (isSeatBooked(ticket,
                             count,
                             temp.seatNumber))
            {
                cout << "\nSeat Number "
                     << temp.seatNumber
                     << " is already booked!\n";
                continue;
            }

            // Assign unique PNR
            temp.pnr = pnr_counter++;

            // Save ticket
            ticket[count] = temp;
            count++;

            cout << "\nTicket Booked Successfully!";
            cout << "\nYour PNR Number is : "
                 << temp.pnr << "\n";
        }

        // SHOW TICKETS
        else if (choice == 2)
        {
            if (count == 0)
            {
                cout << "\nNo tickets booked yet.\n";
            }
            else
            {
                cout << "\n========== BOOKED TICKETS ==========\n";

                for (int i = 0; i < count; i++)
                {
                    ticket[i].display();
                }
            }
        }

        // EXIT
        else if (choice == 3)
        {
            cout << "\nThank You For Using Indian Railway System.\n";
            break;
        }

        // INVALID CHOICE
        else
        {
            cout << "\nInvalid Choice! Please Try Again.\n";
        }
    }

    return 0;
}