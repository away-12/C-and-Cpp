// gameboard.h
//
//----------------------------------------------------------------------------------------
// Program 6: Escape the Labyrith
// Course: CS 211, Fall 2024, UIC
// Author: Arya Wayal
//----------------------------------------------------------------------------------------
// Description: The project involves building a polymorphic grid based game where the hero
//             navigates obstacles to reach an escape ladder, with dynamic movement rules
//             and collision handling.
//----------------------------------------------------------------------------------------



#ifndef _GAMEBOARD_H
#define _GAMEBOARD_H

#include <cstdlib>
#include <iostream>
#include <string>
#include <ctime>
#include <stdexcept>

#include "boardcell.h"
#include "grid.h"

using namespace std;

class GameBoard {
	private: 
	    Grid<BoardCell*> board;
        size_t numRows;
        size_t numCols;
        size_t HeroRow; // Hero's position row
	    size_t HeroCol; // Hero's position column
        int numMonsters;
        int numSuperMonsters;
        int numAbysses;
        int numBats;
        bool wonGame; // false, unless the Hero reached the exit successfully

		
	public: 
		/* default constructor */
        GameBoard() {
            numMonsters = 4;
            numSuperMonsters = 2;
            numAbysses = 50;
            numBats = 2;
            wonGame = false;
            
            this -> numRows = 15;
            this -> numCols = 40;
            
            Grid<BoardCell*> boardnew(numRows, numCols);
            board = boardnew;
            
            blankBoard();
        }
        
        /* param constructor */
        GameBoard(size_t numRows, size_t numCols) {
            numMonsters = 4;
            numSuperMonsters = 2;
            numAbysses = 20;
            numBats = 3;
            wonGame = false;
            
            this -> numRows = numRows;
            this -> numCols = numCols;
            
            Grid<BoardCell*> boardnew(numRows, numCols);
            board = boardnew;
            
            blankBoard();
        }
        
        /* destructor */
        virtual ~GameBoard() {
            for (size_t row = 0; row < board.numrows(); row++) {
                for (size_t col = 0; col < board.numcols(row); col++) {
                    delete board(row, col);
                }
            }
        }

        void blankBoard() {
            for (size_t row = 0; row < board.numrows(); row++) {
                for (size_t col = 0; col < board.numcols(row); col++) {
                    board(row, col) = new Nothing(row,col);
                }
            }
        }

        char getCellDisplay(size_t r, size_t c) {
            return board(r,c)->display();
        }

        void setCell(BoardCell* myCell, size_t r, size_t c) {
            board(r,c) = myCell;
        }
    
        void freeCell(size_t r, size_t c) {
            delete board(r,c);
        }

        // fills board with by randomly placing...
        //  - Hero (H) in the first three columns
        //  - EscapeLadder (*) in last three columns
        //  - 3 vertical Walls (+), each 1/2 of board height, in middle segment
        //  - Abyss cells (#), quantity set by numAbysses, in middle segment
        //  - Baddies [Monsters (m), Super Monsters (M), & Bats (~)] in middle segment;
        //    number of Baddies set by numMonsters, numSuperMonsters, & numBats
        void setupBoard(int seed) {
            srand(seed);
            size_t r,c;

            r = rand() % numRows;
            c = rand() % 3;
            delete board(r,c);
            board(r,c) = new Hero(r,c);
            HeroRow = r;
            HeroCol = c;

            r = rand() % numRows;
            c = numCols - 1 - (rand() % 3);
            delete board(r,c);
            board(r,c) = new EscapeLadder(r,c);
            
            int sizeMid = numCols - 6;

            c = 3 + (rand() % sizeMid);
            for (r = 0; r < numRows/2; ++r) {
                delete board(r,c);
                board(r,c) = new Wall(r,c);
            }
            size_t topc = c;

            while (c == topc || c == topc-1 || c == topc+1) {
                c = 3 + (rand() % sizeMid);
            }
            for (r = numRows-1; r > numRows/2; --r) {
                delete board(r,c);
                board(r,c) = new Wall(r,c);           
            }
            size_t botc = c;

            while (c == topc || c == topc-1 || c == topc+1 || c == botc || c == botc-1 || c == botc+1) {
                c = 3 + (rand() % sizeMid);
            }
            for (r = numRows/4; r < 3*numRows/4; ++r) {
                delete board(r,c);
                board(r,c) = new Wall(r,c);
            }

            for (int i = 0; i < numMonsters; ++i) {
                r = rand() % numRows;
                c = 3 + (rand() % sizeMid);
                while (board(r,c)->display() != ' ') {
                    r = rand() % numRows;
                    c = 3 + (rand() % sizeMid);
                }
                delete board(r,c);
                board(r,c) = new Monster(r,c);  
                board(r,c)->setPower(1);        
            }

            for (int i = 0; i < numSuperMonsters; ++i) {
                r = rand() % numRows;
                c = 3 + (rand() % sizeMid);
                while (board(r,c)->display() != ' ') {
                    r = rand() % numRows;
                    c = 3 + (rand() % sizeMid);
                }
                delete board(r,c);
                board(r,c) = new Monster(r,c); 
                board(r,c)->setPower(2);               
            }

            for (int i = 0; i < numBats; ++i) {
                r = rand() % numRows;
                c = 3 + (rand() % sizeMid);
                while (board(r,c)->display() != ' ') {
                    r = rand() % numRows;
                    c = 3 + (rand() % sizeMid);
                }
                delete board(r,c);
                board(r,c) = new Bat(r,c); 
            }

            for (int i = 0; i < numAbysses; ++i) {
                r = rand() % numRows;
                c = 3 + (rand() % sizeMid);
                while (board(r,c)->display() != ' ') {
                    r = rand() % numRows;
                    c = 3 + (rand() % sizeMid);
                }
                delete board(r,c);
                board(r,c) = new Abyss(r,c);              
            }
        }

