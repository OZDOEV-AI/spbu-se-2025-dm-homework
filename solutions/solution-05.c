#include <stdio.h>

#define MAX 8

int main(void) {
  int n, k;
  if (scanf("%d %d", &n, &k) != 2 || n < 1 || n > MAX || k < 1 || k > n) {
    return 1;
  }

  char symbols[MAX];
  for (int i = 0; i < n; i++) {
    scanf(" %c", &symbols[i]);
  }

  int idx[MAX];
  for (int i = 0; i < k; i++) {
    idx[i] = i;
  }

  while (1) {
    for (int i = 0; i < k; i++) {
      if (i > 0) {
        printf(" ");
      }
      printf("%c", symbols[idx[i]]);
    }
    printf("\n");

    int p = k - 1;
    while (p >= 0 && idx[p] == n - k + p) {
      p--;
    }
    if (p < 0) {
      break;
    }
    idx[p]++;
    for (int i = p + 1; i < k; i++) {
      idx[i] = idx[i - 1] + 1;
    }
  }

  printf("\n");
  return 0;
}