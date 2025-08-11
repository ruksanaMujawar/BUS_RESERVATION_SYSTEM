#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of seats in the bus
#define MAX_SEATS 20

// Structure to represent a reservation
struct Reservation {
    int seatNumber;
    char passengerName[50];
};

// Function prototypes
void reserveSeat();
void cancelReservation();
void viewSeats();
void menu();

// Global array to store seat reservations
struct Reservation busSeats[MAX_SEATS];

int main() {
    int choice;

    // Initialize all seats to "available"
    for (int i = 0; i < MAX_SEATS; i++) {
        busSeats[i].seatNumber = i + 1;
        busSeats[i].passengerName[0] = '\0';  // Empty name means seat is available
    }

    while (1) {
        menu();  // Display menu options
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                reserveSeat();
                break;
            case 2:
                cancelReservation();
                break;
            case 3:
                viewSeats();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to display menu
void menu() {
    printf("\n==== Bus Reservation System ====\n");
    printf("1. Reserve a Seat\n");
    printf("2. Cancel a Reservation\n");
    printf("3. View Available Seats\n");
    printf("4. Exit\n");
}

// Function to reserve a seat
void reserveSeat() {
    int seatNumber;
    char name[50];

    printf("Enter seat number to reserve (1 to %d): ", MAX_SEATS);
    scanf("%d", &seatNumber);

    // Validate seat number
    if (seatNumber < 1 || seatNumber > MAX_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    // Check if the seat is already reserved
    if (strlen(busSeats[seatNumber - 1].passengerName) > 0) {
        printf("Seat %d is already reserved by %s.\n", seatNumber, busSeats[seatNumber - 1].passengerName);
        return;
    }

    // Ask for passenger name
    printf("Enter your name: ");
    getchar();  // To consume the newline character left by previous input
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;  // Remove the newline at the end of the string

    // Reserve the seat
    strcpy(busSeats[seatNumber - 1].passengerName, name);
    printf("Seat %d reserved successfully for %s.\n", seatNumber, name);
}

// Function to cancel a reservation
void cancelReservation() {
    int seatNumber;

    printf("Enter seat number to cancel reservation (1 to %d): ", MAX_SEATS);
    scanf("%d", &seatNumber);

    // Validate seat number
    if (seatNumber < 1 || seatNumber > MAX_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    // Check if the seat is reserved
    if (strlen(busSeats[seatNumber - 1].passengerName) == 0) {
        printf("Seat %d is not reserved.\n", seatNumber);
        return;
    }

    // Cancel the reservation
    busSeats[seatNumber - 1].passengerName[0] = '\0';  // Empty name means seat is available
    printf("Reservation for seat %d has been canceled.\n", seatNumber);
}

// Function to view available seats
void viewSeats() {
    int availableSeats = 0;

    printf("\n=== Available Seats ===\n");
    for (int i = 0; i < MAX_SEATS; i++) {
        if (strlen(busSeats[i].passengerName) == 0) {
            printf("Seat %d is available.\n", busSeats[i].seatNumber);
            availableSeats++;
        }
    }

    if (availableSeats == 0) {
        printf("No available seats at the moment.\n");
    }
}

