#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT 2000
#define MAX_WORDS 500
#define MAX_WORD_LENGTH 50
#define MAX_POSITIONS 100

struct wordinfo {
    char word[MAX_WORD_LENGTH];
    int count;
    int length;
    int position[MAX_POSITIONS];
    int poscount;
};

struct wordinfo dictionary[MAX_WORDS];
int wordcount = 0;

void cleanword(char *word) {
    int i, j = 0;
    char temp[MAX_WORD_LENGTH];
    for (i = 0; word[i] != '\0'; i++) {
        if (isalpha(word[i])) {
            temp[j++] = tolower(word[i]);
        }
    }
    temp[j] = '\0';
    strcpy(word, temp);
}

void addword(char *word, int position) {
    if (strlen(word) == 0) return;

    for (int i = 0; i < wordcount; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            dictionary[i].count++;
            if (dictionary[i].poscount < MAX_POSITIONS)
                dictionary[i].position[dictionary[i].poscount++] = position;
            return;
        }
    }

    if (wordcount < MAX_WORDS) {
        strcpy(dictionary[wordcount].word, word);
        dictionary[wordcount].count = 1;
        dictionary[wordcount].length = strlen(word);
        dictionary[wordcount].position[0] = position;
        dictionary[wordcount].poscount = 1;
        wordcount++;
    }
}

void analyzetext(char *text) {
    char *token;
    int position = 1;

    token = strtok(text, " ");
    while (token != NULL) {
        cleanword(token);
        addword(token, position);
        position++;
        token = strtok(NULL, " ");
    }
}

void displaydictionary() {
    printf("\n----- Dictionary -----\n");
    for (int i = 0; i < wordcount; i++) {
        printf("Word: %s | Count: %d | Length: %d | Positions: ",
               dictionary[i].word, dictionary[i].count, dictionary[i].length);
        for (int j = 0; j < dictionary[i].poscount; j++) {
            printf("%d ", dictionary[i].position[j]);
        }
        printf("\n");
    }
}

void searchexact(char *word) {
    cleanword(word);
    for (int i = 0; i < wordcount; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            printf("Found: %s | Count: %d | Length: %d | Positions: ",
                   dictionary[i].word, dictionary[i].count, dictionary[i].length);
            for (int j = 0; j < dictionary[i].poscount; j++) {
                printf("%d ", dictionary[i].position[j]);
            }
            printf("\n");
            return;
        }
    }
    printf("Word not found.\n");
}

void searchpartial(char *word) {
    cleanword(word);
    int found = 0;
    for (int i = 0; i < wordcount; i++) {
        if (strstr(dictionary[i].word, word) != NULL) {
            printf("Match: %s | Count: %d | Length: %d\n",
                   dictionary[i].word, dictionary[i].count, dictionary[i].length);
            found = 1;
        }
    }
    if (!found) printf("No matching word found.\n");
}

void showstatistics() {
    if (wordcount == 0) {
        printf("Dictionary is empty.\n");
        return;
    }

    int totalwords = 0, totallength = 0;
    int maxlength = 0, minlength = MAX_WORD_LENGTH;
    int maxfreq = 0;
    char longest[MAX_WORD_LENGTH], shortest[MAX_WORD_LENGTH], mostfreq[MAX_WORD_LENGTH];

    for (int i = 0; i < wordcount; i++) {
        totalwords += dictionary[i].count;
        totallength += dictionary[i].length * dictionary[i].count;

        if (dictionary[i].length > maxlength) {
            maxlength = dictionary[i].length;
            strcpy(longest, dictionary[i].word);
        }

        if (dictionary[i].length < minlength) {
            minlength = dictionary[i].length;
            strcpy(shortest, dictionary[i].word);
        }

        if (dictionary[i].count > maxfreq) {
            maxfreq = dictionary[i].count;
            strcpy(mostfreq, dictionary[i].word);
        }
    }

    printf("Total number of words: %d\n", totalwords);
    printf("Number of unique words: %d\n", wordcount);
    printf("Average word length: %.2f\n", (float)totallength / totalwords);
    printf("Longest word: %s\n", longest);
    printf("Shortest word: %s\n", shortest);
    printf("Most frequent word: %s (%d times)\n", mostfreq, maxfreq);
}

void wordcloud() {
    printf("Word cloud:\n");
    for (int i = 0; i < wordcount; i++) {
        printf("%s: ", dictionary[i].word);
        for (int j = 0; j < dictionary[i].count; j++) printf("*");
        printf("\n");
    }
}

int main() {
    int choice;
    char text[MAX_TEXT];

    do {
        printf("\n===== Main Menu =====\n");
        printf("1. Enter text and analyze\n");
        printf("2. Display dictionary\n");
        printf("3. Search exact word\n");
        printf("4. Search partial word\n");
        printf("5. Statistics\n");
        printf("6. Analyses (word cloud)\n");
        printf("7. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                wordcount = 0;
                printf("Enter text (up to 2000 chars):\n");
                fgets(text, MAX_TEXT, stdin);
                analyzetext(text);
                printf("Text analyzed successfully!\n");
                break;
            case 2: displaydictionary(); break;
            case 3:
                printf("Enter word to search: ");
                scanf("%s", text);
                searchexact(text);
                break;
            case 4:
                printf("Enter partial word: ");
                scanf("%s", text);
                searchpartial(text);
                break;


            case 5: showstatistics();
            break;
            case 6: wordcloud();
            break;
            case 7: printf("Goodbye!\n");
            break;
            default: printf("Invalid choice\n");
        }

    } while (choice != 7);

    return 0;
}

