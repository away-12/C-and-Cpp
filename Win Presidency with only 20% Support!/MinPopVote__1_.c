//--------------------------------------------------------------------
// Popular Vote Minimizer Application
// Course: CS 211 - Programming Practicuum
// Author: Arya Wayal
//---------------------------------------------------------------------
//Description: The project aims to determine the fewest popular votes
// needed to win the U.S. Presidential Election by focusing on electoral votes.
//----------------------------------------------------------------------


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "MinPopVote.h"
//calculate total electoral votes for all states
int totalEVs(State* states, int szStates) {
    int total=0;
    for(int i=0; i < szStates;i++){
        total=total + states[i].electoralVotes;
    }
    return total; // modify or replace this line
}
//calculate total popular votes for all states
int totalPVs(State* states, int szStates) {
    int total=0;
    for(int i=0; i < szStates;i++){
        total=total + states[i].popularVotes;
    }
    return total; 
}
//parse command line argumnets to set year, fast mode and quiet mode
bool setSettings(int argc, char** argv, int* year, bool* fastMode, bool* quietMode) {
    
    *year=0;
    *fastMode=false;
    * quietMode=false;
    bool isValid=true;
    //loop through command line argument
    for(int i=1; i < argc;++i){
        if(strcmp(argv[i],"-f")==0){
            *fastMode=true;
        }
        else if (strcmp(argv[i],"-q")==0){
            *quietMode=true;
        }
        else if (strcmp(argv[i],"-y")==0){
            if(i + 1 < argc){
                int yr=atoi(argv[++i]);
                //check if year is valid
                if(yr % 4 == 0 && yr >= 1828 && yr <= 2020){ 
                    *year=yr;
                }else{
                    *year=0;
                }
            }else{
                isValid=false;//missing year argument
            }
        }
        else{
            isValid=false;
        }
    }
    return isValid;
}
//create input filename based on the year
void inFilename(char* filename, int year) {
    sprintf(filename, "data/%d.csv", year);
    return;
}
//create output filename based on the year
void outFilename(char* filename, int year) {
    sprintf(filename, "toWin/%d_win.csv", year);
    return;
}
//parse a line of input and populate the state struct
bool parseLine(char* line, State* myState) {
    
    
    if(line==NULL || myState==NULL){
        return false;
    }
    
    //remove newline
    char* newline =strchr(line, '\n');
    if (newline) *newline='\0';
    int parsed=sscanf(line, "%49[^,],%2[^,],%d,%d",myState->name,myState->postalCode,&myState->electoralVotes,&myState->popularVotes);

    
    return parsed==4; //modify or replace this
}
//read election data from a file and populate allStates array
bool readElectionData(char* filename, State* allStates, int* nStates) {
    *nStates = 0; //required initialization prior to incrementing. 
    FILE* file=fopen(filename,"r");
    if(file==NULL){
        //printf("Error: Unable to open file %s\n", filename);
        return false;
    }
    char line[256];
    //read each line from the file
    while(fgets(line, sizeof(line),file)!=NULL){
        if(parseLine(line, &allStates[*nStates])){
            (*nStates)++;
        }
    }
    fclose(file);
    return true; //modify or replace this
}
//recursive function to find the minimum popular vote needed to win a given number of electoral votes
MinInfo minPopVoteAtLeast(State* states, int szStates, int start, int EVs) {
    //if no more electoral votes are needed
    if(EVs <= 0){
        MinInfo res;
        res.subsetPVs=0;
        res.szSomeStates=0;
        res.sufficientEVs = true;
        return res;
    }
    //if all states are exhausted and not enough EVs have been gathered
    if(start >= szStates){
        MinInfo res;
        res.subsetPVs=0;
        res.szSomeStates=0;
        res.sufficientEVs = false;
        return res;
    }
    //recursively exclude and include the current state
    MinInfo excludeState = minPopVoteAtLeast(states, szStates, start + 1, EVs );
    MinInfo includeState = minPopVoteAtLeast(states, szStates, start + 1, EVs-states[start].electoralVotes);
    if(includeState.sufficientEVs){
        int expectedVotes=(states[start].popularVotes/2)+1;
        includeState.subsetPVs += expectedVotes;
        includeState.someStates[includeState.szSomeStates]=states[start];
        includeState.szSomeStates++;
    }
    if(includeState.sufficientEVs && (!excludeState.sufficientEVs|| includeState.subsetPVs < excludeState.subsetPVs)){
        return includeState;
    }
    else{
        return excludeState;
    }
}