        // neatly displaying the game board 
		void display( ) {
            cout << '-';
            for (size_t col = 0; col < board.numcols(0); col++) {
                cout << '-';
            }
            cout << '-';
            cout << endl;
            for (size_t row = 0; row < board.numrows(); row++) {
                cout << '|';
                for (size_t col = 0; col < board.numcols(row); col++) {
                    cout << board(row,col)->display();
                }
                cout << '|';
                cout << endl;
            }
            cout << '-';
            for (size_t col = 0; col < board.numcols(0); col++) {
                cout << '-';
            }
            cout << '-';
            cout << endl;
            
        }
		
        bool getWonGame() {
            return wonGame;
        }
        
        // distributing total number of monsters so that 
        //  ~1/3 of num are Super Monsters (M), and
        //  ~2/3 of num are Regular Monsters (m)
        void setNumMonsters(int num) {
            numSuperMonsters = num/3;
            numMonsters = num - numSuperMonsters;
        }

        void setNumAbysses(int num) {
            numAbysses = num;
        }

        void setNumBats(int num) {
            numBats = num;
        }

        size_t getNumRows() {
            return numRows;
        }

        size_t getNumCols() {
            return numCols;
        }

        
        
        
        // getter for Hero's position, which are private data members
        //      int HeroRow;
	    //      int HeroCol;
        // row and col are passed-by-reference

        void getHeroPosition(size_t& row, size_t& col) {
            


            row = HeroRow;  
            col = HeroCol;  
        }

        

        //
        // setter for Hero's position, which are private data members
        //      int HeroRow;
	    //      int HeroCol;

        void setHeroPosition(size_t row, size_t col) {

            HeroRow=row;
            HeroCol=col;
        
        }

        

        // updater for Hero's position, which are private data members
        //      int HeroRow;
	    //      int HeroCol;
        // this function should find Hero in board and update
        //      HeroRow and HeroCol with the Hero's updated position;

        void findHero() {

            bool found=false;
            for(size_t row=0; row<board.numrows();++row){
                if(found){
                    break;
                }
                for (size_t col=0; col<board.numcols(row);++col){
                    if(board(row,col)->isHero()){
                        setHeroPosition(row, col);
                        found=true;
                        break;
                    }
                }
            }
            //Hero cannot be found in board
            if (!found){
                setHeroPosition(-1, -1);
            }
        
        }

        
        
