#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define MAX_WORDS 500

// string compare
int my_strcmp(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// string copy
void my_strcpy(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// delimiter check
int is_delimiter(char ch) {
    if (ch == ' ' || ch == '\n' || ch == ',' || ch == '.' ||
        ch == '?' || ch == '!' )
        return 1;
    return 0;
}

int main() {
    char test[50][50];
    char line[200];
    char vocab[500][50];

    int v = 0;
    int i, j, k = 0;

    float probability = 1.0;

    printf("Enter test sentence:\n");
    fgets(line, 200, stdin);

    // ---- Split test sentence ----
    i = 0; j = 0;
    while (line[i] != '\0') {
        if (!is_delimiter(line[i])) {
            test[k][j++] = line[i];
        } else {
            if (j > 0) {
                test[k][j] = '\0';
                k++;
                j = 0;
            }
        }
        i++;
    }
    if (j > 0) {
        test[k][j] = '\0';
        k++;
    }

    // ---- Build Vocabulary ----
    FILE *fp = fopen("corpus2.txt", "r");
    if (fp == NULL) {
        printf("Corpus file not found!\n");
        return 0;
    }

    while (fgets(line, 200, fp)) {
        char word[50];
        i = 0; j = 0;

        while (line[i] != '\0') {
            if (!is_delimiter(line[i])) {
                word[j++] = line[i];
            } else {
                if (j > 0) {
                    word[j] = '\0';

                    int found = 0;
                    for (int x = 0; x < v; x++) {
                        if (my_strcmp(vocab[x], word)) {
                            found = 1;
                            break;
                        }
                    }

                    if (!found) {
                        my_strcpy(vocab[v], word);
                        v++;
                    }
                    j = 0;
                }
            }
            i++;
        }
    }
    fclose(fp);

    // ---- Bigram with Laplace ----
    for (int t = 0; t < k - 1; t++) {

        int uc = 0; // unigram count
        int bc = 0; // bigram count

        fp = fopen("corpus2.txt", "r");

        while (fgets(line, 200, fp)) {
            char prev[50] = "";
            char word[50];
            i = 0; j = 0;

            while (line[i] != '\0') {
                if (!is_delimiter(line[i])) {
                    word[j++] = line[i];
                } else {
                    if (j > 0) {
                        word[j] = '\0';

                        if (my_strcmp(word, test[t]))
                            uc++;

                        if (my_strcmp(prev, test[t]) &&
                            my_strcmp(word, test[t + 1]))
                            bc++;

                        my_strcpy(prev, word);
                        j = 0;
                    }
                }
                i++;
            }
        }
        fclose(fp);

        // Laplace smoothing
        float p = (float)(bc + 1) / (uc + v);

        printf("P(%s | %s) = (%d+1)/(%d+%d) = %.4f\n",
               test[t + 1], test[t], bc, uc, v, p);

        probability *= p;
    }

    printf("\nFinal Probability = %.6f\n", probability);
    printf("Vocabulary size (V) = %d\n", v);

    return 0;
}