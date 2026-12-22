#include <stdbool.h>
#include <string.h>

static bool vis[41][41][2001];

static bool dfs(char* s1, char* s2, int i, int j, int diff, int n1, int n2) {
    if (i == n1 && j == n2) return diff == 0;
    if (vis[i][j][diff + 1000]) return false;
    vis[i][j][diff + 1000] = true;

    // Expand digits in s1 (adds to diff)
    if (i < n1 && s1[i] >= '1' && s1[i] <= '9') {
        int val = 0;
        for (int k = i; k < n1 && s1[k] >= '1' && s1[k] <= '9'; k++) {
            val = val * 10 + (s1[k] - '0');
            if (dfs(s1, s2, k + 1, j, diff + val, n1, n2)) return true;
        }
        return false;
    }

    // Expand digits in s2 (subtracts from diff)
    if (j < n2 && s2[j] >= '1' && s2[j] <= '9') {
        int val = 0;
        for (int k = j; k < n2 && s2[k] >= '1' && s2[k] <= '9'; k++) {
            val = val * 10 + (s2[k] - '0');
            if (dfs(s1, s2, i, k + 1, diff - val, n1, n2)) return true;
        }
        return false;
    }

    // Consume pending wildcard length
    if (diff > 0) {
        return j < n2 && dfs(s1, s2, i, j + 1, diff - 1, n1, n2);
    }
    if (diff < 0) {
        return i < n1 && dfs(s1, s2, i + 1, j, diff + 1, n1, n2);
    }

    // Both are letters with diff == 0
    return i < n1 && j < n2 && s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0, n1, n2);
}

bool possiblyEquals(char* s1, char* s2) {
    memset(vis, 0, sizeof(vis));
    return dfs(s1, s2, 0, 0, 0, strlen(s1), strlen(s2));
}