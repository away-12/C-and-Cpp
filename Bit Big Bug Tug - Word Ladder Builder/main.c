/*-----------------------------------------------------------------------------------------
Program 3: Bit Big Bug Tug - Word ladder Builder
Course: CS 211, Fall 2024, UIC
Author: Arya Wayal
-------------------------------------------------------------------------------------------
Description: A word ladder is a bridge between one word and another, formed by changing 
one letter at a time, with the constraint that at each step thw sequence of letters 
still forms a valid word.
-----------------------------------------------------------------------------------------*/ 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

//counts character differences betwween two strings
int strCmpCnt(char* word1, char* word2) {
    int count=0;
    while(*word1 != '\0'|| *word2 != '\0'){ //compare till both strings end
        if(*word1 != *word2 ){
            count++;
        }
        if(*word1 != '\0'){
            word1++;
        }
        if(*word2 != '\0'){
            word2++;
        }
    }
    return count;
}

//finds the first index of difference between two strings
int strCmpInd(char* word1, char* word2) {

    int index=0;
    while(*word1 != '\0'&& *word2 != '\0'){
        if(*word1 != *word2){
            return index; //return index of first difference 
        }  
        word1++;
        word2++;
        index++;
    }
    if(*word1 != '\0' || *word2 != '\0'){
        return index;
    }
    return -1; 
}

//appends a new word to the dynamic array of words
void appendWord(char*** pWords, int* pNumWords, int* pMaxWords, char* newWord) {

    // if number of words reaches maxinum,resize the array
    if(*pNumWords >= *pMaxWords){
       *pMaxWords *= 2;
       char** temp=(char**)realloc(*pWords,*pMaxWords * sizeof(char*));
       if(temp==NULL){
          printf("Memory allocation failed while resizing word array.\n");
          return;
       }
       *pWords=temp;
    }
    //allocate memory to new word and add it to the array
    (*pWords)[*pNumWords]=(char*)malloc((strlen(newWord)+1)*sizeof(char));
    if((*pWords)[*pNumWords]== NULL){
        printf("Memory allocation failed while adding a new word.\n");
        return;
    }
    strcpy((*pWords)[*pNumWords], newWord);
    (*pNumWords)++;
    
}

//linear search for word in the dictionary
int linSearchForWord(char** words, int numWords, char* findWord) { 
    int i=0;
    while(i < numWords){
        if(strcmp(words[i], findWord)==0){
            return i;//return index if word is found
        }
        i++;
    }
    return -99; 
}

// validates a word before adding it to the word ladder
bool checkForValidWord(char** words, int numWords, int wordLen, char** ladder, int ladderHeight, char* aWord) {

    if(strcmp(aWord, "DONE")==0){
        printf("Stopping with an incomplete word ladder...\n");
        return true;
    }
    //check if word length is correct
    if(strlen(aWord) != wordLen){
        printf("Entered word does NOT have the correct length. Try again...\n");
        return false;
    }
    if(linSearchForWord(words, numWords, aWord)== -99){
        printf("Entered word NOT in dictionary. Try again...\n");
        return false;

    }
    if (ladderHeight > 0 && strCmpCnt(ladder[ladderHeight-1], aWord)!= 1){
        printf("Entered word is NOT a one-character change from the previous word. Try again...\n");
        return false;
    }
    printf("Entered word is valid and will be added to the word ladder.\n");
    return true;
}

//check if the ladder is complete
bool isLadderComplete(char** ladderWords, int height, char* finalWord) {

    if (height > 0){
        if(strcmp(ladderWords[height - 1], finalWord)==0){
            return true;
        }
    }
    return false; // ladder is incomplete or the height is 0
}

//displays the incomplete ladder
void displayIncompleteLadder(char** ladderWords, int height) {
    printf("  ...\n  ...\n  ...\n");
    // print each word in reverse order 
    for(int i= height -1;i >= 0; i--){
        printf("  %s\n",ladderWords[i]);
    }

}

