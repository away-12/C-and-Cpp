#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "MinPopVote.h"
//function to test total EVs which calculate total electoral votes
bool test_totalEVs() {
    State aStates[10]; //array of 10 state structure
    int res;
    //initialise electoral votes for 6 states
    aStates[0].electoralVotes = 5;
    aStates[1].electoralVotes = 8;
    aStates[2].electoralVotes = 12;
    aStates[3].electoralVotes = 6;
    aStates[4].electoralVotes = 7;
    aStates[5].electoralVotes = 10;

    //test total electoral votes for 5 states
    printf(" Checking totalEVs() for 5 States:\n");
    res = totalEVs(aStates,5);
    if (res != 38) {
        printf("  individual state EVs are 5, 8, 12, 6, 7\n");
        printf("  expected total EVs = 38, actual total EVs = %d\n",res);
        return false;
    }

    //test total electoral votes for 6 states
    printf(" Checking totalEVs() for 6 States:\n");
    res = totalEVs(aStates,6);
    if (res != 48) {
        printf("  individual state EVs are 5, 8, 12, 6, 7, 10\n");
        printf("  expected total EVs = 48, actual total EVs = %d\n",res);
        return false;
    }
    
    //test for no states
    printf(" Checking totalEVs() for no States (0):\n");
    res = totalEVs(aStates,0);
    if (res != 0) {
        printf("  expected total EVs = 0, actual total EVs = %d\n",res);
        return false;
    }
    //test for 1 state
    printf(" Checking totalEVs() for 1 State:\n");
    res = totalEVs(aStates,1);
    if (res != 5) {
        printf("  expected total EVs = 5, actual total EVs = %d\n",res);
        return false;
    }
    return true;
}

