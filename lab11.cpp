//Lab 11- even more cpp

/* task 1- read values from file to class matrix
define a matrix class- contains single integer N- represents size of matrix
followed by data for 2 NxN matrix
- use private and public member

- read file
- store matrix data
-display matrices in properly aligned format
- have to use a custom matrix 

source- claude for function helps

*/

#include <iostream> //for input output
#include <fstream>
#include <iomanip> //for setw()
using namespace std;

class Matrix{
    private:
        int** data; //pointer to other pointers which is going to then store matrix value
        int size; //this is going to store the N
    public: //for matrix object like matrix m(4)
        Matrix(int n){
            size = n;
            data = new int*[size]; //im going to save it to size but create array of the pointers
            for (int i = 0; i < size; i++){ //for each row create array of integers
                data[i] = new int[size]; //then if size is like 4 each row then gets 4 integers
            }
        }
    
        // Copy constructor 
        Matrix(const Matrix& other) {
            size = other.size;
            data = new int*[size];
            for (int i = 0; i < size; i++) {
                data[i] = new int[size];
                for (int j = 0; j < size; j++) {
                    data[i][j] = other.data[i][j];
                }
            }
        }

        ~Matrix() { //delete rows when memory is allocated 
            for (int i = 0; i < size; i++) {
                delete[] data[i];
            }
            delete[] data;
        }

        void readFromFile(ifstream& file){
            for (int i = 0; i < size; i++){
                for (int j = 0; j < size; j++){
                    file >> data[i][j]; //to read one number at a time to matrix
                }
            }
        }

        void display() const {
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++) {
                    cout << setw(4) << data[i][j] << " ";
                }
                cout << endl;
            }
        }

        // Overload the + operator
        Matrix operator+(const Matrix& other) const {
            Matrix result(size);
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++) {
                    result.data[i][j] = this->data[i][j] + other.data[i][j];
                }
            }
            return result;
        }

        // Overload the * operator
        Matrix operator*(const Matrix& other) const {
            Matrix result(size);
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++) {
                    result.data[i][j] = 0;  // Initialize to 0
                    for (int k = 0; k < size; k++) {
                        result.data[i][j] += this->data[i][k] * other.data[k][j];
                    }
                }
            }
            return result;
        }

        // Sum of main and secondary diagonals
        int sumOfDiagonals() const {
            int sum = 0;
            
            // Main diagonal (i == j)
            for (int i = 0; i < size; i++) {
                sum += data[i][i];
            }
            
            // Secondary diagonal (i + j == size - 1)
            for (int i = 0; i < size; i++) {
                sum += data[i][size - 1 - i];
            }
            
            return sum;
        }

        // Swap two rows 
        Matrix swapRows(int row1 = 0, int row2 = 1) const {
            Matrix result = *this;  // Create a copy of the current matrix
            
            // Check if indices are valid
            if (row1 >= 0 && row1 < size && row2 >= 0 && row2 < size) {
                // Swap the rows
                for (int j = 0; j < size; j++) {
                    int temp = result.data[row1][j];
                    result.data[row1][j] = result.data[row2][j];
                    result.data[row2][j] = temp;
                }
            }
            
            return result;
        }

        // Swap two columns 
        Matrix swapColumns(int col1 = 0, int col2 = 1) const {
            Matrix result = *this;  // Create a copy
            
            // Check if indices are valid
            if (col1 >= 0 && col1 < size && col2 >= 0 && col2 < size) {
                // Swap the columns
                for (int i = 0; i < size; i++) {
                    int temp = result.data[i][col1];
                    result.data[i][col1] = result.data[i][col2];
                    result.data[i][col2] = temp;
                }
            }
            
            return result;
        }

        // Update an element at specified position
        void updateElement(int row = 0, int col = 0, int value = 100) {
            // Check if indices are valid
            if (row >= 0 && row < size && col >= 0 && col < size) {
                data[row][col] = value;
            }
        }
};

int main(){
    ifstream file("sample_input.txt"); //take the file which has test case

    if(!file){ //if its not the correct file
        cout << "Error with the file" << endl; //print this out
        return 1; //for errors
    }
    
    int n;
    file >> n; //reads the first size

    Matrix matrix1(n);
    Matrix matrix2(n);
    
    matrix1.readFromFile(file);
    matrix2.readFromFile(file);
    
    cout << "Matrix 1:" << endl;
    matrix1.display();
    cout << endl;
    
    cout << "Matrix 2:" << endl;
    matrix2.display();
    cout << endl;

    Matrix sum = matrix1 + matrix2;
    
    cout << "Sum of Matrix 1 and Matrix 2:" << endl;
    sum.display();
    cout << endl;

    // Multiply the two matrices (Task 3)
    Matrix product = matrix1 * matrix2;
    
    cout << "Product of Matrix 1 and Matrix 2:" << endl;
    product.display();
    cout << endl;

    cout << "Sum of diagonals of Matrix 1: " << matrix1.sumOfDiagonals() << endl;
    cout << endl;

    // Swap rows (Task 5) 
    int row1, row2;
    cout << "Enter two row indices to swap (e.g., 0 1): ";
    cin >> row1 >> row2;
    
    Matrix swappedRows = matrix1.swapRows(row1, row2);
    cout << "Matrix 1 after swapping rows " << row1 << " and " << row2 << ":" << endl;
    swappedRows.display();
    cout << endl;
    
    // Swap columns (Task 6) 
    int col1, col2;
    cout << "Enter two column indices to swap (e.g., 0 1): ";
    cin >> col1 >> col2;
    
    Matrix swappedCols = matrix1.swapColumns(col1, col2);
    cout << "Matrix 1 after swapping columns " << col1 << " and " << col2 << ":" << endl;
    swappedCols.display();
    cout << endl;
    
    // Update element (Task 7) 
    int updateRow, updateCol, newValue;
    cout << "Enter row, column, and new value to update (e.g., 0 0 100): ";
    cin >> updateRow >> updateCol >> newValue;
    
    Matrix matrix1Copy = matrix1;
    matrix1Copy.updateElement(updateRow, updateCol, newValue);
    cout << "Matrix 1 after updating element at [" << updateRow << "][" << updateCol << "] to " << newValue << ":" << endl;
    matrix1Copy.display();
    cout << endl;

    file.close();
    return 0; 
}