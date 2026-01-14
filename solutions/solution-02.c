#include <stdbool.h>
#include <stdio.h>

#define MAX 26  // a..z

static int index_of(const char elements[], int n, char target) {
  for (int i = 0; i < n; i++) {
    if (elements[i] == target) {
      return i;
    }
  }
  return -1;
}

int main(void) {
  int n, m;
  if (scanf("%d %d", &n, &m) != 2 || n > MAX || n < 0 || m < 0) {
    return 1;
  }

  char elements[MAX];
  int pos[MAX];
  for (int i = 0; i < MAX; i++) {
    pos[i] = -1;
  }

  for (int i = 0; i < n; i++) {
    scanf(" %c", &elements[i]);
    if (elements[i] < 'a' || elements[i] > 'z') {
      return 1;
    }
    pos[elements[i] - 'a'] = i;
  }

  bool reach[MAX][MAX] = {false};
  for (int i = 0; i < n; i++) {
    reach[i][i] = true;  // рефлексивное замыкание
  }

  for (int k = 0; k < m; k++) {
    char u, v;
    scanf(" %c %c", &u, &v);
    int ui = index_of(elements, n, u);
    int vi = index_of(elements, n, v);
    if (ui >= 0 && vi >= 0) {
      reach[ui][vi] = true;
    }
  }

  // Транзитивное замыкание отношения покрытия
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      if (!reach[i][k]) {
        continue;
      }
      for (int j = 0; j < n; j++) {
        if (reach[k][j]) {
          reach[i][j] = true;
        }
      }
    }
  }

  bool is_min[MAX];
  bool is_max[MAX];
  for (int i = 0; i < n; i++) {
    bool has_lower = false;
    bool has_upper = false;
    for (int j = 0; j < n; j++) {
      if (i != j && reach[j][i]) {
        has_lower = true;
      }
      if (i != j && reach[i][j]) {
        has_upper = true;
      }
    }
    is_min[i] = !has_lower;
    is_max[i] = !has_upper;
  }

  int least = -1;
  int greatest = -1;
  for (int i = 0; i < n; i++) {
    bool le_all = true;
    bool ge_all = true;
    for (int j = 0; j < n; j++) {
      if (!reach[i][j]) {
        le_all = false;
      }
      if (!reach[j][i]) {
        ge_all = false;
      }
    }
    if (le_all) {
      least = (least == -1) ? i : -2;
    }
    if (ge_all) {
      greatest = (greatest == -1) ? i : -2;
    }
  }

  bool first = true;
  for (int c = 0; c < MAX; c++) {
    int idx = pos[c];
    if (idx >= 0 && is_min[idx]) {
      if (!first) {
        printf(" ");
      }
      printf("%c", (char)('a' + c));
      first = false;
    }
  }
  printf("\n");

  first = true;
  for (int c = 0; c < MAX; c++) {
    int idx = pos[c];
    if (idx >= 0 && is_max[idx]) {
      if (!first) {
        printf(" ");
      }
      printf("%c", (char)('a' + c));
      first = false;
    }
  }
  printf("\n");

  if (least >= 0) {
    printf("%c\n", elements[least]);
  } else {
    printf("-\n");
  }

  if (greatest >= 0) {
    printf("%c\n", elements[greatest]);
  } else {
    printf("-\n");
  }

  return 0;
}