#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LETTERS 50

// function to check if a word can be formed from given letters 
int canFormWord(const char *word, const char *letters){
    int letterCount[26] = {0};
    int wordCount[26] = {0};

    //count available letters
    for(int i = 0; letters[i]; i++){
        if (isalpha(letters[i])){
            letterCount[tolower(letters[i]) - 'a']++;
        }
    }

    //count letters needed for word
    for(int i = 0; word[i]; i++){
        if (isalpha(word[i])){
            wordCount[tolower(word[i]) - 'a']++;
        }
    }

    //check if we have enough of each letter 
    for(int i = 0; i < 26; i++){
        if(wordCount[i] > letterCount[i]){
            return 0; // cannot form word
        }
    }

    return 1;
}

int main(){
    char letters[MAX_LETTERS];
    char word[MAX_WORD_LENGTH];
    int minLength = 2;
    int foundCount = 0;

    printf("=== Word Finder ===\n");
    printf("Enter random letters (e.g., a d c u i g): ");
    fgets(letters, sizeof(letters), stdin);
    letters[strcspn(letters, "\n")] = 0; // remove newline

    printf("Enter minimum word length (default 2): ");
    char input[10];
    fgets(input, sizeof(input), stdin);
    if(input[0] != '\n'){
        minLength = atoi(input);
    }

    //try to open dictionary file 
    FILE *dict = fopen("/usr/share/dict/words", "r");
    if (!dict){
        // try other locations 
        printf("\nError: Could not open dictionary file.\n");
        printf("On Linux/Mac: /usr/share/dict/words should exist\n");
        printf("On Windows: Download a words.txt file and update the path\n");
        return 1;
    }

    printf("\nSearching for words...\n");
    printf("=====================================\n");

    while (fgets(word, sizeof(word), dict)){
        word[strcspn(word, "\n")] = 0; // remove newline
        
        //skip short words and none alphabetic words
        int len = strlen(word);
        if(len < minLength)
            continue;

        //check if word contains only letters
        int validWord = 1;
        for (int i = 0; word[i]; i++){
            if (!isalpha(word[i])){
                validWord = 0;
                break;
            }
        }

        if (!validWord)
            continue;
        
        //check if word can be formed 
        if (canFormWord(word, letters)){
            printf("%-20s (length: %d)\n", word, len);
            foundCount++;
        }
        

    }

    fclose(dict);

    printf("=====================================\n");
    printf("Found %d words!\n", foundCount);

    return 0;

}