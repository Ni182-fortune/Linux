#include <stdio.h>

void separate_odd_even(int arr[], int len) {
    int odd_idx = 0;
    for (int idx = 0; idx < len; idx++) {   // idx索引用于遍历数组
        if (arr[idx] % 2 != 0) {    
            // idx索引找到了一个奇数,就和odd_loc位置的元素交换
            if (idx != odd_idx) {
                int tmp = arr[idx];
                arr[idx] = arr[odd_idx];
                arr[odd_idx] = tmp;
                odd_idx++;
            }
        }
    }
}

int main(void) {
    int arr[] = { 1, 10, 22, 3, 132, 42, 23, 324, 5, 645, 10, 222 };
    int len = sizeof(arr) / sizeof(arr[0]);
    separate_odd_even(arr, len);
    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
