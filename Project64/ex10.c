#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    char gender;
    int korean;
    int english;
    int math;
    int product; // 세 과목 곱 저장
} Student;

/* ---------------------------
   Merge Sort (비교 횟수 계산)
   --------------------------- */
long long merge_comparisons = 0;

void merge(int arr[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = 0;

    int size = right - left + 1;
    int* temp = (int*)malloc(sizeof(int) * size);

    while (i <= mid && j <= right) {
        merge_comparisons++; // 비교 발생
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }

    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (i = left, k = 0; i <= right; i++, k++)
        arr[i] = temp[k];

    free(temp);
}

void merge_sort(int arr[], int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

/* ---------------------------
   Binary Search (비교 횟수)
   --------------------------- */
int binary_search(int arr[], int n, int target, long long* count) {
    int left = 0, right = n - 1;

    while (left <= right) {
        (*count)++; // 비교 1번 발생
        int mid = (left + right) / 2;

        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

/* ---------------------------
   Linear Search (비교 횟수)
   --------------------------- */
int linear_search(int arr[], int n, int target, long long* count) {
    for (int i = 0; i < n; i++) {
        (*count)++; // 비교 발생
        if (arr[i] == target) return i;
    }
    return -1;
}

int main() {

    /* ---------------------------
       예시 데이터 (직접 입력 or CSV 대체)
       --------------------------- */
    Student s[5] = {
        {100001, "Liam", 'M', 89, 16, 66},
        {100002, "Emma", 'F', 46, 27, 4},
        {100003, "Noah", 'M', 44, 58, 52},
        {100004, "Olivia", 'F', 3, 2, 26},
        {100005, "Ava", 'F', 41, 88, 58}
    };

    int n = 5;

    /* 1. PRODUCT 계산 */
    int* products = (int*)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++) {
        s[i].product = s[i].korean * s[i].english * s[i].math;
        products[i] = s[i].product;
    }

    /* 2. 임의 값 택 → 여기서는 예시로 직접 지정 */
    int target;
    printf("탐색할 임의 값 입력: ");
    scanf("%d", &target);

    long long linear_cnt = 0;
    linear_search(products, n, target, &linear_cnt);

    /* 3. 정렬 + 이진 탐색 */
    merge_comparisons = 0;
    merge_sort(products, 0, n - 1);

    long long binary_cnt = 0;
    binary_search(products, n, target, &binary_cnt);

    long long total_sort_binary = merge_comparisons + binary_cnt;

    /* 결과 출력 */
    printf("\n===== 결과 =====\n");
    printf("순차 탐색 비교 횟수: %lld\n", linear_cnt);
    printf("정렬 비교 횟수: %lld\n", merge_comparisons);
    printf("이진 탐색 비교 횟수: %lld\n", binary_cnt);
    printf("정렬 + 이진 탐색 비교 횟수: %lld\n", total_sort_binary);

    free(products);
    return 0;
}
