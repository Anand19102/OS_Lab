#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head, total = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n], visited[n];

    printf("Enter the requests:\n");
    for(int i = 0; i < n; i++) {
        scanf("%d", &req[i]);
        visited[i] = 0;
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nStep\tFrom\tTo\tMovement\n");
    printf("--------------------------------\n");

    for(int step = 0; step < n; step++) {
        int min = 100000, index = -1;

        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                int dist = abs(head - req[i]);
                if(dist < min) {
                    min = dist;
                    index = i;
                }
            }
        }

        printf("%d\t%d\t%d\t%d\n", step+1, head, req[index], min);

        total += min;
        head = req[index];
        visited[index] = 1;
    }

    printf("--------------------------------\n");
    printf("Total head movement = %d\n", total);

    return 0;
}




/* 
Step 1: Start the process 
Step 2: Read the total number of disk requests and store it in variable n.
Step 3: Create an array req of size n to store the sequence of disk track requests.
Step 4: Create an array visited of size n and initialize all its elements to 0 (marking all requests as unvisited).
Step 5: Read the initial position of the disk read/write head and store it in head.
Step 6: Initialize a variable total_movement to 0 to keep track of the total seek operations.
Step 7: Loop step from 1 to n (to process exactly n requests):

    7.1. Initialize min_distance to a very large value (e.g., 100000) and index to -1.

    7.2. Loop i from 0 to n-1 to scan the request array:

        a. If visited[i] == 0 (the request is unvisited):

            Calculate the absolute distance: distance = absolute(head - req[i]).

            If distance < min_distance:

                Update min_distance = distance.

                Update index = i.

    7.3. Add min_distance to total_movement (total_movement = total_movement + min_distance).

    7.4. Print the current step details: current head position, destination req[index], and the min_distance moved.

    7.5. Move the disk head to the new position: head = req[index].

    7.6. Mark the selected request as serviced by setting visited[index] = 1.
Step 8: Print the final total_movement of the disk head.
Step 9: Stop.

*/