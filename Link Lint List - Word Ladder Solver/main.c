/*--------------------------------------------------------------------------------
Program 5: Link Lint List
Course: CS 211, Fall 2024, UIC
Author: Arya Wayal
----------------------------------------------------------------------------------
Description: The program finds the shortest path between two words by changing one 
letter at a time, using BFS, following valid words efficiently.
---------------------------------------------------------------------------------*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

//define a structure for word node in a ladder
typedef struct WordNode_struct {
    char* myWord;//store the word
    struct WordNode_struct* next; 
} WordNode;
//define a structure for ladder node in a ladder list
typedef struct LadderNode_struct {
    WordNode* topWord;
    struct LadderNode_struct* next; 
} LadderNode;
//function to count words of a specific length in a file
int countWordsOfLength(char* filename, int wordSize) { 
    
    FILE* file =fopen(filename,"r");
    if(!file){
        return -1; //return -1 as file cannot be opened
    }

    int count=0;
    char line[256];
    //read each line in the file
    while(fgets(line, sizeof(line),file)){
        //remove trailing newline or carriage 
        size_t len=strlen(line);
        if(len > 0 && (line[len - 1]=='\n' || line[len - 1]=='\r')){
            line[len - 1]='\0';
        }
        //check if line length matches word size
        if(strlen(line)==wordSize){
            count++;
        }
    }
    fclose(file);
    return count; //return the count when filename is valid


}

bool test_countWordsOfLength(){
    int expect_count;
    int result=countWordsOfLength("sampleDict.txt",4);
    return result== expect_count;
}
//function to build an array of words of a specific length
bool buildWordArray(char* filename, char** words, int numWords, int wordSize) { 
   
    FILE* file =fopen(filename,"r");
    if(!file){
        return false; //return -1 as file cannot be opened
    }
    int count=0;
    char word[256];
    while(fscanf(file, "%s",word)==1){
        //only add words of specific length in the array 
        if(strlen(word)==wordSize){
            strcpy(words[count],word);
            count++;
        }
        if(count > numWords){
            fclose(file);
            return false;
        }
    }
    fclose(file);
    return (count==numWords);

}
bool test_buildWordArray(){
    int numWords=5;
    char* words[numWords];
    for (int i=0;i<numWords;++i){
        words[i]=(char*)malloc(5*sizeof(char));
    }
    bool result=buildWordArray("sampleDict.txt",words,numWords,4);
    bool correct=(result==true);
    for(int i=0;i<numWords;++i){
        free(words[i]);
    }
    return correct;
}


//binary search function to find a specific word in a sorted array
int findWord(char** words, char* aWord, int loInd, int hiInd) { 
    
    while(loInd <= hiInd){
        int mid=loInd + (hiInd - loInd )/2;
        int compare= strcmp(words[mid],aWord);
        if(compare==0){
            return mid;
        }
        else if(compare < 0){
            loInd=mid+1;
        }
        else{
            hiInd=mid - 1;
        }
    }
    return -1;
}

bool test_findWord(){
    char* words[]={"cold","gold","hold","mold","sold"};
    int index=findWord(words,"gold",0,4);
    return index==1;
}
//free the memory allocated
void freeWords(char** words, int numWords) {
    
    for (int i=0; i < numWords;++i){
        free(words[i]);
    }
    free(words);
}
//function to insert the word in front of the ladder
void insertWordAtFront(WordNode** ladder, char* newWord) {
    
    if(ladder==NULL || newWord==NULL){
        printf("Invalid ladder or word input.\n");
        return;
    }
    
    WordNode* newNode = (WordNode*)malloc(sizeof(WordNode));
    if(newWord==NULL){
        printf("Memory allocation error.\n");
        return;
    }
    
    newNode->myWord=newWord; //set new node
    newNode->next=*ladder;//link new node to current ladder
    *ladder=newNode;//update ladder head to new node
}

bool test_insertWordAtFront(){
    WordNode* ladder=NULL;
    insertWordAtFront(&ladder,"gold");
    insertWordAtFront(&ladder,"cold");
    return strcmp(ladder->myWord, "cold")==0 && strcmp(ladder->next->myWord,"gold")==0;
}
//function to get height of the ladder
int getLadderHeight(WordNode* ladder) {
   
    int height=0;
    WordNode** current = &ladder;
    while(*current != NULL){
        height++;
        current=&(*current)->next;
    } 
    return height; 
}
bool test_getLadderHeight(){
    WordNode* ladder=NULL;
    insertWordAtFront(&ladder,"gold");
    insertWordAtFront(&ladder,"cold");
    int height=getLadderHeight(ladder);
    freeLadder(ladder);
    return height==2;
}
//to create deep copy of word ladder
WordNode* copyLadder(WordNode* ladder) {
    
    if(ladder==NULL){
        return NULL;
    }
    WordNode* copy_Ladder=(WordNode*)malloc(sizeof(WordNode));
    if(copy_Ladder==NULL){
        printf("Memory allocation error.\n");
        return NULL;
    }
    copy_Ladder->myWord=ladder->myWord;
    copy_Ladder->next=copyLadder(ladder->next);
    return copy_Ladder; 
}
//free the memory allocation
void freeLadder(WordNode* ladder) {
    
    if(ladder !=NULL){
        freeLadder(ladder->next);
        free(ladder);
    }

}
//function to insert the ladder at the end 
void insertLadderAtBack(LadderNode** list, WordNode* newLadder) {
    
    LadderNode* newNode=(LadderNode*)malloc(sizeof(LadderNode));
    
    newNode->topWord=newLadder;
    newNode->next=NULL;
    if(*list==NULL){
        *list=newNode;
    }
    else{
        LadderNode* temp=*list;
        while(temp->next != NULL){
            temp=temp->next;
        }
        temp->next=newNode;
    }

}


//function to remove a ladder from front
WordNode* popLadderFromFront(LadderNode** list) {
    
    if(*list==NULL){
        return NULL;
    }
    LadderNode* temp=*list;
    *list=(*list)->next;
    WordNode* poppedLadder=temp->topWord;
    free(temp);
    return poppedLadder; //modify this
}
//free memory allocation
void freeLadderList(LadderNode* myList) {
    
    if(myList==NULL){
        return;
    }
    freeLadderList(myList->next);
    freeLadder(myList->topWord);
    free(myList);

}
//function to find shortest word ladder between two words
WordNode* findShortestWordLadder(   char** words, 
                                    bool* usedWord, 
                                    int numWords, 
                                    int wordSize, 
                                    char* startWord, 
                                    char* finalWord ) {
    
    if(strcmp(startWord, finalWord)==0){
        return NULL;
    }
    LadderNode* myList=NULL;
    int Indexstart=findWord(words, startWord, 0, numWords-1);
    if(Indexstart==-1){
        return NULL;
    }
    usedWord[Indexstart]=true;

    WordNode* initialLadder=(WordNode*)malloc(sizeof(WordNode));
    initialLadder->myWord=startWord;
    initialLadder->next=NULL;

    insertLadderAtBack(&myList, initialLadder);
    while(myList!=NULL){
        WordNode* currLadder=popLadderFromFront(&myList);
        char* currWord=currLadder->myWord;
        for(int i=0;i<numWords;i++){
            if(!usedWord[i]){
                int Countdiff=0;
                for(int j=0; j < wordSize;j++){
                    if(currWord[j] != words[i][j]){
                        Countdiff++;
                    }
                    if(Countdiff > 1){
                        break;
                    }
                }
                //add word of differs by one letter
                if(Countdiff==1){
                    WordNode* newLadder=copyLadder(currLadder);
                    insertWordAtFront(&newLadder, words[i]);
                    if(strcmp(words[i], finalWord)==0){
                        freeLadder(currLadder);
                        freeLadderList(myList);
                        return newLadder;
                    }
                    usedWord[i]=true;//mark the word as used
                    insertLadderAtBack(&myList, newLadder);
                }
            }
        }
        freeLadder(currLadder);
    }
    
    freeLadderList(myList);
    return NULL;
}

// interactive user-input to set a word; 
//  ensures sure the word is in the dictionary word array
void setWord(char** words, int numWords, int wordSize, char* aWord) {
    bool valid = false;
    printf("  Enter a %d-letter word: ", wordSize);
    int count = 0;
    while (!valid) {
        scanf("%s",aWord);
        count++;
        valid = (strlen(aWord) == wordSize);
        if (valid) {
            int wordInd = findWord(words, aWord, 0, numWords-1);
            if (wordInd < 0) {
                valid = false;
                printf("    Entered word %s is not in the dictionary.\n",aWord);
                printf("  Enter a %d-letter word: ", wordSize); 
            }
        } else {
            printf("    Entered word %s is not a valid %d-letter word.\n",aWord,wordSize);
            printf("  Enter a %d-letter word: ", wordSize);
        }
        if (!valid && count >= 5) { //too many tries, picking random word
            printf("\n");
            printf("  Picking a random word for you...\n");
            strcpy(aWord,words[rand()%numWords]);
            printf("  Your word is: %s\n",aWord);
            valid = true;
        }
    }
}

// helpful debugging function to print a single Ladder
void printLadder(WordNode* ladder) {
    WordNode* currNode = ladder;
    while (currNode != NULL) {
        printf("\t\t\t%s\n",currNode->myWord);
        currNode = currNode->next;
    }
}

// helpful debugging function to print the entire list of Ladders
void printList(LadderNode* list) {
    printf("\n");
    printf("Printing the full list of ladders:\n");
    LadderNode* currList = list;
    while (currList != NULL) {
        printf("  Printing a ladder:\n");
        printLadder(currList->topWord);
        currList = currList->next;
    }
    printf("\n");
}



int main() {
    srand((int)time(0));
    
    printf("\nWelcome to the CS 211 Word Ladder Generator!\n\n");

    // set word length using interactive user-input
    int wordSize;
    printf("Enter the word size for the ladder: ");
    scanf("%d",&wordSize);
    printf("\n");

    printf("This program will make the shortest possible\n"); 
    printf("word ladder between two %d-letter words.\n\n",wordSize);
    
    // interactive user-input sets the dictionary file;
    //  check that file exists; if not, user enters another file
    //  if file exists, count #words of desired length [wordSize]
    char dict[100];
    printf("Enter filename for dictionary: ");
    scanf("%s", dict);
    printf("\n");
    int numWords = countWordsOfLength(dict,wordSize);
    while (numWords < 0) {
        printf("  Dictionary %s not found...\n",dict);
        printf("Enter filename for dictionary: ");
        scanf("%s", dict);
        printf("\n");
        numWords = countWordsOfLength(dict,wordSize);
    }
    
    // allocate heap memory for the word array; only words with desired length
    char** words = (char**)malloc(numWords*sizeof(char*));
    for (int i = 0; i < numWords; ++i) {
        words[i] = (char*)malloc((wordSize+1)*sizeof(char));
    }

    // end program if file does not have at least two words of desired length
    if (numWords < 2) {
        printf("  Dictionary %s contains insufficient %d-letter words...\n",dict,wordSize);
        printf("Terminating program...\n");
        return -1;
    }
    
    // [usedWord] bool array has same size as word array [words];
    //  all elements initialized to [false];
    //  later, usedWord[i] will be set to [true] whenever 
    //      words[i] is added to ANY partial word ladder;
    //      before adding words[i] to another word ladder,
    //      check for previous usage with usedWord[i] 
    bool* usedWord = (bool*)malloc(numWords*sizeof(bool));
    for (int i = 0; i < numWords; ++i) {
        usedWord[i] = false;
    }
    
    // build word array (only words with desired length) from dictionary file
    printf("Building array of %d-letter words... ", wordSize); 
    bool status = buildWordArray(dict,words,numWords,wordSize);
    if (!status) {
        printf("  ERROR in building word array.\n");
        printf("  File not found or incorrect number of %d-letter words.\n",wordSize);
        printf("Terminating program...\n");
        return -1;
    }
    printf("Done!\n"); 

    // set the two ends of the word ladder using interactive user-input
    //  make sure start and final words are in the word array, 
    //  have the correct length (implicit by checking word array), AND
    //  that the two words are not the same
    char startWord[30];
    char finalWord[30];
    printf("Setting the start %d-letter word... \n", wordSize);
    setWord(words, numWords, wordSize, startWord);
    printf("\n");
    printf("Setting the final %d-letter word... \n", wordSize);
    setWord(words, numWords, wordSize, finalWord);
    while (strcmp(finalWord,startWord) == 0) {
        printf("  The final word cannot be the same as the start word (%s).\n",startWord);
        printf("Setting the final %d-letter word... \n", wordSize);
        setWord(words, numWords, wordSize, finalWord);
    }
    printf("\n");

    // run the algorithm to find the shortest word ladder
    WordNode* myLadder = findShortestWordLadder(words, usedWord, numWords, wordSize, startWord, finalWord);

    // display word ladder and its height if one was found
    if (myLadder == NULL) {
        printf("There is no possible word ladder from %s to %s\n",startWord,finalWord);    
    } else {
        printf("Shortest Word Ladder found!\n");
        printLadder(myLadder);
    }
    printf("Word Ladder height = %d\n",getLadderHeight(myLadder));
    
    // free the heap-allocated memory for the shortest ladder
    freeLadder(myLadder);
    // free the heap-allocated memory for the words array
    freeWords(words,numWords);
    free(usedWord);
    
    return 0;
}
