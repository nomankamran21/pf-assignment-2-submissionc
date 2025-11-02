#include <stdio.h>

#define GRID_SIZE 4

int grid[GRID_SIZE][GRID_SIZE]; 


void calibration_of_Grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0; 
        }
    }
}


void Power_on_off(int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        printf("Invalid coordinates!\n");
        return;
    }
    grid[row][col] = !grid[row][col];
    printf("Power state at (%d, %d) toggled to %d\n", row, col, grid[row][col]);
}


void displayGrid() {
    printf("Current Power Grid State:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void checkOverload(int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        printf("Invalid coordinates entered error 404!\n");
        return;
    }
    if (grid[row][col] == 1) {
        printf("Power is ON at (%d, %d). No overload detected.\n", row, col);
    } else {
        printf("Power is OFF at (%d, %d).\n", row, col);
    }
}


void runSystemDiagnostic() {
    int totalOn = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                totalOn++;
            }
        }
    }
    printf("Total power ON: %d\n", totalOn);
}

int main() {
    int choice, row, col;

    calibration_of_Grid(); 

    while (1) {
        printf("\nPower Grid Monitoring System\n");
        printf("\n1. Toggle Power");
        printf("\n2. Display Grid");
        printf("\n3. Check Overload");
        printf("\n4. Run System Diagnostic");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter coordinates (row and column): ");
                scanf("%d %d", &row, &col);
                Power_on_off(row, col);
                break;
            case 2:
                displayGrid();
                break;
            case 3:
                printf("Enter coordinates (row and column): ");
                scanf("%d %d", &row, &col);
                checkOverload(row, col);
                break;
            case 4:
                runSystemDiagnostic();
                break;
            case 5:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}