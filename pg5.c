#include <stdio.h>
#include <string.h>

#define MAX 100

// string compare
int same(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

int main() {

    FILE *fp;
    char w[50], words[100][20];

    int i, k = 0;

    int countC[100] = {0}, countA[100] = {0};
    int totalC = 0, totalA = 0;
    int docC = 0, docA = 0;

    int mode = 0; // 1 = comedy, 2 = action

    // -------------------------
    // READ CORPUS
    // -------------------------
    fp = fopen("corpus5.txt", "r");

    if (fp == NULL) {
        printf("Error: corpus5.txt not found!\n");
        return 1;
    }

    while (fscanf(fp, "%s", w) != EOF) {

        // detect class labels
        if (same(w, "comedy")) {
            docC++;
            mode = 1;
            continue;
        }

        if (same(w, "action")) {
            docA++;
            mode = 2;
            continue;
        }

        int found = 0;

        // check if word already exists
        for (i = 0; i < k; i++) {
            if (same(words[i], w)) {
                found = 1;
                break;
            }
        }

        // add new word to vocabulary
        if (!found) {
            strcpy(words[k], w);
            i = k;
            k++;
        }

        // count frequencies
        if (mode == 1) {
            countC[i]++;
            totalC++;
        } else if (mode == 2) {
            countA[i]++;
            totalA++;
        }
    }

    fclose(fp);

    // -------------------------
    // SAFETY CHECK
    // -------------------------
    if (docC == 0 || docA == 0) {
        printf("Error: No class labels found in corpus!\n");
        return 1;
    }

    int V = k;

    float pC = (float)docC / (docC + docA);
    float pA = (float)docA / (docC + docA);

    printf("Prior P(C)=%.2f  P(A)=%.2f\n\n", pC, pA);

    // -------------------------
    // READ TEST FILE
    // -------------------------
    fp = fopen("test.txt", "r");

    if (fp == NULL) {
        printf("Error: test.txt not found!\n");
        return 1;
    }

    float PC = pC, PA = pA;

    while (fscanf(fp, "%s", w) != EOF) {

        int c = 0, a = 0;

        // find word in vocabulary
        for (i = 0; i < V; i++) {
            if (same(words[i], w)) {
                c = countC[i];
                a = countA[i];
                break;
            }
        }

        // Laplace smoothing
        float pcw = (float)(c + 1) / (totalC + V);
        float paw = (float)(a + 1) / (totalA + V);

        PC *= pcw;
        PA *= paw;

        printf("%s -> P(C)=%.4f  P(A)=%.4f\n", w, pcw, paw);
    }

    fclose(fp);

    // -------------------------
    // FINAL OUTPUT
    // -------------------------
    printf("\nFinal P(C)=%.6f\n", PC);
    printf("Final P(A)=%.6f\n", PA);

    if (PC > PA)
        printf("Class = Comedy\n");
    else
        printf("Class = Action\n");

    return 0;
}