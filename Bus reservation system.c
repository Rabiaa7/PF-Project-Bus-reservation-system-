#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
                        USER + LOGIN DATA
============================================================ */
struct User {
    char username[50];
    char password[50];
};

struct User users[5] = {
    {"user1","pass1"},
    {"user2","pass2"},
    {"user3","pass3"},
    {"user4","pass4"},
    {"user5","pass5"}
};
int numUsers = 5;

/* LOGIN FUNCTION */
int loginUser(char username[], char password[]) {
    int i;
    for (i = 0; i < numUsers; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            return 1;
        }
    }
    return 0;
}

/* ============================================================
                        PASSENGER DATA
============================================================ */
struct Passenger {
    char name[50];
    int age;
    int seat;
    int busNum;
};
struct Passenger passengers[200];
int passengerCount = 0;

/* ============================================================
                        BUS INFORMATION
============================================================ */
struct Bus {
    int busNumber;
    char source[50];
    char destination[50];
    int totalSeats;
    float fare;
};
struct Bus buses[3] = {
    {101, "Karachi", "Lahore", 20, 1500},
    {202, "Karachi", "Islamabad", 20, 2000},
    {303, "Karachi", "Multan", 20, 1800}
};
int numBuses = 3;

/* ============================================================
                        FILE HANDLING
============================================================ */
void loadData() {
    FILE *fp = fopen("reservations.txt","r");
    if(fp == NULL) return;
    passengerCount = 0;
    while (fscanf(fp,"%49s %d %d %d",
                  passengers[passengerCount].name,
                  &passengers[passengerCount].age,
                  &passengers[passengerCount].seat,
                  &passengers[passengerCount].busNum) != EOF) {
        passengerCount++;
        if(passengerCount >= 200) break; // avoid overflow
    }
    fclose(fp);
}

void saveData() {
    FILE *fp = fopen("reservations.txt","w");
    int i;
    for(i=0; i<passengerCount; i++) {
        fprintf(fp,"%s %d %d %d\n",
                passengers[i].name,
                passengers[i].age,
                passengers[i].seat,
                passengers[i].busNum);
    }
    fclose(fp);
}

/* ============================================================
               SEAT CHECKING + AVAILABLE SEAT DISPLAY
============================================================ */
int isSeatFree(int busNum, int seat) {
    int i;
    for(i=0; i<passengerCount; i++) {
        if(passengers[i].busNum == busNum && passengers[i].seat == seat)
            return 0;
    }
    return 1;
}

void showAvailableSeats(int busNum) {
    int i;
    printf("\nAvailable Seats in Bus %d:\n", busNum);
    for(i=1; i<=20; i++) {
        if(isSeatFree(busNum, i))
            printf("\%2d-empty \n", i);
        else
            printf("\%2d-reserved \n", i);
        if(i % 5 == 0) printf("\n");
    }
}

/* ============================================================
                   CHOOSE BUS USING DESTINATION
============================================================ */
int chooseBusByDestination() {
    char dest[50];
    int i;
    printf("\nAvailable Buses and Routes:\n");
    for(i=0; i<numBuses; i++) {
        printf("%d. %s -> %s | Bus Number: %d | Fare: %.2f\n",
               i+1, buses[i].source, buses[i].destination,
               buses[i].busNumber, buses[i].fare);
    }
    printf("\nEnter Destination: ");
    scanf("%49s", dest);
    for(i=0; i<numBuses; i++) {
        if(strcmp(buses[i].destination, dest) == 0) {
            return buses[i].busNumber;
        }
    }
    printf("No bus found for destination.\n");
    return -1;
}