//function to calculate the minimum popular vote 
MinInfo minPopVoteToWin(State* states, int szStates) {
    int totEVs = totalEVs(states,szStates);
    int reqEVs = totEVs/2 + 1; // required EVs to win election
    return minPopVoteAtLeast(states, szStates, 0, reqEVs);
}
//optimised version of minpopvoteatleast using memoization
MinInfo minPopVoteAtLeastFast(State* states, int szStates, int start, int EVs, MinInfo** memo) {
    //if no more elctoral votes are needed
    if(EVs <= 0){
        MinInfo res;
        res.subsetPVs=0;
        res.szSomeStates=0;
        res.sufficientEVs = true;
        return res;
    }
    //if all states are exhausted
    if(start >= szStates){
        MinInfo res;
        res.subsetPVs=0;
        res.szSomeStates=0;
        res.sufficientEVs = false;
        return res;
    }
    //check if result is already memoized
    if (memo[start][EVs].subsetPVs != -1){
        return memo[start][EVs];
    }
    //recursively exclude and include the current state
    MinInfo excludeState = minPopVoteAtLeastFast(states, szStates, start + 1, EVs, memo );
    MinInfo includeState = minPopVoteAtLeastFast(states, szStates, start + 1, EVs-states[start].electoralVotes, memo);
    if(includeState.sufficientEVs){
        int expectedVotes=(states[start].popularVotes/2)+1;
        includeState.subsetPVs += expectedVotes;
        includeState.someStates[includeState.szSomeStates]=states[start];
        includeState.szSomeStates++;
    }
    MinInfo res;
    if(includeState.sufficientEVs && (!excludeState.sufficientEVs|| includeState.subsetPVs < excludeState.subsetPVs)){
        res = includeState;//choose result with fewer popular votes
    }
    else{
        res = excludeState;
    }
    memo[start][EVs]=res;
    return res;
}

//function for fastest version of minPopVotetoWin
MinInfo minPopVoteToWinFast(State* states, int szStates) {
    int totEVs = totalEVs(states,szStates);
    int reqEVs = totEVs/2 + 1; // required EVs to win election
    //allocate the memoization table 
    MinInfo** memo = (MinInfo**)malloc((szStates+1)*sizeof(MinInfo*));
    for (int i = 0; i < szStates+1; ++i) {
        memo[i] = (MinInfo*)malloc((reqEVs+1)*sizeof(MinInfo));
        for (int j = 0; j < reqEVs+1; ++j) {
            memo[i][j].subsetPVs = -1;
        }
    }
    MinInfo res = minPopVoteAtLeastFast(states, szStates, 0, reqEVs, memo);
    //free allocated memory for memo table
    for(int i=0; i< szStates + 1;++i){
        free(memo[i]);
    }
    free(memo);

    return res;
}

bool writeSubsetData(char* filenameW, int totEVs, int totPVs, int wonEVs, MinInfo toWin) {

    //open file for writing 
    FILE* file=fopen(filenameW, "w");
    if(file==NULL){
        return false;
    }
    fprintf(file,"%d,%d,%d,%d\n",totEVs,totPVs,wonEVs,toWin.subsetPVs);
    //sort states alphabetically using bubble sort
    for(int i=0; i<toWin.szSomeStates - 1;++i){
        for(int j=i+1;j < toWin.szSomeStates;j++){
            if(strcmp(toWin.someStates[i].name, toWin.someStates[j].name)>0){
                State temp=toWin.someStates[i];
                toWin.someStates[i]=toWin.someStates[j];
                toWin.someStates[j]=temp;
            }
        }
    }
    for(int i=0;i<toWin.szSomeStates;i++){
        State state=toWin.someStates[i];
        int minExpectedVotes=(state.popularVotes/2)+1;
        //write state information to the file in the given format 
        fprintf(file,"%s,%s,%d,%d\n",state.name, state.postalCode, state.electoralVotes,minExpectedVotes);

        
    }
    //close the file after writing
    fclose(file);
    return true;
}
