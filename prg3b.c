#include <stdio.h>
#include <string.h>

#define MAX 100

// structure
struct wordtag {
    char word[50];
    char tag[10];
    int count;
};

struct wordtag wt[MAX];
int size = 0;

// string compare
int isEqual(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// string copy
void copy(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// add word-tag
void addWordTag(char word[], char tag[]) {
    for (int i = 0; i < size; i++) {
        if (isEqual(wt[i].word, word) && isEqual(wt[i].tag, tag)) {
            wt[i].count++;
            return;
        }
    }

    copy(wt[size].word, word);
    copy(wt[size].tag, tag);
    wt[size].count = 1;
    size++;
}

// total count of word
int getTotalCount(char word[]) {
    int total = 0;

    for (int i = 0; i < size; i++) {
        if (isEqual(wt[i].word, word)) {
            total += wt[i].count;
        }
    }
    return total;
}

// get best tag
void getTag(char word[], char result[]) {
    int found = 0;
    float maxprob = 0.0, prob;

    int total = getTotalCount(word);

    for (int i = 0; i < size; i++) {
        if (isEqual(wt[i].word, word)) {

            prob = (float)wt[i].count / total;

            if (prob > maxprob) {
                maxprob = prob;
                copy(result, wt[i].tag);
                found = 1;
            }
        }
    }

    if (!found) {
        result[0] = 'N';
        result[1] = 'N';
        result[2] = '\0';
    }
}

// training data (same as your notebook)
void train() {

    addWordTag("The", "DT");
    addWordTag("automobile", "NN");
    addWordTag("industry", "NN");
    addWordTag("of", "IN");
    addWordTag("India", "NNP");
    addWordTag("are", "VB");
    addWordTag("improving", "VB");

    addWordTag("The", "DT");
    addWordTag("government", "NN");
    addWordTag("announced", "VB");
    addWordTag("a", "DT");
    addWordTag("new", "JJ");
    addWordTag("transportation", "NN");
    addWordTag("policy", "NN");
    addWordTag("quickly", "RB");

    addWordTag("The", "DT");
    addWordTag("services", "NN");
    addWordTag("and", "CC");
    addWordTag("happiness", "NN");
    addWordTag("of", "IN");
    addWordTag("people", "NN");
    addWordTag("were", "VB");
    addWordTag("visible", "JJ");
    addWordTag("in", "IN");
    addWordTag("their", "PRP");
    addWordTag("actions", "NN");
}

// tag sentence
void tagSentence(char sentence[]) {

    int i = 0, j = 0;
    char word[50], tag[10];

    while (1) {

        if (sentence[i] == ' ' || sentence[i] == '\0' || sentence[i] == '\n') {

            word[j] = '\0';

            if (j > 0) {
                getTag(word, tag);
                printf("%s/%s ", word, tag);
                j = 0;
            }

            if (sentence[i] == '\0')
                break;

        } else {
            word[j++] = sentence[i];
        }

        i++;
    }
}

// main
int main() {

    char sentence[100];

    train();

    printf("Enter sentence:\n");
    fgets(sentence, 100, stdin);

    tagSentence(sentence);

    return 0;
}
