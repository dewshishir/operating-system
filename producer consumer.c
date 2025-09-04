
#include <stdio.h>

// Shared resource (unbounded buffer)
int data = 0;

// Producer function
void producer() {
    data++;  // Produce item
    printf("Producer produced item %d\n", data);
}

// Consumer function
void consumer() {
    if (data > 0) { // Only consume if item exists
        printf("Consumer consumed item %d\n", data);
        data--; // Consume item
    } else {
        printf("No item to consume!\n");
    }
}

int main() {
    int choice;

    while(1) {
        printf("\n1. Producer\n2. Consumer\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                producer();
                break;
            case 2:
                consumer();
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
