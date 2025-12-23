/*---------------------------------------------------------------------------------
   Program: Food Web Analysis with Dynamic Memory
   Course: CS 211, Fall 2024
   Author: Arya Wayal
   --------------------------------------------------------------------------------
   Description: A food web is built from user specified predator prey relationship 
   to build a dynamically allocated struct array of organisms, which is then used 
   to identify the relationships between the organism and the food web.
   ---------------------------------------------------------------------------------*/
//Food Web Analysis with Dynamic Memory
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//the structure for organisms in the food web
typedef struct Org_struct {
    char name[20]; //name of the organism
    int* prey; //dynamic array of indices  
    int numPrey;//number of prey this organism has
} Org;

//Function to add a new organism to the web
void addOrgToWeb(Org** ppWeb, int* pNumOrg, char* newOrgName) {
    
    Org* newWeb = NULL;//Pointer for new food web
    //check if food web is empty
    if (*ppWeb == NULL){
        newWeb=(Org*)malloc(sizeof(Org));//space for new organism
    }
    else{
        //Allocate space for new organism array
        newWeb=(Org*)malloc((*pNumOrg+1) * sizeof(Org));
        for(int i=0; i < *pNumOrg;i++){
            newWeb[i]=(*ppWeb)[i];
        }
        free(*ppWeb);//free old food web memory
    }
    //Copy newOrgName to the name field of new organism
    strcpy(newWeb[*pNumOrg].name, newOrgName);
    newWeb[*pNumOrg].prey=NULL;
    newWeb[*pNumOrg].numPrey=0;
    *ppWeb=newWeb;//update food web pointer
    (*pNumOrg)++;//increase number of organisms

}

//Add predator prey relation in food web
bool addRelationToWeb(Org* pWeb, int numOrg, int predInd, int preyInd) {
    
    if (predInd < 0 || predInd >= numOrg || preyInd < 0 || preyInd >= numOrg){
        printf("Invalid predator and/or prey index. No relation added to the food web\n");
        return false;
    }
    for (int i=0; i< pWeb[predInd].numPrey;i++){
        if (pWeb[predInd].prey[i]==preyInd){
            printf("Duplicate predator/prey relation.No relation added to the food web\n");
            return false;//return false if relationship exists
        }
    }
    //if the predator has no prey yet
    if (pWeb[predInd].prey== NULL){
       pWeb[predInd].prey = (int*)malloc(sizeof(int));
       if(pWeb[predInd].prey==NULL){
        printf("Memory allocation failed.\n");
        return false;
       }
       pWeb[predInd].prey[0]=preyInd;//Add the prey index
       pWeb[predInd].numPrey=1; //update number of prey
    }
    else{
        int* newPreyArray=(int*)malloc((pWeb[predInd].numPrey+1)*sizeof(int));
        if (newPreyArray==NULL){
            printf("Memory allocation failed.\n");
            return false;
        }
        //copy existing prey indices to new array
        for (int i=0;i < pWeb[predInd].numPrey;i++){
            newPreyArray[i]=pWeb[predInd].prey[i];
        }
        newPreyArray[pWeb[predInd].numPrey]=preyInd;//add new prey index
        free(pWeb[predInd].prey);//free old prey index
        pWeb[predInd].prey=newPreyArray;
        pWeb[predInd].numPrey++;
    }
    return true;
    
    

     

     

}

