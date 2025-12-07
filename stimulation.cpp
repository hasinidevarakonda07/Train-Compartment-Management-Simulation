/* Train Compartment Management Simulation
   Linked List implementation - C (works in Dev-C++)
   Features:
    - Add compartment (end)
    - Insert compartment at position
    - Delete compartment by number
    - Search compartment by number
    - Book a seat
    - Cancel a seat
    - Display train status (FREE / PARTIAL / FULL)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Compartment {
    int cno;
    int total_seats;
    int booked;
    struct Compartment *next;
} Compartment;

Compartment *head = NULL;

/* create node */
Compartment* createNode(int cno, int ts, int b) {
    Compartment *newNode = (Compartment*) malloc(sizeof(Compartment));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->cno = cno;
    newNode->total_seats = ts;
    newNode->booked = b;
    newNode->next = NULL;
    return newNode;
}

/* add compartment at end */
void addCompartment(int cno, int ts, int b) {
    Compartment *newNode = createNode(cno, ts, b);

    if (head == NULL) {
        head = newNode;
    } else {
        Compartment *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("\nCompartment %d added.\n", cno);
}

/* insert at given 1-based position (1 = head) */
void insertAtPosition(int pos, int cno, int ts, int b) {
    if (pos <= 0) {
        printf("Position should be >= 1\n");
        return;
    }

    Compartment *newNode = createNode(cno, ts, b);

    if (pos == 1) {
        newNode->next = head;
        head = newNode;
        printf("\nCompartment %d inserted at position %d.\n", cno, pos);
        return;
    }

    Compartment *temp = head;
    int idx = 1;
    while (temp != NULL && idx < pos - 1) {
        temp = temp->next;
        idx++;
    }

    if (temp == NULL) {
        /* position is beyond current length => append at end */
        if (head == NULL) {
            head = newNode;
        } else {
            Compartment *t = head;
            while (t->next != NULL) t = t->next;
            t->next = newNode;
        }
        printf("\nPosition exceeded length. Compartment %d appended at end.\n", cno);
    } else {
        newNode->next = temp->next;
        temp->next = newNode;
        printf("\nCompartment %d inserted at position %d.\n", cno, pos);
    }
}

/* delete compartment by compartment number */
void deleteCompartment(int cno) {
    if (head == NULL) {
        printf("\nTrain has no compartments.\n");
        return;
    }

    Compartment *temp = head, *prev = NULL;

    while (temp != NULL && temp->cno != cno) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nCompartment %d not found.\n", cno);
        return;
    }

    if (prev == NULL) { /* head to be deleted */
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("\nCompartment %d deleted.\n", cno);
}

/* search compartment */
Compartment* searchCompartmentNode(int cno) {
    Compartment *temp = head;
    while (temp != NULL) {
        if (temp->cno == cno) return temp;
        temp = temp->next;
    }
    return NULL;
}

void searchCompartment(int cno) {
    Compartment *found = searchCompartmentNode(cno);
    if (found) {
        char status[16];
        if (found->booked == 0) strcpy(status, "FREE");
        else if (found->booked < found->total_seats) strcpy(status, "PARTIAL");
        else strcpy(status, "FULL");

        printf("\nCompartment Found:");
        printf("\n  Number : %d", found->cno);
        printf("\n  Seats  : %d", found->total_seats);
        printf("\n  Booked : %d", found->booked);
        printf("\n  Status : %s\n", status);
    } else {
        printf("\nCompartment %d not found.\n", cno);
    }
}

/* book a seat in a compartment */
void bookSeat(int cno) {
    Compartment *temp = searchCompartmentNode(cno);
    if (!temp) {
        printf("\nCompartment %d not found.\n", cno);
        return;
    }
    if (temp->booked < temp->total_seats) {
        temp->booked++;
        printf("\nSeat booked in Compartment %d. (Booked: %d/%d)\n",
               cno, temp->booked, temp->total_seats);
    } else {
        printf("\nCompartment %d is FULL!\n", cno);
    }
}

/* cancel a seat in a compartment */
void cancelSeat(int cno) {
    Compartment *temp = searchCompartmentNode(cno);
    if (!temp) {
        printf("\nCompartment %d not found.\n", cno);
        return;
    }
    if (temp->booked > 0) {
        temp->booked--;
        printf("\nSeat cancelled in Compartment %d. (Booked: %d/%d)\n",
               cno, temp->booked, temp->total_seats);
    } else {
        printf("\nNo booked seats to cancel in Compartment %d.\n", cno);
    }
}

/* display all compartments */
void display() {
    Compartment *temp = head;

    if (temp == NULL) {
        printf("\nTrain is EMPTY.\n");
        return;
    }

    printf("\n--- TRAIN STATUS ---\n");
    printf("Compartment | Total | Booked | Status\n");
    printf("-------------------------------------\n");

    while (temp != NULL) {
        char status[16];
        if (temp->booked == 0) strcpy(status, "FREE");
        else if (temp->booked < temp->total_seats) strcpy(status, "PARTIAL");
        else strcpy(status, "FULL");

        printf("    %4d    |  %4d |  %4d  | %s\n",
               temp->cno, temp->total_seats, temp->booked, status);

        temp = temp->next;
    }
}

/* free entire list before exit */
void freeList() {
    Compartment *temp = head;
    while (temp != NULL) {
        Compartment *next = temp->next;
        free(temp);
        temp = next;
    }
    head = NULL;
}

int main() {
    int choice;
    int cno, ts, b, pos;

    while (1) {
        printf("\n\n===== TRAIN SIMULATION MENU =====\n");
        printf("1. Add Compartment (end)\n");
        printf("2. Insert Compartment at Position\n");
        printf("3. Delete Compartment (by number)\n");
        printf("4. Search Compartment (by number)\n");
        printf("5. Book Seat (by compartment number)\n");
        printf("6. Cancel Seat (by compartment number)\n");
        printf("7. Display Train\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            /* clear invalid input */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input. Try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter Compartment No.: ");
                scanf("%d", &cno);
                printf("Enter Total Seats: ");
                scanf("%d", &ts);
                printf("Enter Initially Booked Seats: ");
                scanf("%d", &b);
                if (b < 0) b = 0;
                if (b > ts) b = ts;
                addCompartment(cno, ts, b);
                break;

            case 2:
                printf("Enter Position (1 = head): ");
                scanf("%d", &pos);
                printf("Enter Compartment No.: ");
                scanf("%d", &cno);
                printf("Enter Total Seats: ");
                scanf("%d", &ts);
                printf("Enter Initially Booked Seats: ");
                scanf("%d", &b);
                if (b < 0) b = 0;
                if (b > ts) b = ts;
                insertAtPosition(pos, cno, ts, b);
                break;

            case 3:
                printf("Enter Compartment No. to delete: ");
                scanf("%d", &cno);
                deleteCompartment(cno);
                break;

            case 4:
                printf("Enter Compartment No. to search: ");
                scanf("%d", &cno);
                searchCompartment(cno);
                break;

            case 5:
                printf("Enter Compartment No. to book seat in: ");
                scanf("%d", &cno);
                bookSeat(cno);
                break;

            case 6:
                printf("Enter Compartment No. to cancel seat in: ");
                scanf("%d", &cno);
                cancelSeat(cno);
                break;

            case 7:
                display();
                break;

            case 8:
                freeList();
                printf("Simulation ended. Exiting...\n");
                return 0;

            default:
                printf("Invalid choice. Please enter 1-8.\n");
        }
    }

    return 0;
}

