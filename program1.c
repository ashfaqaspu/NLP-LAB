#include <stdio.h>
#include <string.h>

// string compare
int st_cmp(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// string copy
void st_cpy(char c[], char d[]) {
    int i = 0;
    while (d[i] != '\0') {
        c[i] = d[i];
        i++;
    }
    c[i] = '\0';
}

int main() {
    char test[20][20], line[200];
    int i = 0, j = 0, k = 0, w = 0;
    float prob = 1.0;

    printf("Enter the test sentence:\n");
    fgets(line, 200, stdin);

    // split test sentence into words
    while (line[i] != '\0') {
        if (line[i] != ' ' && line[i] != '\n') {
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

    w = k;

    // process each bigram
    for (int t = 0; t < w - 1; t++) {

        int bi = 0, uni = 0;

        FILE *fp = fopen("corpus1.txt", "r");

        while (fgets(line, 200, fp)) {

            char prev[20] = "";
            char word[20];
            i = 0;
            j = 0;

            while (line[i] != '\0') {

                if (line[i] != ' ' && line[i] != '\n') {
                    word[j++] = line[i];
                } else {
                    if (j > 0) {
                        word[j] = '\0';

                        if (st_cmp(word, test[t]))
                            uni++;

                        if (st_cmp(prev, test[t]) &&
                            st_cmp(word, test[t + 1]))
                            bi++;

                        st_cpy(prev, word);
                        j = 0;
                    }
                }
                i++;
            }

            // process last word in line
            if (j > 0) {
                word[j] = '\0';

                if (st_cmp(word, test[t]))
                    uni++;

                if (st_cmp(prev, test[t]) &&
                    st_cmp(word, test[t + 1]))
                    bi++;

                st_cpy(prev, word);
            }
        }

        fclose(fp);

        float p = 0.0;
        if (uni != 0)
            p = (float)bi / uni;

        prob *= p;

        printf("P(%s | %s) = %d/%d = %.4f\n",
               test[t + 1], test[t], bi, uni, p);
    }

    printf("\nFinal Probability = %.6f\n", prob);

    return 0;
}