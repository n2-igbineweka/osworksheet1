#include <stdio.h>

void print_array(int *arr, int width, int height) {
    if (arr == NULL || width <= 0 || height <= 0) {
        return;
    }
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            printf("%d ", arr[row * width + col]);
        }
        printf("\n");
    }
}

int main(void) {
    FILE *file = fopen("foo.txt", "r");
    if (file == NULL) {
        perror("Error opening foo.txt");
        return 1;
    }

    int value = 0;
    int sum = 0;
    while (fscanf(file, "%d", &value) == 1) {
        sum += value;
    }
    fclose(file);

    printf("Sum from foo.txt = %d\n\n", sum);

    int grid[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };
    printf("2D array (2x3):\n");
    print_array(&grid[0][0], 3, 2);

    return 0;
}