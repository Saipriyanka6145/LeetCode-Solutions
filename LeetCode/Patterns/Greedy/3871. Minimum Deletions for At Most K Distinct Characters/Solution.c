int cmp(const void* a, const void* b) { return *(int*)a - *(int*)b; }

int minDeletion(char* s, int k) {
    int f[26] = {0}, del = 0;
    while (*s) f[*s++ - 'a']++;
    qsort(f, 26, sizeof(int), cmp);
    for (int i = 0; i < 26 - k; i++) del += f[i];
    return del;
}