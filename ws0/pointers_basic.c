#include <stdio.h>

int main(void) {
    int n = 10;
    int *ptr_to_n = &n;
    *ptr_to_n += 1;
    printf("n after increment = %d\n", n);

    int arr[3] = {10, 30, 2000};
    int *ptr_to_arr = arr;

    for (int i = 0; i < 3; i++) {
        printf("Element %d: value = %d, address = %p\n",
               i,
               *(ptr_to_arr + i),
               (void *)(ptr_to_arr + i));
    }

    return 0;
}
