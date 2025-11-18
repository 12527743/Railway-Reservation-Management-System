#include <stdio.h>
#include <stdlib.h>
#define MAX_TRAINS 5
#define MAX_PASSENGERS 10

// Structure for Train
typedef struct
{
    int train_no;
    char train_name[50];
    int seats_available;
} Train;

// Structure for Passenger
typedef struct
{
    char name[50];
    int age;
    int train_no;
    int seat_no;
} Passenger;

// Global arrays
Train trains[MAX_TRAINS] = {
    {16551, "Chennai Express", 9},
    {18237, "Chattisgarh Express", 2},
    {26401, "Vande Bharat", 9},
    {14610, "Hemkunt Express", 3},
    {12904, "Golden Temple Mail", 8}};

Passenger passengers[MAX_PASSENGERS];
int passenger_count = 0;

// Function to display available trains
void display_trains()
{
    printf("\nAvailable Trains:\n");
    printf("Train No  |  Train Name  |  Available Seats\n");
    for (int i = 0; i < MAX_TRAINS; i++)
    {
        printf("%d  |  %s  |  %d\n", trains[i].train_no, trains[i].train_name, trains[i].seats_available);
    }
}

// Function to book a ticket
void book_ticket()
{
    if (passenger_count >= MAX_PASSENGERS)
    {
        printf("\nNo more tickets can be booked.\n");
        return;
    }

    display_trains();

    int train_no;
    printf("\nEnter Train Number to book: ");
    scanf("%d", &train_no);

    for (int i = 0; i < MAX_TRAINS; i++)
    {
        if (trains[i].train_no == train_no && trains[i].seats_available > 0)
        {
            printf("\nEnter Passenger Name: ");
            scanf("%s", passengers[passenger_count].name);
            printf("Enter Age: ");
            scanf("%d", &passengers[passenger_count].age);

            passengers[passenger_count].train_no = train_no;
            passengers[passenger_count].seat_no = (MAX_PASSENGERS - trains[i].seats_available + 1);

            trains[i].seats_available--;
            passenger_count++;

            printf("\nTicket Booked Successfully! Seat No: %d\n", passengers[passenger_count - 1].seat_no);
            return;
        }
    }

    printf("\nInvalid Train Number or No Seats Available.\n");
}

// Function to cancel a ticket
void cancel_ticket()
{
    int train_no;
    printf("\nEnter train Number to Cancel: ");
    scanf("%d", &train_no);

    for (int i = 0; i < passenger_count; i++)
    {
        if (passengers[i].train_no == train_no)
        {
            // Restore seat to train
            for (int j = 0; j < MAX_TRAINS; j++)
            {
                if (trains[j].train_no == passengers[i].train_no)
                {
                    trains[j].seats_available++;
                    break;
                }
            }

            printf("\nTicket for %s (train No: %d) canceled successfully!\n",
                   passengers[i].name, train_no);

            // Remove passenger by replacing with last entry
            passengers[i] = passengers[passenger_count - 1];
            passenger_count--;
            return;
        }
    }

    printf("\nInvalid Seat Number!\n");
}

// Function to show booking status
void booking_status()
{
    printf("\nBooking Status:\n");
    if (passenger_count == 0)
    {
        printf("No bookings yet.\n");
        return;
    }

    printf("Name | Age | Train No | Seat No\n");
    for (int i = 0; i < passenger_count; i++)
    {
        printf("%s | %d | %d | %d\n",
               passengers[i].name,
               passengers[i].age,
               passengers[i].train_no,
               passengers[i].seat_no);
    }
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== Railway Reservation System =====\n");
        printf("1. Display Trains\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Booking Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            display_trains();
            break;
        case 2:
            book_ticket();
            break;
        case 3:
            cancel_ticket();
            break;
        case 4:
            booking_status();
            break;
        case 5:
            printf("\nThank you for using the Railway Reservation System!\n");
            exit(0);
        default:
            printf("\nInvalid choice, try again!\n");
        }
    }

    return 0;
}