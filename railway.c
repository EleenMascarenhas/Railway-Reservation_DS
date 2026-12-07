#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 5

// Structure for passenger details
struct Passenger
{
    int bookingID;
    char name[50];
    int age;
    int seatNo;
    struct Passenger *next;
};

// Array to maintain seat availability
int seats[TOTAL_SEATS];

// Linked list for confirmed passengers
struct Passenger *confirmedHead = NULL;

// Queue for waiting list
struct Passenger *front = NULL;
struct Passenger *rear = NULL;

int nextBookingID = 101;


// Function to find an available seat
int findAvailableSeat()
{
    int i;

    for (i = 0; i < TOTAL_SEATS; i++)
    {
        if (seats[i] == 0)
        {
            return i + 1;
        }
    }

    return -1;
}


// Function to add a confirmed passenger
void addConfirmed(struct Passenger *newPassenger)
{
    struct Passenger *temp;

    newPassenger->next = NULL;

    if (confirmedHead == NULL)
    {
        confirmedHead = newPassenger;
    }
    else
    {
        temp = confirmedHead;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newPassenger;
    }
}


// Function to add passenger to waiting list
void enqueue(struct Passenger *newPassenger)
{
    newPassenger->next = NULL;

    if (front == NULL)
    {
        front = rear = newPassenger;
    }
    else
    {
        rear->next = newPassenger;
        rear = newPassenger;
    }
}


// Function to remove passenger from waiting list
struct Passenger *dequeue()
{
    struct Passenger *temp;

    if (front == NULL)
    {
        return NULL;
    }

    temp = front;
    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    temp->next = NULL;

    return temp;
}


