#include <stdbool.h>
#include <stdio.h>

#define MAX 8

static void reverse_range(int arr[], int left, int right) {
  while (left < right) {
    int tmp = arr[left];
    arr[left] = arr[right];
    arr[right] = tmp;
    left++;
    right--;
  }
}

static bool next_permutation(int arr[], int n) {
  int i = n - 2;
  while (i >= 0 && arr[i] >= arr[i + 1]) {
    i--;
  }
  if (i < 0) {
    return false;
  }
  int j = n - 1;
  while (arr[j] <= arr[i]) {
    j--;
  }
  int tmp = arr[i];
  arr[i] = arr[j];
  arr[j] = tmp;
  reverse_range(arr, i + 1, n - 1);
  return true;
}

int main(void) {
  int n;
  if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
    return 1;
  }

  char symbols[MAX];
  for (int i = 0; i < n; i++) {
    scanf(" %c", &symbols[i]);
  }

  int order[MAX];
  for (int i = 0; i < n; i++) {
    order[i] = i;
  }

  bool has_more = true;
  while (has_more) {
    for (int i = 0; i < n; i++) {
      if (i > 0) {
        printf(" ");
      }
      printf("%c", symbols[order[i]]);
    }
    printf("\n");
    has_more = next_permutation(order, n);
  }

  printf("\n");
  return 0;
}