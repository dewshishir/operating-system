#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Shared state
int readers_inside = 0;
int writer_inside = 0;
int writer_waiting = 0;

void print_status() {
    printf("\nCurrent Status:\n");
    printf("%d Reader(s) inside\n", readers_inside);
    if (writer_inside)
        printf("1 Writer is inside writing\n");
    if (writer_waiting)
        printf("%d Writer(s) waiting\n", writer_waiting);
    printf("\n");
}

int main() {
    int option;
    int running = 1;

    while (running) {
        printf("Choose an option:\n");
        printf("1. Enter Reader\n");
        printf("2. Enter Writer\n");
        printf("3. All Reader Left\n");
        printf("4. 1 Writer Left\n");
        printf("5. Exit\n");
        printf("Option: ");
        scanf("%d", &option);

        switch(option) {
            case 1:
                if (writer_inside || writer_waiting > 0) {
                    printf("Reader cannot enter, writer is writing or waiting\n");
                } else {
                    readers_inside++;
                    printf("%d Reader(s) entered\n", readers_inside);
                }
                break;

            case 2:
                if (readers_inside > 0 || writer_inside) {
                    writer_waiting++;
                    printf("Writer is trying to enter\n");
                } else {
                    writer_inside = 1;
                    printf("1 Writer is inside writing\n");
                }
                break;

            case 3:
                if (readers_inside > 0) {
                    printf("%d Reader(s) leaving\n", readers_inside);
                    readers_inside = 0;
                    if (writer_waiting > 0) {
                        writer_inside = 1;
                        writer_waiting--;
                        printf("Writer is entering after readers left\n");
                    }
                } else {
                    printf("No reader inside to leave\n");
                }
                break;

            case 4:
                if (writer_inside) {
                    printf("Writer leaving\n");
                    writer_inside = 0;
                    if (writer_waiting > 0) {
                        writer_inside = 1;
                        writer_waiting--;
                        printf("Next writer is entering\n");
                    }
                } else if (writer_waiting > 0) {
                    printf("No writer inside, but waiting writer enters\n");
                    writer_inside = 1;
                    writer_waiting--;
                } else {
                    printf("No writer inside or waiting\n");
                }
                break;

            case 5:
                running = 0;
                break;

            default:
                printf("Invalid option\n");
        }

        print_status();
        sleep(1); // unit time delay
    }

    printf("Simulation ended.\n");
    return 0;
}
