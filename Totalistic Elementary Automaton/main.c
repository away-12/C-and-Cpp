//Totalistic Cellular Automaton

#include <stdio.h>
#include <stdbool.h>
//size of cellular automation
const int WORLD_SIZE = 65;
//structure for each cell
typedef struct cell_struct{
    int localSum; // total sum of local cells, [left] + [me] + [right]: possible values are 0-6
    int status;   // this cell's current status: 0, 1, or 2
    int count;    // running accumulated count of this cell's active status for all generations
} cell;

//Function to set the value array
bool setValArray(int valArray[7], int rule) {
    
    
    if (rule < 0 || rule > 2186){
        return false;
    }
    for (int i=0; i < 7;i++){
        valArray[i]=rule % 3; //extract the ternary digit
        rule/=3; //divide for next digit
    }
    return true;
    
}
//function to compute sum of all cell statuses
int worldSum(cell world[WORLD_SIZE]) {
    int sum = 0;
    for(int i=0; i<WORLD_SIZE; i++) {
        sum += world[i].status;
    }
    return sum;
}

//To update local sums
void setSums(cell world[WORLD_SIZE]) {

    
    for (int i=0;i < WORLD_SIZE; i++){
        int left, right;
        if (i==0){
            left= WORLD_SIZE - 1;
        }else{
            left=i-1;
        }
        if (i==WORLD_SIZE - 1){
            right=0;
        }else{
            right=i+1;
        }
        world[i].localSum=world[left].status + world[i].status + world[right].status;
    }
}

//function to evolve world to next generation and return the total sum of statuses
int evolveWorld(cell world[WORLD_SIZE], int ruleValArray[7]) {
    int totalSum=0;
    for (int i=0;i< WORLD_SIZE;i++){
        int localSum=world[i].localSum;
        int newStatus=ruleValArray[localSum];
        world[i].count+=newStatus;
        world[i].status=newStatus;
        totalSum += newStatus;
    }
    return totalSum;
    
}


int main() {
    cell world[WORLD_SIZE];
    bool valid;
    int rule;
    int valArray[7];
    int generations;
    int initialValue;


    printf("Welcome to the Totalistic Cellular Automaton!\n");
    //valid rule number prompt
    while(!valid){
        printf("Enter the rule # (0-2186): \n");
        scanf("%d",&rule);
        valid = setValArray(valArray, rule);
    }
    printf("\n");
    printf("The value array for rule #%d is ",rule);
    for(int i = 6; i >= 0; i--){
        printf("%d", valArray[i]);
    }
    printf("\n");
    printf("\n");
    

    //display possible states based on local sums
    printf("The evolution of all possible states are as follows:\n");
    printf("Local Sum:   6       5       4       3       2       1       0      \n");
    printf("States:    |+++|   |++-|   |++ |   |+- |   |-- |   |-  |   |   |    \n");
    printf("                   |+-+|   |+ +|   |+ -|   |- -|   | - |            \n");
    printf("                   |-++|   | ++|   |-+ |   | --|   |  -|            \n");
    printf("                           |+--|   | +-|   |+  |                    \n");
    printf("                           |-+-|   |- +|   | + |                    \n");
    printf("                           |--+|   | -+|   |  +|                    \n");
    printf("                                   |---|                            \n");
    printf("New Status: ");
    for (int i=6; i>=0;i--){
        printf("|");
        if(valArray[i]==2){
            printf("+");
        } else if(valArray[i]==1){
            printf("-");
        } else {
            printf(" ");
        }
        printf("|");
        if(i >= 0){
            printf("     ");
        }
    }
    printf("\n");
    printf("\n");


    //number of generations
    printf("Enter the number of generations (1-49): \n");     
    
    scanf("%d",&generations);
    while(generations < 1 || generations > 49){
        printf("Enter the number of generations (1-49): \n");
        scanf("%d",&generations);
    }
    printf("Enter the value (1 or 2) for the initial active cell: \n");
    scanf("%d",&initialValue);
    while(initialValue != 1 && initialValue != 2){
        printf("Enter the value (1 or 2) for the initial active cell: \n");
        scanf("%d",&initialValue);
    }
     

    //initialise world of cells
    for(int i=0;i < WORLD_SIZE;i++){
        world[i].status=0;
        world[i].count=0;
        if (i == WORLD_SIZE / 2)
            world[i].count = initialValue;
        world[i].localSum=0;
    }
    int midIndex= WORLD_SIZE / 2;
    world[midIndex].status=initialValue;
    setSums(world);
    printf("\n");

    printf("Initializing world & evolving...\n");
 //specified number of generations
for (int userGen= 0; userGen < generations; userGen++){
        for(int i=0;i < WORLD_SIZE; i++){
            if (world[i].status==2){
                printf("+");
            } else if (world[i].status==1){
                printf("-");
            } else {
                printf(" ");
            }
        }
        int totalSum = worldSum(world);
        printf(" %d \n", totalSum); //print total sum of statuses
        if (userGen == generations - 1)
            break;
        evolveWorld(world, valArray); //evolve next generation
        setSums(world); //local sum updation
    }
    
    //final results
    for (int i=0;i < WORLD_SIZE;i++){
        printf("_");
    }
    printf("\n");
    //accumalated counts(tens digits)
    for (int i=0;i < WORLD_SIZE;i++){
        int sum = world[i].count;
        if (sum==0){
            printf(" ");
        } else if (sum < 10){
            printf(" ");
        } else {
            printf("%d",sum/10);
        }
    }
    printf("\n");
    //accumalated counts(unit digits)
    for (int i=0;i < WORLD_SIZE;i++){
        int sum = world[i].count;
        if (sum==0){
            printf(" ");
        } else {
            printf("%d",sum % 10);
        }
    }
    printf("\n");
    return 0;
}
    

    
    
    
