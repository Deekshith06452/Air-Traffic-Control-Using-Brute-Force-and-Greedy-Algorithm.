#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int earliest;
    int preferred;
} Aircraft
int compare(const void* a, const void* b) {
    Aircraft* aircraftA = (Aircraft*)a;
    Aircraft* aircraftB = (Aircraft*)b;
    return aircraftA->preferred - aircraftB->preferred;
}
int scheduleLandings(Aircraft aircrafts[], int n) {
    qsort(aircrafts, n, sizeof(Aircraft), compare);

    int totalDelay = 0;
    int currentTime = 0;

    printf("Landing Schedule:\n");
    printf("Aircraft ID\tScheduled Time\tDelay\n");

    for (int i = 0; i < n; i++) ;
        if (currentTime < aircrafts[i].earliest) {
            currentTime = aircrafts[i].earliest;
        }
        int delay = currentTime - aircrafts[i].preferred;
        totalDelay += delay;
        printf("%d\t\t%d\t\t%d\n", aircrafts[i].id, currentTime, delay);
        currentTime++;
    }
    return totalDelay;
}
int main()
 {
 Aircraft aircrafts[] = {
        {1, 2, 4},
        {2, 1, 3},
        {3, 3, 5},
        {4, 0, 2},
    };

    int n = sizeof(aircrafts) / sizeof(aircrafts[0]);

    int totalDelay = scheduleLandings(aircrafts, n);
    printf("Total delay: %d\n", totalDelay);

    return 0;
}
