#include<iostream>
#include<limits>

//get input, making sure to check for input type and bounds
int intInput(const char* message, int limit, bool check){
    int choice;
    //for bounds checking
    int max = limit;
    std::cout << message;
    while(true){
        if(!(std::cin >> choice)){
            //if the cin fails, it will enter a fail state, leading to this
            std::cout << "Invalid input, please enter a valid number: ";

            //clear cin fail state, allowing it to be used again
            std::cin.clear();
            
            //ignore dumps input stream, parameters are how many characters to dump, and what to stop at
            //we read basically as long as we can (numeric_limits max())
            //the <> after numeric limits provides the type, std::streamsize is the type for stream character counting
            //hit \n, dump that, and stop
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        //assume 1 based indexing for user input, check with 0-based, return 1-based and adjust in manualSet, so non-row/col input is preserved
        //also check if we need to check the bounds (data can be negative)
        else if((choice - 1 >= max || choice < 1) && check == 1){
            std::cout << "Number out of bounds, please enter a valid number: ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else{
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
    }   
}

//same as int input but for char, and without bounds checking
char charInput(const char* message){
    char choice;
    std::cout << message;
    while(true){
        if(!(std::cin >> choice)){
            std::cout << "Invalid input, please enter one of the given options: ";

            std::cin.clear();

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else{
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
    }   
}