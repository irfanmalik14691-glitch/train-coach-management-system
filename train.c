
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Passenger using Singly Linked List
struct Passenger {
    int id;
    char name[50];
    int age;
    struct Passenger *next;
};

// Coach using Circular Linked List
struct Coach {
    int coachNo;
    struct Coach *next;
};

struct Passenger *head = NULL;
struct Coach *coachHead = NULL;

// Add Passenger
void addPassenger() {
    struct Passenger *newNode, *temp;

    newNode = (struct Passenger*)malloc(sizeof(struct Passenger));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Passenger ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Passenger Name: ");
    scanf(" %49[^\n]", newNode->name);

    printf("Enter Passenger Age: ");
    scanf("%d", &newNode->age);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("\nPassenger Added Successfully!\n");
}

// Display Passengers
void displayPassengers() {
    struct Passenger *temp = head;

    if (temp == NULL) {
        printf("\nNo Passengers Found!\n");
        return;
    }

    printf("\n--- Passenger List ---\n");

    while (temp != NULL) {
        printf("ID: %d | Name: %s | Age: %d\n",
               temp->id, temp->name, temp->age);
        temp = temp->next;
    }
}

// Search Passenger
void searchPassenger() {
    int id, found = 0;
    struct Passenger *temp = head;

    printf("Enter Passenger ID: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nPassenger Found!\n");
            printf("Name: %s\nAge: %d\n",
                   temp->name, temp->age);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (!found)
        printf("\nPassenger Not Found!\n");
}

// Delete Passenger
void deletePassenger() {
    int id;
    struct Passenger *temp = head, *prev = NULL;

    printf("Enter Passenger ID to Delete: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nPassenger Not Found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("\nPassenger Deleted Successfully!\n");
}

// Add Coach
void addCoach() {
    struct Coach *newNode, *temp;

    newNode = (struct Coach*)malloc(sizeof(struct Coach));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Coach Number: ");
    scanf("%d", &newNode->coachNo);

    if (coachHead == NULL) {
        coachHead = newNode;
        newNode->next = coachHead;
    } else {
        temp = coachHead;

        while (temp->next != coachHead)
            temp = temp->next;

        temp->next = newNode;
        newNode->next = coachHead;
    }

    printf("\nCoach Added Successfully!\n");
}

// Display Coaches
void displayCoaches() {
    struct Coach *temp = coachHead;

    if (temp == NULL) {
        printf("\nNo Coaches Found!\n");
        return;
    }

    printf("\n--- Coach List ---\n");

    do {
        printf("Coach Number: %d\n", temp->coachNo);
        temp = temp->next;
    } while (temp != coachHead);
}

// Navigate Coaches
void navigateCoaches() {
    struct Coach *temp = coachHead;
    int count, i;

    if (temp == NULL) {
        printf("\nNo Coaches Available!\n");
        return;
    }

    printf("How many coaches to visit? ");
    scanf("%d", &count);

    if (count <= 0)
        return;

    printf("\nCircular Coach Navigation:\n");

    for (i = 0; i < count; i++) {
        printf("Coach: %d\n", temp->coachNo);
        temp = temp->next;
    }
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n===== TRAIN COACH MANAGEMENT SYSTEM =====\n");
        printf("1. Add Passenger\n");
        printf("2. Display Passengers\n");
        printf("3. Search Passenger\n");
        printf("4. Delete Passenger\n");
        printf("5. Add Coach\n");
        printf("6. Display Coaches\n");
        printf("7. Navigate Coaches\n");
        printf("8. Exit\n");

        printf("\nEnter Your Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input!\n");
            break;
        }

        switch (choice) {
            case 1: addPassenger(); break;
            case 2: displayPassengers(); break;
            case 3: searchPassenger(); break;
            case 4: deletePassenger(); break;
            case 5: addCoach(); break;
            case 6: displayCoaches(); break;
            case 7: navigateCoaches(); break;
            case 8: printf("\nThank You!\n"); break;
            default: printf("\nInvalid Choice!\n");
        }

    } while (choice != 8);

    return 0;
}
