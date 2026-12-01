#include <stdio.h>
#include <string.h>

#define MAX 50
#define COUNTERS 3

typedef struct {
    int id;
    char name[50];
} Customer;

typedef struct {
    Customer data[MAX];
    int front, rear, count;
} CircularQueue;

Customer waiting[MAX];
int waitCount = 0;
int customerID = 1;
int nextCounter = 0;

CircularQueue counter[COUNTERS];

void initialize() {
    for (int i = 0; i < COUNTERS; i++) {
        counter[i].front = 0;
        counter[i].rear = -1;
        counter[i].count = 0;
    }
}

void addRear(Customer c) {
    if (waitCount == MAX) {
        printf("\nWaiting list is full!\n");
        return;
    }

    waiting[waitCount++] = c;
    printf("\nCustomer added at the end of waiting list.\n");
}

void addFront(Customer c) {
    if (waitCount == MAX) {
        printf("\nWaiting list is full!\n");
        return;
    }

    for (int i = waitCount; i > 0; i--) {
        waiting[i] = waiting[i - 1];
    }

    waiting[0] = c;
    waitCount++;

    printf("\nCustomer added at the front of waiting list.\n");
}

Customer removeFront() {
    Customer c = waiting[0];

    for (int i = 0; i < waitCount - 1; i++) {
        waiting[i] = waiting[i + 1];
    }

    waitCount--;
    return c;
}

Customer removeRear() {
    Customer c = waiting[waitCount - 1];
    waitCount--;
    return c;
}

void enqueue(CircularQueue *q, Customer c) {
    if (q->count == MAX) {
        printf("\nCounter is full!\n");
        return;
    }

    q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = c;
    q->count++;
}

Customer dequeue(CircularQueue *q) {
    Customer c = q->data[q->front];

    q->front = (q->front + 1) % MAX;
    q->count--;

    return c;
}

void addCustomer(int atFront) {
    Customer c;

    c.id = customerID++;

    printf("Enter customer name: ");
    scanf(" %49[^\n]", c.name);

    if (atFront)
        addFront(c);
    else
        addRear(c);
}

void dispatchCustomer(int fromFront) {
    if (waitCount == 0) {
        printf("\nNo customer in waiting list!\n");
        return;
    }

    int selected = -1;

    for (int i = 0; i < COUNTERS; i++) {
        int current = (nextCounter + i) % COUNTERS;

        if (counter[current].count < MAX) {
            selected = current;
            break;
        }
    }

    if (selected == -1) {
        printf("\nAll counters are full!\n");
        return;
    }

    Customer c;

    if (fromFront)
        c = removeFront();
    else
        c = removeRear();

    enqueue(&counter[selected], c);

    printf("\nCustomer %s sent to Counter %d.\n",
           c.name, selected + 1);

    nextCounter = (selected + 1) % COUNTERS;
}

void serveCustomer() {
    int choice;

    printf("\nSelect Counter (1-%d): ", COUNTERS);
    scanf("%d", &choice);

    if (choice < 1 || choice > COUNTERS) {
        printf("\nInvalid counter number!\n");
        return;
    }

    int index = choice - 1;

    if (counter[index].count == 0) {
        printf("\nCounter %d has no customer.\n", choice);
        return;
    }

    Customer c = dequeue(&counter[index]);

    printf("\nCustomer Served Successfully!\n");
    printf("Customer ID: %d\n", c.id);
    printf("Customer Name: %s\n", c.name);
}

void displayWaiting() {
    if (waitCount == 0) {
        printf("\nWaiting list is empty!\n");
        return;
    }

    printf("\n----- Waiting List -----\n");

    for (int i = 0; i < waitCount; i++) {
        printf("ID: %d | Name: %s\n",
               waiting[i].id, waiting[i].name);
    }
}

void displayCounters() {
    printf("\n----- Billing Counters -----\n");

    for (int i = 0; i < COUNTERS; i++) {
        printf("\nCounter %d:\n", i + 1);

        if (counter[i].count == 0) {
            printf("No customer waiting.\n");
        } else {
            int index = counter[i].front;

            for (int j = 0; j < counter[i].count; j++) {
                printf("ID: %d | Name: %s\n",
                       counter[i].data[index].id,
                       counter[i].data[index].name);

                index = (index + 1) % MAX;
            }
        }
    }
}

int main() {
    int choice;

    initialize();

    do {
        printf("\n================================\n");
        printf("   MULTI-COUNTER BILLING SYSTEM\n");
        printf("================================\n");
        printf("1. Add Customer at Rear\n");
        printf("2. Add Customer at Front\n");
        printf("3. Send Front Customer to Counter\n");
        printf("4. Send Rear Customer to Counter\n");
        printf("5. Serve Customer\n");
        printf("6. Display Waiting List\n");
        printf("7. Display All Counters\n");
        printf("0. Exit\n");
        printf("--------------------------------\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addCustomer(0);
                break;

            case 2:
                addCustomer(1);
                break;

            case 3:
                dispatchCustomer(1);
                break;

            case 4:
                dispatchCustomer(0);
                break;

            case 5:
                serveCustomer();
                break;

            case 6:
                displayWaiting();
                break;

            case 7:
                displayCounters();
                break;

            case 0:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
