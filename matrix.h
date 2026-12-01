#pragma once
class MatrixClass{
    private:
        int** grid = nullptr;
        int rows;
        int cols;
        static int allocations;
    public:
        MatrixClass();
        MatrixClass(const MatrixClass &orig);
        ~MatrixClass();
        MatrixClass& operator=(const MatrixClass& orig);
        void createMatrix(int rowNum, int colNum);
        void newMatrix();
        void printValue(int row, int col);
        void multiply(int mult);
        void setData();
        void manualSet();
        void randomFill();
        void printMatrix();
        void clearMatrix();
        void removePrime();
        static void incAlloc(int* alloc, int reps);
        static void decAlloc(int* alloc, int reps);
        static int getAllocs();
};