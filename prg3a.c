#include <stdio.h>
#include <string.h>

// length function
int length(char a[]) {
    int i = 0;
    while (a[i] != '\0')
        i++;
    return i;
}

// string equal
int equal(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// endswith
int endswith(char word[], char suffix[]) {
    int lw = length(word);
    int ls = length(suffix);

    if (ls > lw)
        return 0;

    int i = lw - ls;

    for (int j = 0; j < ls; j++) {
        if (word[i + j] != suffix[j])
            return 0;
    }
    return 1;
}

// check uppercase
int is_upper(char word[]) {
    int i = 0;
    while (word[i] != '\0') {
        if (word[i] >= 'a' && word[i] <= 'z')
            return 0;
        i++;
    }
    return 1;
}

// tagging rules
void tag(char word[]) {

    if (equal(word, "the") || equal(word, "The") || equal(word, "a"))
        printf("%s/DT ", word);

    else if (equal(word, "and") || equal(word, "or") || equal(word, "but"))
        printf("%s/CC ", word);

    else if (endswith(word, "ing") || endswith(word, "ed"))
        printf("%s/VB ", word);

    else if (endswith(word, "able") || endswith(word, "ful"))
        printf("%s/JJ ", word);

    else if (is_upper(word))
        printf("%s/NNP ", word);

    else
        printf("%s/NN ", word);
}

int main() {

    FILE *fp;
    char line[200];
    char word[50];

    int i, j, sentence = 1;

    fp = fopen("corpus3.txt", "r");

    if (fp == NULL) {
        printf("File not found\n");
        return 0;
    }

    while (fgets(line, 200, fp)) {

        printf("\nSentence %d:\n", sentence++, line);

        i = 0;
        j = 0;

        while (1) {

            if (line[i] != ' ' && line[i] != '\n' && line[i] != '\0') {
                word[j++] = line[i];
            } else {
                if (j > 0) {
                    word[j] = '\0';
                    tag(word);
                    j = 0;
                }
            }

            if (line[i] == '\0')
                break;

            i++;
        }

        printf("\n");
    }

    fclose(fp);
    return 0;
}