//function to remove an organism from the food web    
bool removeOrgFromWeb(Org** ppWeb, int* pNumOrg, int index) {
    //checkfor valid index
    if (index < 0 || index >= *pNumOrg){
        printf("Invalid extinction index. No organism removed from the food web.\n");
        return false;
    }
    free((*ppWeb)[index].prey);// free memory allocated for the prey

                                                                                                
    int newNumOrg = *pNumOrg-1;//calculate new number of organisms
    Org *newWeb = NULL;//pointer for new food web
    if(newNumOrg > 0){
        newWeb=(Org*)malloc(newNumOrg * sizeof(Org));
        if(newWeb==NULL){
            printf("Memory allocation failed. No organism removed from the food web.\n");
            return false;
        }

        //copy existing organism to new array skipping the removed one
        int i=0,j=0;
        while(i < *pNumOrg){
            if(i != index){
               newWeb[j]=(*ppWeb)[i];//copy the organism
               j++;
            }
            i++;
        }
        //update prey relationships of remaining organisms
        i=0;
        while(i < newNumOrg){
            int newNumPrey=0;
            j=0;
            while(j < newWeb[i].numPrey){
               if(newWeb[i].prey[j] != index){
                   newWeb[i].prey[newNumPrey]=newWeb[i].prey[j];
                   // Adjust prey index if it is greater than the removed index
                   if(newWeb[i].prey[newNumPrey] > index){
                    newWeb[i].prey[newNumPrey]--;
                   }
                   newNumPrey++;//increment new prey counter

                }
                j++;
            }
            //update the prey array if changes
            if(newNumPrey < newWeb[i].numPrey){
                if(newNumPrey > 0){
                   int* newPrey=(int*)malloc(newNumPrey * sizeof(int));
                   if (newPrey==NULL){
                       printf("Memory allocation failed for prey array.\n");
                       free(newWeb);
                       return false;
                    }
                    // copy new prey indices
                    for (int k=0;k<newNumPrey;k++){
                        newPrey[k]=newWeb[i].prey[k];
                    }
                    free(newWeb[i].prey);// free old prey array
                    newWeb[i].prey=newPrey; //update prey pointer
                }
                else{
                    free(newWeb[i].prey);// free prey array if there are no prey left
                    newWeb[i].prey=NULL;
                }
                newWeb[i].numPrey=newNumPrey;// update the number of prey
            }
            i++;
        }
    }

    free(*ppWeb);// free the old food web memory
    *ppWeb=newWeb; //update food web pointer
    *pNumOrg=newNumOrg; //update number of organisms
    return true;

}


   

    



