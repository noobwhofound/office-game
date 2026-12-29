#include <stdlib.h>
#include <time.h>

int min(int a, int b) {
    return (a < b) ? a : b;
}

int rand_range(int a, int b) {
    int r = (rand() % (b - a + 1)) + a;
    return r;
}

int *generate_inputs(int level, int *arr_size) {
    srand(time(NULL));
    switch (level) {
        case 0 : {
            *arr_size = rand_range(3, 5);
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        case 1: {
            int x = rand_range(1, 3);
            *arr_size = (x * 2) + 2;
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        case 2: {
            int x = rand_range(3, 5);
            *arr_size = x + 1;
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            arr[0] = rand_range(1, 5);
            for (int i = 1; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        case 3: {
            *arr_size = rand_range(3, 5);
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        case 4: {
            *arr_size = 2;
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 5);
            }
            return arr;
        }

        case 5: {
            *arr_size = 4;
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        case 6: {
            *arr_size = 11;
            int *arr = (int *)malloc(*arr_size * sizeof(int));
            for (int i = 0; i < *arr_size; i++) {
                arr[i] = rand_range(1, 9);
            }
            return arr;
        }

        default : {
            *arr_size = 0;
            return NULL;
        }
    }
}

int *generate_outputs(int level, int arr[], int arr_size, int *return_size) {
    switch (level) {
        case 0: {
            *return_size = arr_size;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            for (int i = 0; i < *return_size; i++) {
                return_arr[i] = arr[i];
            }
            return return_arr;
        }

        case 1: {
            *return_size = arr_size / 2;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            int cnt = 0;
            for (int i = 0; i < *return_size; i += 2) {
                return_arr[cnt] = arr[i] + arr[i + 1];
                cnt++; 
            }
            return return_arr;
        }

        case 2 : {
            *return_size = arr_size - 1;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            for (int i = 0; i < *return_size; i++) {
                return_arr[i] = arr[i + 1] + arr[0];
            }
            return return_arr;
        }

        case 3: {
            *return_size = arr_size;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            for (int i = 0; i < *return_size; i++) {
                return_arr[i] = -arr[i];
            }
            return return_arr;
        }

        case 4: {
            *return_size = 5;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            int a = arr[0];
            int b = arr[1];
            return_arr[0] = a;
            return_arr[1] = b;
            return_arr[2] = a + b;
            return_arr[3] = a + b * 2;
            return_arr[4] = a * 2 + b * 3;
            return return_arr;
        }

        case 5: {
            *return_size = 4;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            int a1 = arr[0];
            int b1 = arr[1];
            int a2 = arr[2];
            int b2 = arr[3];

            return_arr[0] = a1 - b1;
            return_arr[1] = b1 - a1;
            return_arr[2] = a2 - b2;
            return_arr[3] = b2 - a2;
            return return_arr;
        }

        case 6: {
            *return_size = arr_size;
            int *return_arr = (int *)malloc(*return_size * sizeof(int));
            for (int i = 0; i < *return_size; i++) {
                return_arr[i] = arr[arr_size - i - 1];
            }
            return return_arr;     
        }

        default : {
            *return_size = 0;
            return NULL;
        }
    }
}