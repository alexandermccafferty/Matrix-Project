#include<iostream>
#include "matrix.h"
#include<limits>
#include<random>
#include<iomanip>
#include"input.h"

//static variable, so all instances can access the 1 global instance
int MatrixClass::allocations = 0;

//default constructor
MatrixClass::MatrixClass(){
    grid = nullptr;
    rows = 0;
    cols = 0;
}

//destructor, so that memory doesn't leak when using delete[] in main
MatrixClass::~MatrixClass(){
    clearMatrix();
}

//copy constructor
//paramater: get a reference to an immutable matrix to be copied
MatrixClass::MatrixClass(const MatrixClass& orig){
    //copy row and col amount from original
    rows = orig.rows;
    cols = orig.cols;

    //check if null
    if(orig.grid == nullptr){
        grid = nullptr;
        return;
    }

    //set up a new grid
    grid = new int*[rows];
    incAlloc(&allocations, rows);
    //fill each row with a new column, like before
    for(int i = 0; i < rows; i++){
        grid[i] = new int[cols]();
        incAlloc(&allocations, cols);
        //fill each column with the corresponding original data
        for(int j = 0; j < cols; j++){
            grid[i][j] = orig.grid[i][j];
        }
    } 
}

//copy assignment operator
//when = is used on a MatrixClass object, this is called to deep copy rather than shallow copy
MatrixClass& MatrixClass::operator=(const MatrixClass& orig){
    //"this" is a pointer referring to the object that is calling the function
    if(this == &orig){
        //returning *this is dereferencing the pointer pointing to itself, basically the object returns itself
        return *this;
    }

    //empty current matrix to prepare for copying
    clearMatrix();
    //the rest is basically the same as the copy constructor but it returns itself

    rows = orig.rows;
    cols = orig.cols;

    //check if null
    if(orig.grid == nullptr){
        grid = nullptr;
        return *this;
    }

    //set up a new grid
    grid = new int*[rows];
    incAlloc(&allocations, rows);
    for(int i = 0; i < rows; i++){
        grid[i] = new int[cols]();
        incAlloc(&allocations, cols);
        for(int j = 0; j < cols; j++){
            grid[i][j] = orig.grid[i][j];
        }
    } 
    //return self back to the =
    return *this;
}

//creates the actual matrix structure
void MatrixClass::createMatrix(int rowNum, int colNum){    
    if(grid == nullptr){
        rows = rowNum;
        cols = colNum;
        //grid is given the pointer created by new int*, which returns the pointer to the int pointer array it created of size rows
        grid = new int*[rows];
        incAlloc(&allocations, rows);
        //assign each row pointer, grid[i], with the pointer of the int array that new int[cols] returns
        //() at the end fills them all with 0
        for(int i = 0; i < rows; i++){
            grid[i] = new int[cols]();
            incAlloc(&allocations, cols);
        }
    }
    else{
    std::cout << "A matrix already exists. Would you like to delete it and create a new one?" << std::endl;
    }
}

void MatrixClass::newMatrix(){
    clearMatrix();
    
    do{
        rows = intInput("Please enter row count for new matrix: ", std::numeric_limits<int>::max(), 0);
        cols = intInput("Please enter column count for new matrix: ", std::numeric_limits<int>::max(), 0);
    
    
        if(rows > 0 && cols > 0){
            createMatrix(rows, cols);
        }
        else{
            std::cout << "Invalid row or col count, please enter a positive integer" << std::endl;
        }
    } while(rows <= 0 || cols <= 0);
}

//print a single value, for testing
void MatrixClass::printValue(int row, int col){
    //check bounds, then print data or error
    if(row >= 0 && row < rows && col >= 0 && col < cols){
    std::cout << grid[row][col] << std::endl;
    }
    else{
        std::cout << "Invalid Input" << std::endl;
    }
}

//multiply all values by input
void MatrixClass::multiply(int mult){
    //multiply every number in the matrix by an inputted value
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            grid[i][j] *= mult;
        }
    }
}

//ask what data setting method to use, call that method
void MatrixClass::setData(){

    //read one character and assign it to decision
    char decision = charInput("Enter m to manually enter a data point, or r to fill the matrix randomly: ");

    if(decision == 'r'){
        randomFill();
    }
    else if(decision == 'm'){
        manualSet();
    }
    else{
        std::cout << "Invalid input, please enter one of the options" << std::endl;
        setData();
    }
}

//manually set data at a certain row and column
void MatrixClass:: manualSet(){
    bool continueInput = true;

    while(continueInput == true){
        int row = 0;
        int col = 0;
        int data = 0;

        //-1 to adjust user input to index. data remains as inputted.
        row = intInput("Enter row to insert at: ", rows, 1) - 1;
        col = intInput("Enter column to insert at: ", cols, 1) - 1;
        data = intInput("Enter number to insert at target: ", std::numeric_limits<int>::max(), 0);
        grid[row][col] = data;
        char decision = charInput("Enter c to continue inserting, or anything else to quit: ");
        if(decision == 'c'){

        }
        else{
            continueInput = false;
        }
    }
}

//fill entire matrix with random values
void MatrixClass::randomFill(){
    std::random_device rd;

    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(1,10);

    for(int i = 0; i < rows; i++){
        for(int j = 0; j <cols; j++){
            grid[i][j] = dist(gen);
        }
    }
}

//print entire matrix
void MatrixClass::printMatrix(){
    if(grid == nullptr){
        std::cout << "No matrix exists" << std::endl;
        return;
    }

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            std::cout << std::left << std::setw(4) << grid[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << std:: endl;
}

void MatrixClass::clearMatrix(){
    if(grid != nullptr){
        //clear all cols from each row
        for(int i = 0; i < rows; i++){
                delete[] grid[i]; 
        }
        decAlloc(&allocations, (cols * rows));

        //clear grid of rows
        delete[] grid;
        decAlloc(&allocations, rows);

        //reset grid related variables to empty
        grid = nullptr;
        rows = 0;
        cols = 0;
    }
}

//set all prime numbers to 0
void MatrixClass::removePrime(){

    for(int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            //cover 1 and 0
            int isPrime = 1;
            if(grid[i][j] <= 1){
                isPrime = 0;
            }
            
            for(int k = 2; k <= grid[i][j]/2; k++){
                if(grid[i][j] % k == 0){
                    isPrime = 0;
                }
            }

            if(isPrime){
                grid[i][j] =  0;
            }
        }
    }
}


//these need to be static so they can be accessed even as their object is being deleted
void MatrixClass::incAlloc(int* alloc, int reps){
    for(int i = 0; i < reps; i++){
        (*alloc)++;
    }
}

void MatrixClass::decAlloc(int* alloc, int reps){
    for(int i = 0; i < reps; i++){
        (*alloc)--;
    }
}

//static because I don't need a Matrix instance, it's just a getter for the variable, and I need it to be able to be called once I have deleted all instances
int MatrixClass::getAllocs(){
    return allocations;
}