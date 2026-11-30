#include <stdio.h>
#include <stdlib.h>

#include <stdio.h>

#define BUFFER_SIZE 10

void insert_sample(int buffer[], int *write_index, int *total_stored, int value) {
    buffer[*write_index] = value;
    *write_index = (*write_index + 1) % BUFFER_SIZE;

    if (*total_stored < BUFFER_SIZE) {
        *total_stored = *total_stored + 1;
    }
}

void print_samples(int buffer[], int write_index, int total_stored) {
    int i, index, oldest_index;

    if (total_stored == 0) {
        printf("No samples stored yet.\n");
        return;
    }

    /* Find where the oldest sample is located */
    if (total_stored < BUFFER_SIZE) {
        oldest_index = 0;
    } else {
        oldest_index = write_index;
    }

    printf("Samples (oldest to newest): ");
    for (i = 0; i < total_stored; i++) {
        index = (oldest_index + i) % BUFFER_SIZE;
        printf("%d ", buffer[index]);
    }
    printf("\n");
}

int main() {
    int buffer[BUFFER_SIZE];
    int write_index = 0;
    int total_stored = 0;
    int choice = -1;
    int value;

    printf("Circular Data Logger (size = %d)\n", BUFFER_SIZE);
    printf("1 = Add sensor reading | 2 = Print readings | 0 = Quit\n");

    while (choice != 0) {
        printf("\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter reading: ");
            scanf("%d", &value);
            insert_sample(buffer, &write_index, &total_stored, value);
        } else if (choice == 2) {
            print_samples(buffer, write_index, total_stored);
        }
    }

    return 0;
}
