//----------------------------------------------------------------------------------------
// Program 6: Escape the Labyrith
// Course: CS 211, Fall 2024, UIC
// Author: Arya Wayal
//----------------------------------------------------------------------------------------
// Description: The project involves building a polymorphic grid based game where the hero
//             navigates obstacles to reach an escape ladder, with dynamic movement rules
//             and collision handling.
//----------------------------------------------------------------------------------------



#pragma once

#include <iostream>
#include <exception>
#include <stdexcept>
#include <algorithm>

using namespace std;


//templete class grid 
template<typename T>
class Grid {
private:
//represent single row
  struct ROW {
    T*  Cols;     // array of column elements
    size_t NumCols;  // total # of columns (0..NumCols-1)
  };

  ROW* Rows;     // array of ROWs
  size_t  NumRows;  // total # of rows (0..NumRows-1)
    
public:
  //
  // default constructor:
  //
  // Called automatically by to construct a 4x4 Grid. 
  // All elements initialized to default value of T.
  //
  Grid() {
    Rows = new ROW[4];  // 4 rows
    NumRows = 4;

    // initialize each row to have 4 columns:
    for (size_t r = 0; r < NumRows; ++r) {
      Rows[r].Cols = new T[4];
      Rows[r].NumCols = 4;

      // initialize the elements to their default value:
      for (size_t c = 0; c < Rows[r].NumCols; ++c) {
        Rows[r].Cols[c] = T();  // default value for type T:
      }
    }
  }

  //
  // parameterized constructor:
  //
  // Called automatically to construct a Grid 
  // with R rows, where each row has C columns. 
  // All elements initialized to default value of T.
  //
  Grid(size_t R, size_t C) {

    NumRows=R;
    Rows=new ROW[NumRows]; //allocate memory for rows
    for(size_t r=0; r < NumRows; ++r){
        Rows[r].Cols=new T[C]; //allocate memory for columns
        Rows[r].NumCols=C; 
        //set all elements in the row
        for(size_t c = 0; c < Rows[r].NumCols; ++c){
            Rows[r].Cols[c]=T();
        }
    }

  }
    
  //
  // destructor:
  //
  // Called automatically to free memory for this Grid including all rows and their columns
  //
  virtual ~Grid() {
    //free memory for each row's columns
    for(size_t r = 0; r < NumRows; ++r){
        delete[] Rows[r].Cols;
    }
    //free memory for the rows array
    delete[] Rows;


  }


  //
  // copy constructor:
  //
  // Called automatically to construct a Grid that contains a
  // copy of an existing Grid.  Example: this occurs when passing
  // Grid as a parameter by value
  //
  //   void somefunction(Grid<int> G2)  <--- G2 is a copy:
  //   { ... }
  // All elements and structure are duplicated.
  Grid(const Grid<T>& other) {
      
      NumRows= other.NumRows;
      Rows = new ROW[NumRows]; //allocate memory for rows
      for(size_t r = 0; r < NumRows;++r){
        Rows[r].NumCols = other.Rows[r].NumCols;//allocate memory for columns
        Rows[r].Cols = new T[Rows[r].NumCols];
        for(size_t c=0; c < Rows[r].NumCols; ++c){
            Rows[r].Cols[c]=other.Rows[r].Cols[c];
        }
      }

  
  }
    
  //
  // copy operator=
  // assigns content of one grid to another, ensuring proper clean up
  // Called when one Grid is assigned into another, i.e. this = other;
  //
  Grid& operator=(const Grid& other) {
    if(this != &other){
      Grid<T> temp(other);
      for (size_t r=0; r < NumRows; ++r){
        delete[] Rows[r].Cols;
      }
      delete[] Rows;
      //cody data from the temporary grid
      NumRows = temp.NumRows;
      Rows= new ROW[NumRows];
      for (size_t r=0; r < NumRows; ++r){
        Rows[r].NumCols = temp.Rows[r].NumCols;
        Rows[r].Cols=new T[Rows[r].NumCols];
        for(size_t c=0; c < Rows[r].NumCols; ++c){
            Rows[r].Cols[c]=temp.Rows[r].Cols[c];
        }
      }
    }
    return *this;  //return current object
      
  }

  //
  // numrows
  //
  // Returns the # of rows in the Grid.  
  // The indices for these rows are 0..numrows-1.
  //
  size_t numrows() const {
      
        
    return NumRows;  //return number of rows
  }
  

  //
  // numcols
  //
  // Returns the # of columns in row r.  
  // The indices for these columns are 0..numcols-1.  
  // For now, each row has the same number of columns.
  //
  size_t numcols(size_t r) const {
      
      
      if(r >= NumRows) {
        return 0;//invalid row index
      }
      return Rows[r].NumCols;  

  }


  //
  // size- return total elements
  //
  // Returns the total # of elements in the Grid.
  //
  size_t size() const {
      
      
      size_t sizeTotal=0;
      for(size_t r=0; r < NumRows;++r){
        sizeTotal += Rows[r].NumCols;
      }
      return sizeTotal; 
  } 


  //
  // ()
  //
  // Returns a reference to the element at location (r, c);
  // this allows you to access or assign the element:
  //
  //    grid(r, c) = ... assign value
  //    cout << grid(r, c) << endl; access value
  //
  T& operator()(size_t r, size_t c) {
    //   static T temp=T();
      if(r >= NumRows || c>= Rows[r].NumCols){
        throw out_of_range("Not in range"); //index out of range
      }
    return Rows[r].Cols[c];  
  }

  // 
  // _output
  //
  // Outputs the contents of the grid; for debugging purposes.  
  // each row is output on separate line.
  //
  void _output() {
    for(size_t r=0; r < NumRows; ++r){
        cout<< "Row "<<r<<": ";
        for(size_t c=0; c < Rows[r].NumCols;++c){
            cout<<Rows[r].Cols[c];
            if(c < Rows[r].NumCols - 1){
                cout<<", ";
            }
        }
        cout<<endl;
    }
      
      
  }

};
