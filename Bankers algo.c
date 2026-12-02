#include <stdio.h>
int main() {
    int P, R, i, j, k, n = 0, a[10][10], m[10][10], d[10][10], w[10], f[10] = {0}, s[10];
    printf("Processes & resources: ");
    scanf("%d %d", &P, &R);
    printf("Allocation matrix:\n");
    for (i = 0; i < P; i++) for (j = 0; j < R; j++) scanf("%d", &a[i][j]);
    printf("Max matrix:\n");
    for (i = 0; i < P; i++) for (j = 0; j < R; j++) { scanf("%d", &m[i][j]); d[i][j] = m[i][j] - a[i][j]; }
    printf("Available:\n");
    for (j = 0; j < R; j++) scanf("%d", &w[j]);

    printf("\nProcess  Allocation  Max  Need\n");
    for (i = 0; i < P; i++) {
        printf("P%d       ", i);
        for (j = 0; j < R; j++) printf("%d ", a[i][j]);
        printf("   ");
        for (j = 0; j < R; j++) printf("%d ", m[i][j]);
        printf("   ");
        for (j = 0; j < R; j++) printf("%d ", d[i][j]);
        printf("\n");
    }
    printf("\nAvailable: ");
    for (j = 0; j < R; j++) printf("%d ", w[j]);
    printf("\n\n");

    for (k = 0; k < P; k++)
        for (i = 0; i < P; i++) {
            if (f[i]) continue;
            for (j = 0; j < R && d[i][j] <= w[j]; j++);
            if (j == R) {
                for (j = 0; j < R; j++) w[j] += a[i][j];
                f[i] = 1; s[n++] = i;
                printf("P%d runs -> Available = ", i);
                for (j = 0; j < R; j++) printf("%d ", w[j]);
                printf("\n");
            }
        }
    if (n < P) { printf("\nNOT safe (deadlock possible)\n"); return 1; }
    printf("\nSAFE. Sequence: ");
    for (i = 0; i < P; i++) printf("P%d%s", s[i], i < P - 1 ? " -> " : "\n");
    return 0;
}