        bool makeMoves(char HeroNextMove) {

            //
            // this function should use some try/catch statements for handling collision exceptions;
            // some sample code is provided to get you started...

            // determine where hero proposes to move to
            //initialise all cells on the board

            for (size_t row=0; row<board.numrows(); ++row){
                for(size_t col=0; col < board.numcols(row);++col){
                    board(row,col)->setMoved(false);
                }
            }
            
            bool heroStillOnBoard=false; //to track if hero is on board
            size_t newR=HeroRow;//new row for hero
            size_t newC=HeroCol; //new column for hero
            //set next move for hero
            
            
            
            try {
                //attempt to calculate new position
                board(HeroRow,HeroCol)->setNextMove(HeroNextMove);
                board(HeroRow,HeroCol)->attemptMoveTo(newR,newC,HeroRow,HeroCol);

                //ensure new position stays within bounds

                if (newR >= numRows || newR < 0 ){
                    newR = HeroRow;
                }
                if (newC >= numCols || newC < 0){
                    newC= HeroCol;
                }

                //prevent movement into barrier

                if(board(newR, newC)->isBarrier()){
                    if(newR != HeroRow && newC != HeroCol){
                        newC=HeroCol;
                        if(board(newR, newC)->isBarrier()){
                            newR = HeroRow;
                        }
                    }
                
                    if(board(newR, newC)->isBarrier()){
                       throw runtime_error("Hero attempted to move into barrier");
                    }
                }

                //handle various scenarios based on type of cell
                if(board(newR, newC)->isExit()){
                   cout<< "Escaped successfully!"<<endl;
                   wonGame=true;
                   freeCell(HeroRow, HeroCol);
                   board(HeroRow, HeroCol)=new Nothing(HeroRow, HeroCol);
                
                   heroStillOnBoard=true;
                }
                if (board(newR, newC)->isHole()){
                    //hero falls in hole
                   cout << "Hero fell in Abyss. Game over !"<<endl;
                   freeCell(HeroRow, HeroCol);
                   board(HeroRow, HeroCol)=new Nothing(HeroRow, HeroCol);
                
                    heroStillOnBoard=true;
                }
                if(board(newR, newC)->isBaddie()){
                cout<<"Baddie captured Hero. Game over!"<<endl;
                freeCell(HeroRow, HeroCol);
                board(HeroRow, HeroCol)=new Nothing(HeroRow, HeroCol);

                

                heroStillOnBoard=true;
                
                }
                if(board(newR, newC)->isSpace()){
                    //hero moves into an empty cell
                   cout<<"Hero moves to empty cell!"<<endl;
                   freeCell(newR,newC);
                
                   board(newR,newC)=board(HeroRow,HeroCol);
                   board(newR,newC)->setRow(newR);
                   board(newR,newC)->setCol(newC);
                   board(HeroRow, HeroCol)=new Nothing(HeroRow, HeroCol);
                
                   setHeroPosition(newR, newC);
                }


                
                
                

                
                
            
            }
            catch(const runtime_error& excpt){
                //handle collision exceptions
                cout<<excpt.what()<<endl;
                cout<<"Hero in place"<<endl;
            }




            //moves the baddie
            for(size_t row= board.numrows(); row-- > 0;){
                for(size_t col=board.numcols(row); col-- > 0;){
                    if(!board(row,col)->isBaddie() ||board(row,col)->getMoved()){
                        continue;
                    }

                    BoardCell* baddiePtr=board(row,col);//pointer to baddie
                        
                    size_t baddieNewR=row; //new row for baddie
                    size_t baddieNewC=col;//new column for baddie

                           //calculate baddies new position
                    if(HeroRow != (size_t)-1 && HeroCol != (size_t)-1){
                        baddiePtr->attemptMoveTo(baddieNewR,baddieNewC,HeroRow,HeroCol);

                    }
                    else{
                        baddieNewR=row;
                        baddieNewC=col;
                    }

                    //baddie stays within bounds

                    if(baddieNewR >= numRows){
                        baddieNewR=row;
                    }
                    if(baddieNewC >= numCols){
                        baddieNewC=col;
                    }

                    //baddie interactions with various cells

                    if(board(baddieNewR,baddieNewC)->isBarrier() || board(baddieNewR,baddieNewC)->isExit()){
                        if(baddieNewR != row && baddieNewC != col){
                            baddieNewC=col;
                            if(board(baddieNewR,baddieNewC)->isBarrier() || board(baddieNewR,baddieNewC)->isExit()){
                                baddieNewR=row;

                                if(board(baddieNewR,baddieNewC)->isBarrier() || board(baddieNewR,baddieNewC)->isExit()){
                                    baddieNewR=row;
                                    baddieNewC=col;
                                }

                            }
                        }
                        else{
                            baddieNewR=row;
                            baddieNewC=col;
                        }
                    }

                           


                            
                            //handle baddie falling into a hole

                            if (board(baddieNewR,baddieNewC)->isHole()){
                                cout<<"Baddie fell in Abyss"<<endl;
                                baddiePtr->setMoved(true);
                                freeCell(row,col);
                                board(row,col)=new Nothing(row,col);
                                continue;
                            }

                            if(board(baddieNewR,baddieNewC)->isBaddie()){
                                //cout<<"Baddie attemots to move in another baddie"<<endl;
                                baddiePtr->setMoved(true);
                                continue;
                            }
            
                            //baddie capturing the hero
                            if (board(baddieNewR,baddieNewC)->isHero()){
                                cout<<"Baddie caught Hero"<<endl;
                                freeCell(HeroRow, HeroCol);
                                board(baddieNewR,baddieNewC)=baddiePtr;
                                baddiePtr->setRow(baddieNewR);
                                baddiePtr->setCol(baddieNewC);
                                board(row,col)=new Nothing(row,col);

                                
                                baddiePtr->setMoved(true);

                                heroStillOnBoard=true;
                                continue;


                            }
                            

                            //handle baddie moving into an empty space
                            if(board(baddieNewR,baddieNewC)->isSpace()){
                                freeCell(baddieNewR,baddieNewC);
                                board(baddieNewR,baddieNewC)=baddiePtr;
                                baddiePtr->setRow(baddieNewR);
                                baddiePtr->setCol(baddieNewC);
                                board(row,col)=new Nothing(row,col);
                                
                                baddiePtr->setMoved(true);
                                continue;

                            }
                            
                            baddiePtr->setMoved(true);
          
                            }

                        

                    }
                    //update hero position on board
                    if(heroStillOnBoard){
                        setHeroPosition(-1,-1);
                    }
                    else{
                        findHero();//locate hero on board
                    }
                    if((HeroRow==(size_t)-1 && HeroCol==(size_t)-1)){
                        return false;//hero no longer on board
                    }
                    return true;//hero still on board


                }
            
        
};

#endif //_GAMEBOARD_H