/* ============================================================
                        BOOKING FUNCTION
============================================================ */
void bookTicket() {
    if(passengerCount >= 200) {
        printf("Cannot book more tickets. Bus is full.\n");
        return;
    }

    int bus = chooseBusByDestination();
    if(bus == -1) return;

    int busIndex = -1;
    int i;
    for(i=0; i<numBuses; i++) {
        if(buses[i].busNumber == bus) {
            busIndex = i; // store valid index
            printf("\nBus Route: %s -> %s\n", buses[i].source, buses[i].destination);
            printf("Fare per ticket: %.2f\n", buses[i].fare);
            break;
        }
    }

    if(busIndex == -1) {
        printf("Error: Bus not found!\n");
        return;
    }

    showAvailableSeats(bus);

    int numTickets;
    printf("\nHow many tickets would you like to book? ");
    scanf("%d", &numTickets);

    if(numTickets < 1 || numTickets > 20 || passengerCount + numTickets > 200) {
        printf("Invalid number of tickets!\n");
        return;
    }
int bookedSeats;
    for(bookedSeats=0; bookedSeats<numTickets; bookedSeats++) {
        int seat;
        while(1) {
            printf("\nEnter Seat Number for ticket %d: ", bookedSeats + 1);
            scanf("%d", &seat);

            if(seat < 1 || seat > 20) {
                printf("Invalid seat number!\n");
                continue;
            }
            if(!isSeatFree(bus, seat)) {
                printf("Seat already taken!\n");
                continue;
            }
            break; // valid seat
        }

        struct Passenger p;
        printf("Enter Name: "); scanf("%49s", p.name);
        printf("Enter Age: "); scanf("%d", &p.age);
        p.seat = seat;
        p.busNum = bus;
        passengers[passengerCount++] = p;

        // Print ticket
        printf("\n===== TICKET =====\n");
        printf("Passenger Name: %s\n", p.name);
        printf("Bus Number: %d\n", bus);
        printf("Route: %s -> %s\n", buses[busIndex].source, buses[busIndex].destination);
        printf("Seat Number: %d\n", p.seat);
        printf("Fare: %.2f\n", buses[busIndex].fare);
        printf("=================\n");
    }
}

/* ============================================================
                       CANCEL TICKET FUNCTION
============================================================ */
void cancelTicket() {
    char name[50];
    int i, found = 0;
    printf("\nEnter Passenger Name to Cancel: ");
    scanf("%49s", name);

    for(i=0; i<passengerCount; i++) {
        if(strcmp(passengers[i].name, name) == 0) {
            printf("Ticket Cancelled for %s\n", name);
            int j;
            for(j=i; j<passengerCount-1; j++)
                passengers[j] = passengers[j+1];
            passengerCount--;
            found = 1;
            break;
        }
    }
    if(!found) printf("No ticket found!\n");
}

/* ============================================================
                       BUS STATUS FUNCTION
============================================================ */
void checkBusStatus() {
    int bus;
    printf("\nEnter Bus Number: ");
    scanf("%d", &bus);
    int i;
    int booked = 0;
    for(i=0; i<numBuses; i++) {
        if(buses[i].busNumber == bus) {
            int k;
            for(k=0; k<passengerCount; k++)
                if(passengers[k].busNum == bus)
                    booked++;
            printf("\n===== BUS STATUS =====\n");
            printf("Bus Number: %d\n", bus);
            printf("From: %s\n", buses[i].source);
            printf("To: %s\n", buses[i].destination);
            printf("Total Seats: %d\n", buses[i].totalSeats);
            printf("Booked Seats: %d\n", booked);
            printf("Available Seats: %d\n", buses[i].totalSeats - booked);
            return;
        }
    }
    printf("Bus not found!\n");
}

/* ============================================================
                           MENUS
============================================================ */
void userMenu();
void mainMenu() {
    int choice;
    char username[50], password[50];

    while(1) {
        printf("\n=== Main Menu ===\n");
        printf("1. Login\n");
        printf("2. Exit\n");
        printf("Enter Choice: ");
        scanf("%d",&choice);

        if(choice == 1) {
            printf("Enter Username: "); scanf("%49s", username);
            printf("Enter Password: "); scanf("%49s", password);
            if(loginUser(username, password)) {
                printf("\nLogin Successful!\n");
                userMenu();
            } else {
                printf("Invalid credentials!\n");
            }
        } else if(choice == 2) {
            saveData();
            printf("Exiting...\n");
            return;
        } else {
            printf("Invalid choice!\n");
        }
    }
}

void userMenu() {
    int choice;
    while(1) {
        printf("\n=== User Menu ===\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Check Bus Status\n");
        printf("4. Logout\n");
        printf("Enter Choice: "); scanf("%d",&choice);

        if(choice == 1) bookTicket();
        else if(choice == 2) cancelTicket();
        else if(choice == 3) checkBusStatus();
        else if(choice == 4) {
            printf("Logging out...\n");
            break;
        } else printf("Invalid choice!\n");
    }
}

/* ============================================================
                           MAIN
============================================================ */
int main() {
    loadData();
    mainMenu();
    return 0;
}