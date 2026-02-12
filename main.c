#include <stdio.h>
#include <stdlib.h>

//FIFO-Queue
void fifoQueue(int pages[], int n, int capacity) {
    int queue[capacity]; //queue of size capacity
    int front = 0, rear = 0, count = 0;
    int hit = 0, fault = 0; 
    int i, j, found; //found acts as flag

    printf("\nFIFO Page Replacement (Queue)\n");

    for (i = 0; i < n; i++) {
        found = 0;  // for each loop found = 0

        for (j = 0; j < count; j++) { // hit ++
            if (queue[j] == pages[i]) {
                hit++;
                found = 1;
                break;
            }
        }

        if (!found) { //fault --
            fault++;
            if (count < capacity) {
                queue[rear++] = pages[i];
                count++;
            } else {
                queue[front] = pages[i];
                front = (front + 1) % capacity;
            }
        }

        printf("Cache: ");
        for (j = 0; j < count; j++)
            printf("%d ", queue[j]);
        printf("\n");
    }

    printf("Hits: %d\nFaults: %d\nHit Percentage: %.2f\n", hit, fault,(float)(hit)/(hit+fault)*100);
}

// ---------- LRU USING DOUBLY LINKED LIST ---------- //
struct node {
    int data;
    struct node *prev, *next;
};

struct node *head = NULL, *tail = NULL;
int size = 0;

void insertEnd(int page) {
    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = page;
    newNode->next = NULL;
    newNode->prev = tail;

    if (tail)
        tail->next = newNode;
    else
        head = newNode;

    tail = newNode;
    size++;
}

void deleteNode(struct node *temp) {
    if (temp->prev)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next)
        temp->next->prev = temp->prev;
    else
        tail = temp->prev;

    free(temp);
    size--;
}

struct node* search(int page) {
    struct node *temp = head;
    while (temp) {
        if (temp->data == page)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void display() {
    struct node *temp = head;
    printf("Cache: ");
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void lruDLL(int pages[], int n, int capacity) {
    int hit = 0, fault = 0;
    int i;
    struct node *temp;

    printf("\nLRU Page Replacement (Doubly Linked List)\n");

    for (i = 0; i < n; i++) {
        temp = search(pages[i]);

        if (temp) {
            hit++;
            deleteNode(temp);
            insertEnd(pages[i]);
        } else {
            fault++;
            if (size == capacity)
                deleteNode(head);
            insertEnd(pages[i]);
        }

        display();
    }

    printf("Hits: %d\nFaults: %d\nHit Percentage: %.2f\n", hit, fault,(float)(hit)/(hit+fault));
}

// ---------- MAIN MENU ---------- //
int main() {
    int pages[50], n, capacity, choice, i;

    printf("Enter cache capacity: ");
    scanf("%d", &capacity);

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    do {
        printf("\n--- MENU ---\n");
        printf("1. FIFO using Queue\n");
        printf("2. LRU using Doubly Linked List\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fifoQueue(pages, n, capacity);
                break;
            case 2:
                lruDLL(pages, n, capacity);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 3);

    return 0;
}