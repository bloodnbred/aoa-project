#include <stdio.h>
#include <stdlib.h>

// Represents a package with its properties
struct Package {
    int id;
    float weight, profit;
    int deadline;
    float ratio; // profit/weight
};

// Comparison function for qsort to sort packages by profit/weight ratio in descending order
// Used for the Fractional Knapsack algorithm
int compareRatio(const void *a, const void *b) {
    struct Package *p1 = (struct Package *)a;
    struct Package *p2 = (struct Package *)b;
    if (p2->ratio > p1->ratio) return 1;
    else if (p2->ratio < p1->ratio) return -1;
    return 0;
}

// Comparison function for qsort to sort packages by profit in descending order
// Used for the Job Sequencing algorithm
int compareProfit(const void *a, const void *b) {
    struct Package *p1 = (struct Package *)a;
    struct Package *p2 = (struct Package *)b;
    // Using float subtraction can be tricky, casting to int might lose precision.
    // A safer comparison for floats:
    if (p2->profit > p1->profit) return 1;
    if (p2->profit < p1->profit) return -1;
    return 0;
}

// ---------- FRACTIONAL KNAPSACK ----------
// Solves the Fractional Knapsack problem to maximize profit based on drone capacity.
// It also populates an array with packages that are fully selected.
void fractionalKnapsack(struct Package p[], int n, float capacity, struct Package qualifiedPackages[], int *qualifiedCount) {
    // Sort packages by their profit/weight ratio in descending order
    qsort(p, n, sizeof(struct Package), compareRatio);
    float totalProfit = 0, totalWeight = 0;
    *qualifiedCount = 0;

    printf("\n--- STEP 1: FRACTIONAL KNAPSACK (Maximize Revenue) ---\n");
    printf("Sorted Packages by Profit/Weight Ratio:\n");
    printf("ID\tWeight\tProfit\tRatio\n");
    for (int i = 0; i < n; i++)
        printf("%d\t%.2f\t%.2f\t%.2f\n", p[i].id, p[i].weight, p[i].profit, p[i].ratio);

    // Fill the drone with packages
    for (int i = 0; i < n; i++) {
        // If the entire package fits, add it completely
        if (totalWeight + p[i].weight <= capacity) {
            totalWeight += p[i].weight;
            totalProfit += p[i].profit;
            // Add this package to the list for job sequencing
            qualifiedPackages[*qualifiedCount] = p[i];
            (*qualifiedCount)++;
        } else {
            // If the package does not fit completely, add a fraction of it
            float remain = capacity - totalWeight;
            if (remain > 0) {
                 totalProfit += p[i].profit * (remain / p[i].weight);
                 totalWeight += remain;
            }
            break; // Drone is full
        }
    }

    printf("\nKnapsack Result:\n");
    printf("Total Weight in Drone: %.2f / %.2f\n", totalWeight, capacity);
    printf("Maximum Possible Revenue: %.2f\n", totalProfit);
    printf("Packages Fully Selected: %d\n", *qualifiedCount);
}

// ---------- JOB SEQUENCING ----------
// Solves the Job Sequencing with Deadlines problem to maximize profit.
void jobSequencing(struct Package p[], int n) {
    // Sort packages by profit in descending order
    qsort(p, n, sizeof(struct Package), compareProfit);

    // Find the maximum deadline to determine the size of the time slot array
    int maxDeadline = 0;
    for (int i = 0; i < n; i++)
        if (p[i].deadline > maxDeadline)
            maxDeadline = p[i].deadline;
    
    // Handle case where there are packages but no deadline > 0
    if (maxDeadline == 0 && n > 0) {
        printf("\nCannot schedule: No valid deadlines for selected packages.\n");
        return;
    }


    // Array to keep track of free time slots
    int slot[maxDeadline];
    for (int i = 0; i < maxDeadline; i++) slot[i] = -1; // -1 indicates a free slot

    float totalProfit = 0;

    printf("\n--- STEP 2: JOB SEQUENCING (Deadline Handling on Selected Packages) ---\n");
    // Iterate through all packages to assign them to a time slot
    for (int i = 0; i < n; i++) {
        // Find a free slot for the current package, starting from its deadline
        for (int j = p[i].deadline - 1; j >= 0; j--) {
            if (slot[j] == -1) {
                slot[j] = i; // Assign package to this slot
                totalProfit += p[i].profit;
                break;
            }
        }
    }

    // Print the sequence of selected packages
    printf("Scheduled Delivery Order (in time): ");
    int count = 0;
    for (int i = 0; i < maxDeadline; i++) {
        if (slot[i] != -1) {
            printf("P%d ", p[slot[i]].id);
            count++;
        }
    }
    if(count == 0) {
        printf("None");
    }
    printf("\nTotal Revenue from Scheduled Packages: %.2f\n", totalProfit);
}

int main() {
    int n;
    float weightLimit;

    printf("========== DRONE DELIVERY SCHEDULER ==========\n");
    printf("Enter number of packages: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("No packages to schedule. Exiting.\n");
        return 0;
    }


    // Array to store package details
    struct Package p[n];
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Package %d:\n", i + 1);
        p[i].id = i + 1;
        printf("Weight: "); scanf("%f", &p[i].weight);
        printf("Profit: "); scanf("%f", &p[i].profit);
        printf("Deadline (in hours): "); scanf("%d", &p[i].deadline);
        // Calculate profit/weight ratio
        if (p[i].weight > 0) {
            p[i].ratio = p[i].profit / p[i].weight;
        } else {
            p[i].ratio = 0; // Avoid division by zero
        }
    }

    printf("\nEnter drone weight limit: ");
    scanf("%f", &weightLimit);

    // This array will hold the packages that are fully selected by the knapsack algorithm
    struct Package qualifiedPackages[n];
    int qualifiedCount = 0;

    // --- Step 1: Run Fractional Knapsack to find the best packages ---
    fractionalKnapsack(p, n, weightLimit, qualifiedPackages, &qualifiedCount);

    // --- Step 2: Run Job Sequencing on the qualified packages ---
    if (qualifiedCount > 0) {
        jobSequencing(qualifiedPackages, qualifiedCount);
    } else {
        printf("\n--- No packages were fully selected to be scheduled. ---\n");
    }

    printf("\nScheduling complete. Goodbye!\n");

    return 0;
}


