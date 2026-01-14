#include <stdbool.h>
#include <stdio.h>

#define MAX 26  // a..z

int main(void) {
  int n, m;
  if (scanf("%d %d", &n, &m) != 2 || n < 0 || n > MAX || m < 0) {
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

  bool adj[MAX][MAX] = {false};
  int indegree[MAX] = {0};

  for (int k = 0; k < m; k++) {
    char u, v;
    scanf(" %c %c", &u, &v);
    int ui = (u >= 'a' && u <= 'z') ? pos[u - 'a'] : -1;
    int vi = (v >= 'a' && v <= 'z') ? pos[v - 'a'] : -1;
    if (ui >= 0 && vi >= 0 && !adj[ui][vi]) {
      adj[ui][vi] = true;
      indegree[vi]++;
    }
  }

  bool used[MAX] = {false};
  for (int step = 1; step <= n; step++) {
    int chosen = -1;
    for (int c = 0; c < MAX; c++) {
      int idx = pos[c];
      if (idx >= 0 && !used[idx] && indegree[idx] == 0) {
        chosen = idx;
        break;  // (наименьший лексикографически среди доступных)
      }
    }

    if (chosen < 0) {
      return 1;  // Неверный ввод (цикл или отсутствуют ребра)
    }

    used[chosen] = true;
    printf("%c %d\n", elements[chosen], step);

    for (int v = 0; v < n; v++) {
      if (adj[chosen][v]) {
        indegree[v]--;
      }
    }
  }

  return 0;
}