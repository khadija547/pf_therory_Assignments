#include <stdio.h>
#include <stdlib.h>

int countAlive(int **grid, int size, int row, int col) {
    int alive = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;   // skip the cell itself
            int r = row + dr;
            int c = col + dc;
            if (r >= 0 && r < size && c >= 0 && c < size) {
                alive += grid[r][c];
            }
        }
    }
    return alive;
}

int main() {
    int size, generations;

    printf("Enter grid size N: ");
    scanf("%d", &size);
    printf("Enter number of generations G: ");
    scanf("%d", &generations);

    int **grid = (int **)malloc(size * sizeof(int *));
    int **newGrid = (int **)malloc(size * sizeof(int *));
    if (grid == NULL || newGrid == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    for (int i = 0; i < size; i++) {
        grid[i] = (int *)malloc(size * sizeof(int));
        newGrid[i] = (int *)malloc(size * sizeof(int));
    }

    printf("Enter the grid (%d x %d):\n", size, size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            scanf("%d", &grid[i][j]);

    for (int gen = 0; gen < generations; gen++) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                int n = countAlive(grid, size, i, j);
                if (grid[i][j] == 1)
                    newGrid[i][j] = (n == 2 || n == 3) ? 1 : 0;
                else
                    newGrid[i][j] = (n == 3) ? 1 : 0;
            }
        }
        // copy only after all cells are computed
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                grid[i][j] = newGrid[i][j];
    }

    printf("Grid after %d generations:\n", generations);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }

    for (int i = 0; i < size; i++) {
        free(grid[i]);
        free(newGrid[i]);
    }
    free(grid);
    free(newGrid);
    return 0;
}