//outputs the full comparison ladder,showing the indices where character differ
void displayCompleteLadder(char** ladderWords, int height, int wordLen) {

    printf("  %s\n",ladderWords[height - 1]);

    for (int i=height - 1; i > 0; --i){
        int index=strCmpInd(ladderWords[i], ladderWords[i-1]);
        printf("  ");
        for(int j=0;j < wordLen ;j++){
            if (j == index)
                printf("^");
            else
                printf(" ");        
        }
        printf("\n");
        
        printf("  %s\n",ladderWords[i-1]);
    }
    
}


int main(int argc, char* argv[]) {

    printf("\nProcessing command-line arguments...\n");

    int wordLen = 0;
    int maxLadder = 1;
    char dict[100] = "notAfile";     
    char startWord[30] = "notAword";
    char finalWord[30] = "notValid"; 

    

    for (int i=1; i < argc; i++){
        if (strcmp(argv[i], "-n")==0 && i+1 < argc){
            wordLen= atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-m")==0 && i+1 < argc){
            maxLadder=atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-d")==0 && i+1 < argc){
            strncpy(dict, argv[++i], sizeof(dict));
        }
        else if (strcmp(argv[i], "-s")==0 && i+1 < argc){
            strncpy(startWord, argv[++i], sizeof(startWord));
        }
        else if (strcmp(argv[i], "-f")==0 && i+1 < argc){
            strncpy(finalWord, argv[++i], sizeof(finalWord));
        }

    }
    printf("Interactively (re)setting invalid parameters:\n");

    // set word length using interactive user-input if necessary
    int numInputs = 1;
    while (numInputs > 0 && (wordLen < 2 || wordLen > 20)) {
        printf("Invalid word length = %d\n", wordLen);
        printf("Enter a valid word length (must be 2-20): ");
        numInputs = scanf("%d",&wordLen);
        printf("\n");
    }
    if (numInputs == 0) {
        printf("Invalid input. Cannot set program parameters. Terminating program...\n");
        return 0;
    }


    // set max ladder height using interactive user-input if necessary
    numInputs = 1;
    while (numInputs > 0 && maxLadder < 2) {
        printf("Invalid max ladder height = %d\n", maxLadder);
        printf("Enter a valid max ladder height (must be >1): ");
        numInputs = scanf("%d",&maxLadder);
        printf("\n");
    }
    if (numInputs == 0) {
        printf("Invalid input. Cannot set program parameters. Terminating program...\n");
        return 0;
    }

    // interactive user-input sets the dictionary file;
    //  check that file exists; if not, user enters another file
    FILE* fileTry = fopen(dict,"r");
    numInputs = 1;
    while (numInputs > 0 && fileTry == NULL) {
        printf("Dictionary file %s not found...\n", dict);
        printf("Enter filename for dictionary: ");
        numInputs = scanf("%s", dict);
        printf("\n");
        fileTry = fopen(dict,"r");
    }
    fclose(fileTry);
    if (numInputs == 0) {
        printf("Invalid input. Cannot set program parameters. Terminating program...\n");
        return 0;
    }
    
    // build the [words] array, a heap-allocated array of C-strings
    // where the words are a read-in from the dictionary file
    // and only those words of the desired length [wordLen] 

    int numWords = 0; // initially, no words in the array
    int maxWords = 4; // initially, capacity = 4

    char** words = (char**)malloc(maxWords*sizeof(char*));

    
    FILE* file=fopen(dict, "r");
    if (file == NULL){
        printf("Error: Could not open dictionary file %s.\n", dict);
        return -1;
    }
    char word[30];
    while(fscanf(file,"%s",word)==1){
        if(strlen(word)==wordLen){
            appendWord(&words, &numWords, &maxWords, word);
        }
    }
    fclose(file);

    printf("The dictionary contains %d words of length %d.\n",numWords,wordLen);
    printf("Max size of the dynamic words array is %d.\n",maxWords);
    printf("\n");

    // end program if file does not have at least two words of desired length
    if (numWords < 2) {
        printf("Dictionary %s contains insufficient %d-letter words...\n",dict,wordLen);
        printf("Terminating program...\n");
        return -1;
    }

    // resetting start word using interactive user-input if necessary
    numInputs = 1;
    while (numInputs > 0 && linSearchForWord(words,numWords,startWord) < 0) {
        printf("Start word %s is not valid...\n", startWord);
        printf("Enter a valid start word: ");
        numInputs = scanf("%s", startWord);
        printf("\n");
    }
    if (numInputs == 0) {
        printf("Invalid input. Cannot set program parameters. Terminating program...\n");
        return 0;
    }

    // resetting final word using interactive user-input if necessary
    numInputs = 1;
    while (numInputs > 0 && linSearchForWord(words,numWords,finalWord) < 0 ) {
        printf("Final word %s is not valid...\n", finalWord);
        printf("Enter a valid final word: ");
        numInputs = scanf("%s", finalWord);
        printf("\n");
    }
    if (numInputs == 0) {
        printf("Invalid input. Cannot set program parameters. Terminating program...\n");
        return 0;
    }


    printf("\nWelcome to the CS 211 Word Ladder Builder!\n");
    printf("\n"); 

    printf("Your goal is to make a word ladder between two ");
    printf("%d-letter words: \n  %s -> %s\n\n",wordLen, startWord,finalWord);  
    
    // Allocating the word ladder for the maximum allowed height
    char** ladder = (char**)malloc(maxLadder*sizeof(char*));

    int ladderHeight = 0; // initially, the ladder is empty
    
    // add the start word to the ladder, i.e. the "bottom rung"
    appendWord(&ladder,&ladderHeight,&maxLadder,startWord);
    
    char aWord[30] = "XYZ";
    printf("\n");

    
    while ( ladderHeight < maxLadder && strcmp(aWord, "DONE")!=0 && !isLadderComplete(ladder, ladderHeight, finalWord)) {   // modify this line 
        printf("The goal is to reach the final word: %s\n",finalWord);
        printf("The ladder is currently: \n");
        displayIncompleteLadder(ladder,ladderHeight);
        printf("Current ladder height: %d\n",ladderHeight);
        printf("Maximum ladder height: %d\n",maxLadder);
        printf("Enter the next word (or DONE to stop): ");
        scanf("%s",aWord);
        printf("\n");

        // Make sure the entered word is valid for the next ladder rung;
        // if not, repeatedly allow user to enter another word until one is valid
        while (!checkForValidWord(words, numWords, wordLen, ladder, ladderHeight, aWord)) {
            printf("Enter another word (or DONE to stop): ");
            scanf("%s",aWord);
            printf("\n");
        }

        // add the entered word to the ladder (unless it is "DONE")
        if (strcmp(aWord,"DONE") != 0) {
            appendWord(&ladder,&ladderHeight,&maxLadder,aWord);
        }
        printf("\n");

    }
    

    // Check if the built word ladder is complete and 
    // display the word ladder appropriately. 
    if (isLadderComplete(ladder, ladderHeight, finalWord)) {
        printf("Word Ladder complete!\n");
        displayCompleteLadder(ladder,ladderHeight,wordLen);
        printf("Word Ladder height = %d. \n", ladderHeight);
        printf("Can you find a shorter Word Ladder next time??? \n");
    } else {
        if (ladderHeight == maxLadder) printf("The Word Ladder reached the maximum height.\n");
        printf("The final Word Ladder is incomplete:\n");
        displayIncompleteLadder(ladder,ladderHeight);
        printf("Word Ladder height = %d. \n", ladderHeight);
        printf("Can you complete the Word Ladder next time??? \n");
    }
    
    //free dynamically allocated memory for words and ladder arrays 
    for (int i=0;i < numWords;i++){
        free(words[i]);
    }
    free(words);
    for(int i=0;i < ladderHeight; i++){
        free(ladder[i]);

    }
    free(ladder);

    return 0;
}