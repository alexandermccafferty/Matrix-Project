#include <iostream>
#include "matrix.h"
#include "input.h"
#include<limits>

//references!
void changeNum(int& num){
    num++;
}

void changeWPointer(int* num){
    (*num)++;
}

void print(const char* message){
    std::cout << message << std::endl;
}

//pass a pointer to the array pointer, since we aim to modify the pointer
//also a pointer to size so we can update that as well
MatrixClass* addMatrix(int* size, MatrixClass** arrPtr){
    //create temporary matrix pointer of current size + 1 to make room for new matrix
    MatrixClass* tempArr = new MatrixClass[(*size) + 1];

    //if size is 0, create the first one
    if((*size) == 0){
        tempArr[0] = MatrixClass();
        tempArr[0].newMatrix();
        (*size)++;
        *arrPtr = tempArr;
        std::cout << "New matrix created: Matrix " << *size << std::endl;
        return tempArr;
    }
    //else, copy all matrices from the original to the temp
    else{
        for(int i = 0; i < *size; i++){
            tempArr[i] = (*arrPtr)[i];
        }

        //create the new matrix on the last index
        tempArr[*size] = MatrixClass();
        tempArr[*size].newMatrix();

        //delete the array being stored at arrPtr's pointer
        delete[] *arrPtr;

        //set arrPtr pointer value to the tempArr pointer
        *arrPtr = tempArr;

        //update size
        (*size)++;

        std::cout << "New matrix created: Matrix " << *size;
        //return the new pointer back to the matrixHolder
        return *arrPtr;
    }
}

int main(){
    //holds all active matrices
    MatrixClass* matrixHolder = nullptr;
    int holderSize = 0;

    bool running = true;

    //decide whether or not we have an acceptable initial input
    bool start = false;
    while(start == false){
    char decision = charInput("Matrix manipulation program: enter n to create a new matrix, or e to exit: ");
    if(decision == 'n'){
        addMatrix(&holderSize, &matrixHolder);
        start = true;
    }
    else if(decision == 'e'){
        running = false;
        start = true;
    }
    else{
        print("Invalid Input, please enter either n to create a starting matrix or e to exit: ");
    }
    }

    //main loop
    while(running){
        char decision = charInput("Enter any of these commands to continue:\nn: create new matrix\nc: copy a matrix\nd: delete a matrix\no: overwrite an existing matrix\nf: fill a matrix\ns: scan for and all prime numbers from a matrix and set them to 0\nm: multiply all numbers in a matrix\np:print from a matrix\ne: exit\nCommand: ");
        switch (decision)
        {
        case 'n':
        {
            matrixHolder = addMatrix(&holderSize, &matrixHolder);
            break;
        }
        case 'c':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            int matrix = intInput("Enter number of matrix to be copied: ", holderSize, 1);
            //create temporary matrix pointer of current size + 1 to make room for new matrix
            MatrixClass* tempArr = new MatrixClass[holderSize + 1];

            //copy all current matrixes
            for(int i = 0; i < holderSize; i++){
                tempArr[i] = matrixHolder[i];
            }

            //copy the target matrix to the last index
            tempArr[holderSize] = matrixHolder[matrix - 1];

            //delete the array being stored at arrPtr's pointer
            delete[] matrixHolder;

            //set arrPtr pointer value to the tempArr pointer
            matrixHolder = tempArr;

            //update size
            holderSize++;

            std::cout << "Matrix " << matrix << " copied as Matrix " << holderSize << std::endl;
            break;
        }
        case 'd':
        {
            
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            if(holderSize == 1){
                delete[] matrixHolder;
                matrixHolder = nullptr;
                holderSize = 0;
                break;
            }

            int matrix = intInput("Enter number of matrix to be deleted: ", holderSize, 1);
            MatrixClass* tempArr = new MatrixClass[holderSize - 1];
            int copied = 0;



            //copy matrices
            //fix this
            for(int i = 0; i < holderSize; i++){
                //skip delete target
                if(i == matrix - 1){
                    continue;
                }
                else{
                    tempArr[copied] = matrixHolder[i];
                    copied++;
                }
            }

            //update array with delete target uncopied
            delete[] matrixHolder;
            matrixHolder = tempArr;

            holderSize--;

            break;
        }
        case 'o':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            int matrix = intInput("Enter number of matrix to be overwritten: ", holderSize, 1);

            matrixHolder[matrix - 1].newMatrix();

            break;
        }
        case 'f':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            int matrix = intInput("Enter number of matrix to be filled: ", holderSize, 1);
            
            matrixHolder[matrix - 1].setData();

            break;
        }
        case 's':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }
            int matrix = intInput("Enter number of matrix to scan: ", holderSize, 1);

            matrixHolder[matrix - 1].removePrime();

            break;
        }
        case 'm':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            int matrix = intInput("Enter number of matrix to multiply: ", holderSize, 1);

            //entering limit parameter doesn't technically matter here since it's not getting checked anyway (that's what the 0 is for), but like it just feels more correct to enter max
            int mult = intInput("Multiply by how much? ", std::numeric_limits<int>::max(), 0);
            
            matrixHolder[matrix - 1].multiply(mult);

            break;
        }
        case 'p':
        {
            if(holderSize == 0){
                print("No matrices available");
                break;
            }

            int matrix = intInput("Enter number of matrix to print: ", holderSize, 1);

            matrixHolder[matrix - 1].printMatrix();

            break;
        }
        case 'e':
        {
        running = false;

        break;
        }
        default:
        {

            print("Invalid Input");

            break;
        }
        }
    }
    delete[] matrixHolder;
    std::cout << MatrixClass::getAllocs() << " allocations remaining";
}