// Function to book a ticket
void bookTicket()
{
    struct Passenger *newPassenger;
    int seat;

    newPassenger = (struct Passenger *)malloc(sizeof(struct Passenger));

    if (newPassenger == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newPassenger->bookingID = nextBookingID++;

    printf("\nEnter Passenger Name: ");
    scanf(" %49[^\n]", newPassenger->name);

    printf("Enter Passenger Age: ");
    scanf("%d", &newPassenger->age);

    if (newPassenger->age <= 0)
    {
        printf("\nInvalid age! Booking cancelled.\n");
        free(newPassenger);
        nextBookingID--;
        return;
    }

    seat = findAvailableSeat();

    if (seat != -1)
    {
        newPassenger->seatNo = seat;
        seats[seat - 1] = 1;

        addConfirmed(newPassenger);

        printf("\n========== BOOKING CONFIRMED ==========\n");
        printf("Passenger Name : %s\n", newPassenger->name);
        printf("Booking ID     : %d\n", newPassenger->bookingID);
        printf("Seat Number    : %d\n", seat);
        printf("Status         : CONFIRMED\n");
        printf("=======================================\n");
    }
    else
    {
        newPassenger->seatNo = 0;

        enqueue(newPassenger);

        printf("\n========== WAITING LIST ==========\n");
        printf("Passenger Name : %s\n", newPassenger->name);
        printf("Booking ID     : %d\n", newPassenger->bookingID);
        printf("Status         : WAITING LIST\n");
        printf("==================================\n");
    }
}


// Function to cancel a waiting-list passenger
int cancelWaitingPassenger(int id)
{
    struct Passenger *temp = front;
    struct Passenger *prev = NULL;

    while (temp != NULL)
    {
        if (temp->bookingID == id)
        {
            if (prev == NULL)
            {
                front = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            if (temp == rear)
            {
                rear = prev;
            }

            free(temp);

            return 1;
        }

        prev = temp;
        temp = temp->next;
    }

    return 0;
}


// Function to cancel a confirmed ticket
void cancelTicket()
{
    int id;
    struct Passenger *temp = confirmedHead;
    struct Passenger *prev = NULL;

    printf("\nEnter Booking ID to cancel: ");
    scanf("%d", &id);

    // Search in confirmed passengers
    while (temp != NULL)
    {
        if (temp->bookingID == id)
        {
            int cancelledSeat = temp->seatNo;

            if (prev == NULL)
            {
                confirmedHead = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            seats[cancelledSeat - 1] = 0;

            printf("\nTicket cancelled successfully!\n");
            printf("Booking ID: %d\n", id);
            printf("Seat Number: %d\n", cancelledSeat);

            free(temp);

            // Promote first waiting passenger
            if (front != NULL)
            {
                struct Passenger *waitingPassenger = dequeue();

                waitingPassenger->seatNo = cancelledSeat;
                seats[cancelledSeat - 1] = 1;

                addConfirmed(waitingPassenger);

                printf("\nWaiting list passenger promoted!\n");
                printf("Passenger Name: %s\n", waitingPassenger->name);
                printf("Booking ID: %d\n", waitingPassenger->bookingID);
                printf("New Seat Number: %d\n", cancelledSeat);
                printf("Status: CONFIRMED\n");
            }

            return;
        }

        prev = temp;
        temp = temp->next;
    }

    // If not found in confirmed list, check waiting list
    if (cancelWaitingPassenger(id))
    {
        printf("\nWaiting list booking cancelled successfully!\n");
        printf("Booking ID: %d\n", id);
        return;
    }

    printf("\nBooking ID not found!\n");
}


// Function to display confirmed passengers
void displayConfirmed()
{
    struct Passenger *temp = confirmedHead;

    printf("\n========== CONFIRMED PASSENGERS ==========\n");

    if (temp == NULL)
    {
        printf("No confirmed passengers.\n");
        return;
    }

    printf("\n%-12s %-20s %-8s %-8s\n",
           "Booking ID", "Name", "Age", "Seat");

    while (temp != NULL)
    {
        printf("%-12d %-20s %-8d %-8d\n",
               temp->bookingID,
               temp->name,
               temp->age,
               temp->seatNo);

        temp = temp->next;
    }
}


// Function to display waiting list
void displayWaitingList()
{
    struct Passenger *temp = front;
    int position = 1;

    printf("\n========== WAITING LIST ==========\n");

    if (temp == NULL)
    {
        printf("Waiting list is empty.\n");
        return;
    }

    printf("\n%-10s %-12s %-20s %-8s\n",
           "Position", "Booking ID", "Name", "Age");

    while (temp != NULL)
    {
        printf("%-10d %-12d %-20s %-8d\n",
               position,
               temp->bookingID,
               temp->name,
               temp->age);

        position++;

        temp = temp->next;
    }
}


// Function to display seat availability
void displaySeats()
{
    int i;
    int available = 0;

    printf("\n========== SEAT AVAILABILITY ==========\n");

    for (i = 0; i < TOTAL_SEATS; i++)
    {
        if (seats[i] == 0)
        {
            printf("Seat %d : AVAILABLE\n", i + 1);
            available++;
        }
        else
        {
            printf("Seat %d : BOOKED\n", i + 1);
        }
    }

    printf("\nTotal Seats     : %d\n", TOTAL_SEATS);
    printf("Available Seats : %d\n", available);
    printf("Booked Seats    : %d\n", TOTAL_SEATS - available);
}


// Function to search passenger using booking ID
void searchPassenger()
{
    int id;
    struct Passenger *temp;

    printf("\nEnter Booking ID to search: ");
    scanf("%d", &id);

    // Search in confirmed list
    temp = confirmedHead;

    while (temp != NULL)
    {
        if (temp->bookingID == id)
        {
            printf("\nPassenger Found!\n");
            printf("Name       : %s\n", temp->name);
            printf("Booking ID : %d\n", temp->bookingID);
            printf("Age        : %d\n", temp->age);
            printf("Seat       : %d\n", temp->seatNo);
            printf("Status     : CONFIRMED\n");
            return;
        }

        temp = temp->next;
    }

    // Search in waiting list
    temp = front;

    while (temp != NULL)
    {
        if (temp->bookingID == id)
        {
            printf("\nPassenger Found!\n");
            printf("Name       : %s\n", temp->name);
            printf("Booking ID : %d\n", temp->bookingID);
            printf("Age        : %d\n", temp->age);
            printf("Seat       : Not Allocated\n");
            printf("Status     : WAITING LIST\n");
            return;
        }

        temp = temp->next;
    }

    printf("\nPassenger not found!\n");
}


// Main function
int main()
{
    int choice;

    printf("\n========================================\n");
    printf("   RAILWAY RESERVATION SYSTEM\n");
    printf("========================================\n");

    do
    {
        printf("\n\n=============== MAIN MENU ===============\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Display Confirmed Passengers\n");
        printf("4. Display Waiting List\n");
        printf("5. Display Seat Availability\n");
        printf("6. Search Passenger\n");
        printf("7. Exit\n");
        printf("=========================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                bookTicket();
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                displayConfirmed();
                break;

            case 4:
                displayWaitingList();
                break;

            case 5:
                displaySeats();
                break;

            case 6:
                searchPassenger();
                break;

            case 7:
                printf("\nThank you for using Railway Reservation System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}