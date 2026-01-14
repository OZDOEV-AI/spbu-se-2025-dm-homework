#include <stdbool.h>
#include <stdio.h>

#define MAX 26  // максимум элементов (a..z)

static int index_of(const char elements[], int n, char target) {
  for (int i = 0; i < n; i++) {
    if (elements[i] == target) {
      return i;
    }
  }
  return -1;
}

static bool is_reflexive(bool adj[][MAX], int n) {
  for (int i = 0; i < n; i++) {
    if (!adj[i][i]) {
      return false;
    }
  }
  return true;
}

static bool is_symmetric(bool adj[][MAX], int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (adj[i][j] && !adj[j][i]) {
        return false;
      }
    }
  }
  return true;
}

static bool is_transitive(bool adj[][MAX], int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (!adj[i][j]) {
        continue;
      }
      for (int k = 0; k < n; k++) {
        if (adj[j][k] && !adj[i][k]) {
          return false;
        }
      }
    }
  }
  return true;
}

static bool is_antisymmetric(bool adj[][MAX], int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i != j && adj[i][j] && adj[j][i]) {
        return false;
      }
    }
  }
  return true;
}

int main(void) {
  int n, m;
  if (scanf("%d %d", &n, &m) != 2 || n > MAX) {
    return 1;
  }

  char elements[MAX];
  for (int i = 0; i < n; i++) {
    // Пробел перед %c съедает перевод строки/пробел между символами
    scanf(" %c", &elements[i]);
  }

  bool adj[MAX][MAX] = {false};
  for (int k = 0; k < m; k++) {
    char u, v;
    scanf(" %c %c", &u, &v);
    int ui = index_of(elements, n, u);
    int vi = index_of(elements, n, v);
    if (ui >= 0 && vi >= 0) {
      adj[ui][vi] = true;
    }
  }

  bool reflexive = is_reflexive(adj, n);
  bool symmetric = is_symmetric(adj, n);
  bool transitive = is_transitive(adj, n);
  bool antisymmetric = is_antisymmetric(adj, n);

  printf("%c%c%c%c\n", reflexive ? 'R' : '*', symmetric ? 'S' : '*',
         transitive ? 'T' : '*', antisymmetric ? 'A' : '*');
  return 0;
}
