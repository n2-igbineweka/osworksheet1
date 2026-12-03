#include <stdio.h>

int arrays_equal(const int *a, const int *b, int length) {
    if (a == NULL || b == NULL || length < 0) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

void swap(void *x, void *y) {
    if (x == NULL || y == NULL) {
        return;
    }
    int *px = (int *)x;
    int *py = (int *)y;
    int temp = *px;
    *px = *py;
    *py = temp;
}

int main(void) {
    int x_arr[3] = {10, 30, 2000};
    int y_arr[3] = {10, 30, 2000};
    int z_arr[3] = {10, 99, 2000};

    printf("x_arr == y_arr? %d\n", arrays_equal(x_arr, y_arr, 3));
    printf("x_arr == z_arr? %d\n", arrays_equal(x_arr, z_arr, 3));
    printf("NULL check: %d\n", arrays_equal(NULL, y_arr, 3));

    int a = 42;
    int b = 99;
    printf("Before swap: a = %d, b = %d\n", a, b);
    swap(&a, &b);
    printf("After swap:  a = %d, b = %d\n", a, b);

    return 0;
}