//function to free all allocated memory associated with the food web
void freeWeb(Org* pWeb, int numOrg) {
    // TODO (Task 5): free all malloc'd memory associated with pWeb, 
    //               to prevent potential leaks before program terminates

    for (int i=0; i < numOrg; i++){
        if(pWeb[i].prey != NULL){
            free(pWeb[i].prey);// free each organism's prey array
        }
    }
    free(pWeb);// free the main food web array
    
}
// function to print the food web and the relationships between organism
void printWeb(Org* pWeb, int numOrg) {
    // TODO (Task 6): print the Food Web Organisms with what they eat (i.e. prey)
    int i=0;
    while(i < numOrg){
        printf("  (%d) %s", i, pWeb[i].name); // print the organism name
        if(pWeb[i].numPrey > 0){
            printf(" eats ");
            int j=0;
            while(j<pWeb[i].numPrey){
                printf("%s",pWeb[pWeb[i].prey[j]].name);
                if(j < pWeb[i].numPrey - 1){
                    printf(", ");
                }
                j++;
            }
        }
        printf("\n");
        i++;
    }

    
}
//print Apex Predators
void printApexPredator(Org* pWeb, int numOrg){
    //task 6
    bool* isPrey=(bool*)malloc(numOrg * sizeof(bool));
    int i=0;
    while(i < numOrg){
        isPrey[i]=false;
        i++;
    }
    i=0;
    while(i < numOrg){
        int j=0;
        while(j < pWeb[i].numPrey){
            isPrey[pWeb[i].prey[j]]=true;
            j++;
        }
        i++;
    }
    i=0;
    while(i < numOrg){
        if(!isPrey[i]){
            printf("  %s\n",pWeb[i].name);
        }
        i++;
    }
    free(isPrey);
}
// print producers
void printProducers(Org* pWeb, int numOrg){
    //task 6
    int i=0;
    while(i < numOrg){
        if(pWeb[i].numPrey==0){
            printf("  %s\n", pWeb[i].name);
        }
        i++;
    }
}
// prints most flexible eaters
void printMostFlexibleEaters(Org* pWeb, int numOrg){
    //task 6
    int maxPreyCount=0;
    int i=0;
    while(i < numOrg){
        if (pWeb[i].numPrey > maxPreyCount){
            maxPreyCount=pWeb[i].numPrey;
        }
        i++;
    }
    i=0;
    while(i < numOrg){
        if (pWeb[i].numPrey == maxPreyCount){
            printf("  %s\n",pWeb[i].name);
        }
        i++;
    }
}
// print tastiest food 
void printTastiestFood(Org* pWeb, int numOrg){
    //task 6
    int *preyCount=(int*)malloc(numOrg * sizeof(int));
    if(preyCount==NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    int i=0;
    while(i < numOrg){
        preyCount[i]=0;
        i++;
    }
    i=0;
    while(i < numOrg){
        int j=0;
        while(j<pWeb[i].numPrey){
            int preyInd=pWeb[i].prey[j];
            if(preyInd >=0 && preyInd < numOrg){
                preyCount[preyInd]++;
            }
            j++;
        }
        i++;
    }
    int maxCount=0;
    i=0;
    while(i < numOrg){
        if(preyCount[i]>maxCount){
            maxCount=preyCount[i];
        }
        i++;
    }
    i=0;
    while(i < numOrg){
        if(preyCount[i]==maxCount){
            printf("  %s\n",pWeb[i].name);
        }
        i++;
    }
    free(preyCount);
}
// calculate heights
void calculateHeights(Org* pWeb, int numOrg){
    //task 6
    int Heights[numOrg];
    int i=0;
    while(i < numOrg){
        Heights[i]=-1;
        i++;
    }
    i=0;
    while(i < numOrg){
        if(pWeb[i].numPrey==0){
            Heights[i]=0;
        }
        i++;
    }
    int updatedHeights = 1;
    while(updatedHeights){
        updatedHeights=0;
        i=0;
        
        while(i < numOrg){
            if(Heights[i]==-1){
                int preyHeight=-1;
                int calculatedPrey=1;
                int j=0;
                
                while(j < pWeb[i].numPrey){
                    int preyInd = pWeb[i].prey[j];
                    if(preyInd >= 0 && preyInd < numOrg){
                        if(Heights[preyInd]==-1){
                            calculatedPrey=0;
                            break;
                        }
                        else{
                            if(Heights[preyInd]> preyHeight){
                                preyHeight = Heights[preyInd];
                            }
                        }
                    }
                    j++;
                }
                if(calculatedPrey){
                    Heights[i]=preyHeight + 1;
                    updatedHeights=1;
                }
            }
            i++;
        }
    }
    i=0;
    while(i < numOrg){
        printf("  %s: %d\n",pWeb[i].name, Heights[i]);
        i++;
    }

}

// print types of animal
void printVoreTypes(Org* pWeb, int numOrg){ 
    //task 6
    printf("  Producers:\n");
    int i=0;
    while (i < numOrg){
        if(pWeb[i].numPrey==0){
            printf("    %s\n",pWeb[i].name);
        }
        i++;
    }
    printf("  Herbivores:\n");  // prints hernivores
    i=0;
    while(i < numOrg){
        bool IsAHerbivore=true;
        if(pWeb[i].numPrey > 0){
            int j=0;
            while(j < pWeb[i].numPrey){
                int preyIndex=pWeb[i].prey[j];
                if(pWeb[preyIndex].numPrey > 0){
                    IsAHerbivore=false;
                    break;
                }
                j++;
            }
            if(IsAHerbivore){
                printf("    %s\n", pWeb[i].name);
            }
        }
        i++;
    }
    printf("  Omnivores:\n");  // prints Omnivores 
    i=0;
    while(i < numOrg){
        bool eatsProducer=false;
        bool eatsConsumer=false;
        if(pWeb[i].numPrey > 0){
            int j=0;
            while(j < pWeb[i].numPrey){
                int preyIndex=pWeb[i].prey[j];
                if(pWeb[preyIndex].numPrey==0){
                    eatsProducer=true;
                }
                else{
                    eatsConsumer=true;
                }
                j++;
            }
            if(eatsProducer && eatsConsumer){
                printf("    %s\n",pWeb[i].name);
            }
        }
        i++;
    }
    printf("  Carnivores:\n"); //prints carnivores
    i=0;
    while(i < numOrg){
        bool IsACarnivore=true;
        if(pWeb[i].numPrey > 0){
            int j=0;
            while(j < pWeb[i].numPrey){
                int preyIndex=pWeb[i].prey[j];
                if(pWeb[preyIndex].numPrey==0){
                    IsACarnivore=false;
                    break;
                }
                j++;
            }
            if(IsACarnivore){
                printf("    %s\n",pWeb[i].name);
            }
        }
        i++;
    }

}
 
void displayAll(Org* pWeb, int numOrg, bool modified) {

    if (modified) printf("UPDATED ");
    printf("Food Web Predators & Prey:\n");
    printWeb(pWeb,numOrg); 
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Apex Predators:\n");
    printApexPredator(pWeb,numOrg);
    //  identify and print the organisms not eaten by any others
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Producers:\n");
    printProducers(pWeb,numOrg);
    //identify and print the organisms that eat no other organisms
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Most Flexible Eaters:\n");
    printMostFlexibleEaters(pWeb,numOrg);
    //identity and print the organism(s) with the most prey
    printf("\n");

if (modified) printf("UPDATED ");
    printf("Tastiest Food:\n");
    printTastiestFood(pWeb,numOrg);
    // identity and print organism(s) eaten by the most other organisms
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Food Web Heights:\n");
    calculateHeights(pWeb,numOrg);
    //  calculate and print the length of the longest chain from any 
    //                producer to each organism
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Vore Types:\n");
    printVoreTypes(pWeb,numOrg);
    //  classify all organisms and print each group
    //                (producers, herbivores, omnivores, & carnivores)
    printf("\n");

}
// function to set the program modes based on command line arguments
bool setModes(int argc, char* argv[], bool* pBasicMode, bool* pDebugMode, bool* pQuietMode) {
    
    
    *pBasicMode= false;
    *pDebugMode= false;
    *pQuietMode= false;

    bool basicUsed= false;
    bool debugUsed = false;
    bool quietUsed=false;

    for(int i=1;i < argc; i++){
        if(strncmp(argv[i],"-b",2)==0){
            if(basicUsed) {
                return false;//return false if basic mode is used more than once
            }
            *pBasicMode= true;
            basicUsed= true;
        }
        // check for debug mode
        else if(strncmp(argv[i],"-d",2)==0){
            if(debugUsed){
                return false;
            } 
            *pDebugMode= true;
            debugUsed= true;
        }
        // check for quiet mode
        else if(strncmp(argv[i],"-q",2)==0){
            if(quietUsed){
                return false;
            } 
            *pQuietMode= true;
            quietUsed= true;
        }
        else{
            return false;
        }

    }

    
    return true; 

}

//function to print ON or OFF based on the status of the mode
void printONorOFF(bool mode) {
    if (mode) {
        printf("ON\n");
    } else {
        printf("OFF\n");
    }
}


int main(int argc, char* argv[]) {  
    bool basicMode = false;
    bool debugMode = false;
    bool quietMode = false;

    if (!setModes(argc, argv, &basicMode, &debugMode, &quietMode)) {
        printf("Invalid command-line argument. Terminating program...\n");
        return 1;//exit program if invalid arguments
    }

    printf("Program Settings:\n");
    printf("  basic mode = ");
    printONorOFF(basicMode);
    printf("  debug mode = ");
    printONorOFF(debugMode);
    printf("  quiet mode = ");
    printONorOFF(quietMode);
    printf("\n");

    //initialise the number of organisms
    int numOrgs = 0;
    printf("Welcome to the Food Web Application\n\n");
    printf("--------------------------------\n\n");

    Org* pWeb = NULL;//pointer to the food web array

    printf("Building the initial food web...\n");
    // ask user to enter organism names until they enter DONE
    if (!quietMode) printf("Enter the name for an organism in the web (or enter DONE): ");
    char tempName[20] = "";
    scanf("%s",tempName); 
    if (!quietMode) printf("\n");
    while (strcmp(tempName,"DONE") != 0) {
        // add organism to web 
        addOrgToWeb(&pWeb,&numOrgs,tempName);
        // if debug mode is on, display updated food web
        if (debugMode) {
            printf("DEBUG MODE - added an organism:\n");
            printWeb(pWeb,numOrgs);
            printf("\n");
        }
        // asking for next organism name
        if (!quietMode) printf("Enter the name for an organism in the web (or enter DONE): ");
        scanf("%s",tempName); 
        if (!quietMode) printf("\n");
    }
    if (!quietMode) printf("\n");
    // asking user to enter predator prey relationships
    if (!quietMode) printf("Enter the pair of indices for a predator/prey relation.\n");
    if (!quietMode) printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
    if (!quietMode) printf("The format is <predator index> <prey index>: ");  
    int predInd, preyInd;
    scanf("%d %d",&predInd, &preyInd);
    if (!quietMode) printf("\n");

    while (predInd >= 0 && preyInd >= 0 && predInd < numOrgs &&  preyInd < numOrgs && predInd != preyInd) {
        addRelationToWeb(pWeb,numOrgs,predInd,preyInd);
        // if debug mode is on display the updated food web
        if (debugMode) {
            printf("DEBUG MODE - added a relation:\n");
            printWeb(pWeb,numOrgs);
            printf("\n");
        }
        if (!quietMode) printf("Enter the pair of indices for a predator/prey relation.\n");
        if (!quietMode) printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
        if (!quietMode) printf("The format is <predator index> <prey index>: ");
        
        scanf("%d %d",&predInd, &preyInd);  
        if (!quietMode) printf("\n");
    }
    printf("\n");

    printf("--------------------------------\n\n");
    printf("Initial food web complete.\n");
    printf("Displaying characteristics for the initial food web...\n");
    //display all organisms and their prey in initial food web
    displayAll(pWeb,numOrgs,false);


    //modify food web if baisc mode is not active
    if (!basicMode) {
        printf("--------------------------------\n\n");
        printf("Modifying the food web...\n\n");
        char opt = '?';
        // continue till user quits
        while (opt != 'q') {
            if (!quietMode) {
                printf("Web modification options:\n");
                printf("   o = add a new organism (expansion)\n");
                printf("   r = add a new predator/prey relation (supplementation)\n");
                printf("   x = remove an organism (extinction)\n");
                printf("   p = print the updated food web\n");
                printf("   d = display ALL characteristics for the updated food web\n");
                printf("   q = quit\n");
                printf("Enter a character (o, r, x, p, d, or q): ");
            }
            scanf(" %c", &opt);
            if (!quietMode) printf("\n\n");

            if (opt == 'o') {
                // add a new organism
                char newName[20];
                if (!quietMode) printf("EXPANSION - enter the name for the new organism: ");
                scanf("%s",newName);
                if (!quietMode) printf("\n");
                printf("Species Expansion: %s\n", newName);
                addOrgToWeb(&pWeb,&numOrgs,newName);
                printf("\n");

                if (debugMode) {
                    printf("DEBUG MODE - added an organism:\n");
                    printWeb(pWeb,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'x') {
                //remove an organism
                int extInd;
                if (!quietMode) printf("EXTINCTION - enter the index for the extinct organism: ");
                scanf("%d",&extInd);
                if (!quietMode) printf("\n");
                if (extInd >= 0 && extInd < numOrgs) {
                    printf("Species Extinction: %s\n", pWeb[extInd].name);
                    removeOrgFromWeb(&pWeb,&numOrgs,extInd);
                } else {
                    printf("Invalid index for species extinction\n");
                }
                printf("\n");
                
                if (debugMode) {
                    printf("DEBUG MODE - removed an organism:\n");
                    printWeb(pWeb,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'r') {
                //add a predator prey relation
                if (!quietMode) printf("SUPPLEMENTATION - enter the pair of indices for the new predator/prey relation.\n");
                if (!quietMode) printf("The format is <predator index> <prey index>: ");
                scanf("%d %d",&predInd, &preyInd);
                if (!quietMode) printf("\n");

                if (addRelationToWeb(pWeb,numOrgs,predInd,preyInd)) {
                    printf("New Food Source: %s eats %s\n", pWeb[predInd].name, pWeb[preyInd].name);
                };
                printf("\n");
                if (debugMode) {
                    printf("DEBUG MODE - added a relation:\n");
                    printWeb(pWeb,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'p') {
                //display the updated food web
                printf("UPDATED Food Web Predators & Prey:\n");
                printWeb(pWeb,numOrgs);
                printf("\n");
                
            } else if (opt == 'd') {
                printf("Displaying characteristics for the UPDATED food web...\n\n");
                displayAll(pWeb,numOrgs,true);

            }
            printf("--------------------------------\n\n");
        
        }
        
    }
    // free the dynamically allocated memory to the food web
    freeWeb(pWeb,numOrgs);

    //printf("\n\n");

    return 0;
}

