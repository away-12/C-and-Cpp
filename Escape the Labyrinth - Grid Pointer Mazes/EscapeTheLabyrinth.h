#include <utility>
#include <random>
#include <set>
#include "grid.h"
#include "maze.h"
using namespace std;

/* Change constant kYourNetID to store your netID 
 *    - your submission will be manually inspected to ensure
 *      you have used the exact string that is your netID
 *    - thus, it is vital you understand what your netID is
 *    - ex: Professor Reckinger's email is scotreck@uic.edu, so
 *          Professor Reckinger's netID is scotreck     
 *    - ex: Professor Kidane's email is ekidan2@uic.edu, so
 *          Professor Kidane's netID is ekidan2     
 *    - ex: Student Sparky's email is sspark211@uic.edu, so
 *          Student Sparky's netID is sspark211 
 * WARNING: Once you've set set this constant and started 
 * exploring your maze, do NOT edit the value of kYourNetID. 
 * Changing kYourNetID will change which maze you get back, 
 * which might invalidate all your hard work!
 */
const string kYourNetID = "awaya2"; //my netid

/*  these constants contain the paths out of my mazes. */
const string kPathOutOfRegularMaze = "SENEEWWSWSESENNEWSSEN";
const string kPathOutOfTwistyMaze = "ENESSWE";

bool isPathToFreedom(MazeCell *start, const string& moves) {
    //return false if the starting cell is null
    if(!start){
        return false;
    }
    //flags to track if required items have been collected.
    bool Spellbook=(start->whatsHere=="Spellbook");
    bool Wand = (start->whatsHere=="Wand");
    bool Potion=(start->whatsHere=="Potion");
    
    //Pointer to keep track of current cell
    MazeCell *curr = start;

    //loop through each move
    for(char move: moves){
        if(move != 'N' && move != 'S' && move!='E' && move != 'W'){
            return false;
        }
        //update the current cell pointer
        if(move=='N' && curr->north){
            curr=curr->north;//move north if possibe
        } else if (move=='S' && curr->south){
            curr=curr->south;//move south
        } else if (move=='E' && curr->east){
            curr=curr->east;//move east
        } else if (move=='W' && curr->west){
            curr=curr->west;//move west
        }else{
            return false;//if move is invalid
        }
        //check if current cell has the required item and update
        if(curr->whatsHere=="Spellbook"){
            Spellbook=true;
        }else if (curr->whatsHere=="Wand"){
            Wand=true;
        }else if (curr->whatsHere=="Potion"){
            Potion=true;
        }

    }
    //return true if all items have been collected
    return Spellbook && Wand && Potion;
    
    
}