//function to test total PVs which calculate total popular votes
bool test_totalPVs() {
    State aStates[10]; //array of 10 state structure
    int res;
    //initialise electoral votes for 6 states
    aStates[0].popularVotes = 500000;
    aStates[1].popularVotes = 800000;
    aStates[2].popularVotes = 1200000;
    aStates[3].popularVotes = 600000;
    aStates[4].popularVotes = 700000;
    aStates[5].popularVotes = 1000000;


    //test total electoral votes for 5 states
    printf(" Checking totalPVs() for 5 States:\n");
    res = totalPVs(aStates,5);
    if (res != 3800000) {
        printf("  individual state PVs are 500,000, 800,000, 1,200,000, 600,000, 700,000\n");
        printf("  expected total PVs = 3,800,000, actual total PVs = %d\n",res);
        return false;
    }
    //test total electoral votes for 6 states
    printf(" Checking totalPVs() for 6 States:\n");
    res = totalPVs(aStates,6);
    if (res != 4800000) {
        printf("  individual state PVs are 500,000, 800,000, 1,200,000, 600,000, 700,000, 1,000,000\n");
        printf("  expected total PVs = 4,800,000, actual total PVs = %d\n",res);
        return false;
    }
    //test total electoral votes for 0 states
    printf(" Checking totalPVs() for no States (0):\n");
    res = totalPVs(aStates,0);
    if (res != 0) {
        printf("  expected total PVs = 0, actual total PVs = %d\n",res);
        return false;
    }
    

    return true; //modify this
}
//function to test set_settings which sets various program settings based on command line arguments
bool test_setSettings() {

    int currentyear=-1;
    bool enablefastMode=false;
    bool enablequietMode=false;
    bool res;
    //test for incorrect argument -v
    char* argsInvalid[]={"program","-v"};
    printf(" Verifying setSettings() for incorrect argument '-v'...\n");
    res=setSettings(2, argsInvalid,&currentyear,&enablefastMode,&enablequietMode);
    if(res){
        printf(" Error: Incorrect argument did not return false as expected\n");
        return false;
    }
    currentyear=-1;
    
    //test for incorrect year argument
    char* argsInvalidYear[]={"program","-y","2018"};
    printf(" Verifying setSettings() for wrong year '-y 2018'...\n");
    res=setSettings(3, argsInvalidYear,&currentyear,&enablefastMode,&enablequietMode);
    if(!res){
        printf(" Error: Expected year to be 0 for invalid year input\n");
        //printf(" Actual year=%d, fastMode=%d, quietMode=%d, result=%d\n", year, fastMode, quietMode, res);
        return false;
    }
    if(currentyear != 0){
        printf("Error: Year should 0 for invalid input, got %d\n",currentyear);
        return false;
    }
    currentyear=-1;
    enablefastMode=false;
    enablequietMode=false;
    //test for valid flags
    char* argsValid[]={"program","-y","2020","-f","-q"};
    printf(" Verifying setSettings() with valid flags '-y 2020 -f -q'...\n");
    res=setSettings(5, argsValid,&currentyear,&enablefastMode,&enablequietMode);
    if(!res){
        printf("Error: Valid input returned false unexpectedly\n");
        //printf(" Actual year=%d, fastMode=%d, quietMode=%d, result=%d\n", year, fastMode, quietMode, res);
        return false;
    }
    if(currentyear != 2020 || enablefastMode!=true || enablequietMode!=true){
        printf("Error: Expected year = 2020, enablefastMode = true, enablequietMode = true\n");
        return false;
    }
    currentyear=-1;
    enablefastMode=false;
    enablequietMode=false;
    //test for missing arguments
    char* argsMissingYear[]={"program","-y"};
    printf(" Verifying setSettings() with missing year '-y'...\n");
    res=setSettings(2, argsMissingYear,&currentyear,&enablefastMode,&enablequietMode);
    if(res){
        printf(" Error: Missing year did not return false as expected\n");
        return false;
    
    }
    if(currentyear != 0){
        printf("Error: Expected year to be 0 for missing year input, got %d\n",currentyear);
        return false;
    }
    currentyear=-1;
    enablefastMode=false;
    enablequietMode=false;

    //test with valid arguments
    char* QuietandFastArgs[]={"program","-f","-q"};
    printf(" Verifying setSettings() for valid arguments '-f -q'...\n");
    res=setSettings(3,QuietandFastArgs,&currentyear,&enablefastMode,&enablequietMode );
    if(!res){
        printf("Error: Expected year = 0, enablefastMode = true, enablequietMode = true\n");
        return false;
    }
    if(currentyear != 0 || enablefastMode!=true || enablequietMode!=true){
        printf("Error: Expected year = 2020, enablefastMode = true, enablequietMode = true\n");
        return false;
    }

    
    
    return true;
    
}
// function to test inFilename() which generates the input file name based on the year
bool test_inFilename() {
    
    char filename[50]; //buffer to store the generated filename 
    int year=2020;
    inFilename(filename,year);
    printf("Checking inFilename() for year = 2020...\n");
    //check if filename matched expected value
    if(strcmp(filename,"data/2020.csv")!=0){
        printf("test_inFilename failed: expected 'data/2020.csv' , got '%s'\n", filename);
        return false;
    }
    year=1996;
    inFilename(filename,year);
    printf("Checking inFilename() for year = 1996...\n");
    //check if filename matched expected value
    if(strcmp(filename,"data/1996.csv")!=0){
        printf("test_inFilename failed: expected 'data/1996.csv' , got '%s'\n", filename);
        return false;
    }
    printf("All inFilename tests passed\n");

    return true;
}
// function to test outFilename() which generates the input file name based on the year
bool test_outFilename() {
    char filename[50];
    int year=2020;
    outFilename(filename,year);
    //check if filename matched expected value
    if(strcmp(filename,"toWin/2020_win.csv")!=0){
        printf("test_outFilename failed: expected 'toWin/2020_win.csv' , got '%s'\n", filename);
        return false;
    }
    year=1996;
    outFilename(filename,year);
    printf("Checking outFilename() for year = 1996...\n");
    //check if filename matched expected value
    if(strcmp(filename,"toWin/1996_win.csv")!=0){
        printf("test_outFilename failed: expected 'toWin/1996.csv' , got '%s'\n", filename);
        return false;
    }
    printf("All outFilename tests passed\n");
    return true;
    
}
//function to test parseLine() which parses a line of input into a state structure
bool test_parseLine() {

    State testState;
    char line1[]="Illinois,IL,20,6033744\n";
    //test valid input with a newline character
    printf("Testing valid input with newline...\n");
    if(!parseLine(line1, &testState)){
        printf("FAILED: Expected true but got false\n");
        return false;
    }
    //check if the parsed data matched the expected values
    if(strcmp(testState.name, "Illinois")!=0 || strcmp(testState.postalCode, "IL") != 0 || testState.electoralVotes != 20 || testState.popularVotes != 6033744){
        printf("FAILED: Incorrect state data for valid input with newline\n");
        return false;
    } 
    //test another with valid input line
    char line2[]="California,CA,55,17200000\n";
    printf("Testing valid input with newline...\n");
    if(!parseLine(line2, &testState)){
        printf("FAILED: Expected true but got false\n");
        return false;
    }
    //check if the parsed data matched the expected values
    if(strcmp(testState.name, "California")!=0 || strcmp(testState.postalCode, "CA") != 0 || testState.electoralVotes != 55 || testState.popularVotes != 17200000){
        printf("FAILED: Incorrect state data for valid input with newline\n");
        return false;
    } 
    //test with an invalid input line
    char Invalidline[]="InvalidState!!,\n";
    printf("Checking parseline() for invalid input 'InvalidState!!,'\n");
    if(parseLine(Invalidline,&testState)){
        printf("FAILED: parseline() returned true for invalid input.\n");
        return false;
    }
    printf("All test_parseline() cases passed!\n");
    return true; //modify this
}
//function which reads election data from file
bool test_readElectionData() {
    State allStates[51];
    int nStates;
    //test with valid election file
    printf("Test 1: Valid file with election data...\n");
    FILE* file=fopen("validElectionData.csv","w");
    fprintf(file,"StateA,AA,5,600000\n");
    fprintf(file,"StateB,BB,2,200000\n");
    fprintf(file,"StateC,CC,8,700000\n");
    fprintf(file,"StateD,DD,3,300000\n");
    fclose(file);
    //test the function with valid file 
    if(!readElectionData("validElectionData.csv", allStates, &nStates)){
        printf("FAILED: Expected true for valid file, got false\n");
        remove("validElectionData.csv");
        return false;
    }
    //check if number of parsed state is correct 
    if(nStates != 4){
        printf("FAILED: Expected 4 states but got %d\n", nStates);
        remove("validElectionData.csv");
        return false;
    }
    //check if data for the first state is correct
    if(strcmp(allStates[0].name,"StateA")!=0 || allStates[0].electoralVotes != 5){
        printf("FAILED: Incorrect data for first state\n");
        remove("validElectionData.csv");
        return false;
    }
    remove("validElectionData.csv");
    //test with an invalid file
    printf("Test 2: Invalid file...\n");
    if(readElectionData("InvalidFile.csv", allStates,&nStates)){
        printf("FAILED: Expected false for invalid file, got true\n");
        return false;

    };

    
    
    printf("All test_readElectionData() cases passed!\n");
    return true; //modify this
}
//function which calculates the minimum popular vote needed to win an election
bool test_minPVsSlow() {

    State states[4];
    strcpy(states[0].name,"StateA");
    strcpy(states[0].postalCode,"AA");
    states[0].electoralVotes=15;
    states[0].popularVotes=1500;

    strcpy(states[1].name,"StateB");
    strcpy(states[1].postalCode,"BB");
    states[1].electoralVotes=7;
    states[1].popularVotes=700;

    strcpy(states[2].name,"StateC");
    strcpy(states[2].postalCode,"CC");
    states[2].electoralVotes=9;
    states[2].popularVotes=900;

    strcpy(states[3].name,"StateD");
    strcpy(states[3].postalCode,"DD");
    states[3].electoralVotes=6;
    states[3].popularVotes=600;
    //calculate the minimum popular votes to win
    MinInfo calculated= minPopVoteToWin(states,4);

    printf("Testing minPopVoteToWin() with 4 states...\n");
    //check if there are sufficient electoral votes
    if(!calculated.sufficientEVs){
        printf("Test failed: Not enough electoral votes\n");
        return false;
    }
    //check if calculated popular vote subset matches the expected value 
    int expectedVotes=1052;
    
    //check if number of states in winning subset is correct
    if(calculated.subsetPVs != expectedVotes){
        printf("Test failed: Expected popular votes subset = %d, received=%d\n",expectedVotes, calculated.subsetPVs);
        return false;
    }
    if(calculated.szSomeStates != 2){
        printf("Test failed: ");
        return false;
    }

    printf("Test passed: minPopVoteToWin() produced the correct results\n");
    return true;

}
//function which calculates the minimum popular vote needed to win an election
bool test_minPVsFast() {
    
    State states[4];
    strcpy(states[0].name,"StateA");
    strcpy(states[0].postalCode,"AA");
    states[0].electoralVotes=15;
    states[0].popularVotes=1500;

    strcpy(states[1].name,"StateB");
    strcpy(states[1].postalCode,"BB");
    states[1].electoralVotes=7;
    states[1].popularVotes=700;

    strcpy(states[2].name,"StateC");
    strcpy(states[2].postalCode,"CC");
    states[2].electoralVotes=9;
    states[2].popularVotes=900;

    strcpy(states[3].name,"StateD");
    strcpy(states[3].postalCode,"DD");
    states[3].electoralVotes=6;
    states[3].popularVotes=600;

    //calculate the minimum popular votes to win
    MinInfo calculated= minPopVoteToWinFast(states,4);

    printf("Testing minPopVoteToWinFast() with memoization...\n");
     //check if there are sufficient electoral votes
    if(!calculated.sufficientEVs){
        printf("Test failed: Not enough electoral votes\n");
        return false;
    }
    int expectedVotes=1052;

    //check if number of states in winning subset is correct
    if(calculated.subsetPVs != expectedVotes){
        printf("Test failed: Expected popular votes subset = %d, received=%d\n",expectedVotes, calculated.subsetPVs);
        return false;
    }

    
    printf("Test passed: minPopVoteToWinFast() produced the correct results\n");
    return true;
}
//calling all the functions
int main() {
    printf("Welcome to the Popular Vote Minimizer Testing Suite!\n\n");
    
    printf("Testing totalEVs()...\n"); 
    if (test_totalEVs()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing totalPVs()...\n"); 
    if (test_totalPVs()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing setSettings()...\n"); 
    if (test_setSettings()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }
    
    printf("Testing inFilename()...\n"); 
    if (test_inFilename()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing outFilename()...\n"); 
    if (test_outFilename()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing parseLine()...\n"); 
    if (test_parseLine()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing readElectionData()...\n"); 
    if (test_readElectionData()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }
    
    printf("Testing minPopVoteToWin()...\n"); 
    if (test_minPVsSlow()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing minPopVoteToWinFast()...\n"); 
    if (test_minPVsFast()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    return 0;
}
