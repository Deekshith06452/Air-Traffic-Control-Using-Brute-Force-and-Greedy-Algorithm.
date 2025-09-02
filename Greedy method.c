#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int id;
    int earliest;
    int preferred;
} Aircraft;
int calculateTotalDelay(Aircraft aircrafts[], int n) {
    int totalDelay = 0;
    int currentTime = 0;

    for (int i = 0; i < n; i++) {
        if (currentTime < aircrafts[i].earliest) {
            currentTime = aircrafts[i].earliest;
        }
        totalDelay += (currentTime - aircrafts[i].preferred);
        currentTime++;
    }

    return totalDelay;
}
void swap(Aircraft* a, Aircraft* b) {
    Aircraft temp = *a;
    *a = *b;
    *b = temp;
}
void permute(Aircraft aircrafts[], int l, int r, int* minDelay, Aircraft bestSequence[], int n) {
    if (l == r) {
        int delay = calculateTotalDelay(aircrafts, n);
        if (delay < *minDelay) {
            *minDelay = delay;
            for (int i = 0; i < n; i++) {
                bestSequence[i] = aircrafts[i];
            }
        }
    } else {
        for (int i = l; i <= r; i++) {
            swap(&aircrafts[l], &aircrafts[i]);
            permute(aircrafts, l + 1, r, minDelay, bestSequence, n);
            swap(&aircrafts[l], &aircrafts[i]); // backtrack
        }
    }
}

int main() {
    Aircraft aircrafts[] = {
        {1, 2, 4},
        {2, 1, 3},
        {3, 3, 5},
        {4, 0, 2},
    };

    int n = sizeof(aircrafts) / sizeof(aircrafts[0]);
    int minDelay = INT_MAX;
    Aircraft bestSequence[n];

    permute(aircrafts, 0, n - 1, &minDelay, bestSequence, n);

    printf("Optimal Landing Sequence:\n");
    for (int i = 0; i < n; i++) {
        printf("Aircraft ID: %d, Earliest: %d, Preferred: %d\n", bestSequence[i].id, bestSequence[i].earliest, bestSequence[i].preferred);
    }
    printf("Minimum total delay: %d\n", minDelay);

    return 0;
}
