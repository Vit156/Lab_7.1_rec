#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

void AllocateRowsRec(int** Z, const int rowCount, const int colCount, int i = 0);
void CreateRec(int** Z, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void PrintRec(int** Z, const int rowCount, const int colCount, int i = 0, int j = 0);
void DeleteMatrixRec(int** Z, const int rowCount, int i = 0);
void SwapColsRec(int** Z, int col1, int col2, const int rowCount, int i = 0);
void SortRec(int** Z, const int rowCount, const int colCount, int i = 0, int j = 0);
void CalcRec(int** Z, const int rowCount, const int colCount, int& count, int& sum, int i = 0, int j = 0);

int main() {

	srand((unsigned)time(NULL));

	const int rowCount = 9;
	const int colCount = 7;
	const int Low = 4;
	const int High = 45;

	int** Z = new int* [rowCount];
	
	AllocateRowsRec(Z, rowCount, colCount);

	CreateRec(Z, rowCount, colCount, Low, High);

	cout << "Matrix Z (9x7):" << endl;
	PrintRec(Z, rowCount, colCount);

	SortRec(Z, rowCount, colCount);
	cout << "Sorted matrix Z (key: <- -> <-):" << endl;
	PrintRec(Z, rowCount, colCount);

	int count = 0;
	int sum = 0;

	CalcRec(Z, rowCount, colCount, count, sum);

	cout << "Number of elements satisfying the criteria : " << count << endl << endl;
	cout << "Sum of elements by criteria : " << sum << endl << endl;
	cout << "Modified matrix :" << endl;
	PrintRec(Z, rowCount, colCount);

	DeleteMatrixRec(Z, rowCount);

	return 0;
}

void AllocateRowsRec(int** Z, const int rowCount, const int colCount, int i) {
	if (i >= rowCount) {
		return;
	}
	Z[i] = new int[colCount];

	AllocateRowsRec(Z, rowCount, colCount, i + 1);
}

void CreateRec(int** Z, const int rowCount, const int colCount, const int Low, const int High, int i, int j) {
	
	if (i >= rowCount) {
		return;
	}
		
	if (j < colCount) {
		Z[i][j] = Low + rand() % (High - Low + 1);

		CreateRec(Z, rowCount, colCount, Low, High, i, j + 1);
	}
	else {
		CreateRec(Z, rowCount, colCount, Low, High, i + 1, 0);
	}
}

void PrintRec(int** Z, const int rowCount, const int colCount, int i, int j) {

	if (i == 0 && j == 0) {
		cout << endl;
	}

	if (i >= rowCount) {
		cout << endl;
		return;
	}
	if (j < colCount) {
		cout << setw(4) << Z[i][j];
		PrintRec(Z, rowCount, colCount, i, j + 1);
	}
	else {
		cout << endl;
		PrintRec(Z, rowCount, colCount, i + 1, 0);
	}
}

void DeleteMatrixRec(int** Z, const int rowCount, int i) {
	if (i >= rowCount) {

		delete[] Z;
		return;
	}

	delete[] Z[i];
	DeleteMatrixRec(Z, rowCount, i + 1);
}

void SwapColsRec(int** Z, int col1, int col2, const int rowCount, int i) {

	if (i >= rowCount) {
		return;
	}

	int temp = Z[i][col1];
	Z[i][col1] = Z[i][col2];
	Z[i] [col2] = temp;

	SwapColsRec(Z, col1, col2, rowCount, i + 1);	
}

void SortRec(int** Z, const int rowCount, const int colCount, int i, int j) {
	if (i >= colCount - 1)
		return;
	if (j >= colCount - i - 1) {
		SortRec(Z, rowCount, colCount, i + 1, 0);
		return;
	}

	bool swap = false;

	if (Z[0][j] < Z[0][j + 1]) {

		swap = true;
	}
	else if (Z[0][j] == Z[0][j + 1]) {

		if (Z[1][j] > Z[1][j + 1]) {

			swap = true;
		}
		else if (Z[1][j] == Z[1][j + 1]) {

			if (Z[2][j] < Z[2][j + 1]){
				
				swap = true;
			}
		}
	}
	if (swap) {
		SwapColsRec(Z, j, j + 1, rowCount);
	}

    SortRec(Z, rowCount, colCount, i, j + 1);
}

void CalcRec(int** Z, const int rowCount, const int colCount, int& count, int& sum, int i, int j) {

	if (i >= rowCount)
		return;

	if (j < colCount){
		
		if ((Z[i][j] % 2 == 0) && (i % 2 == 0) && (j % 2 == 0)){
		
			sum += Z[i][j];
			count++;
			Z[i][j] = 0;
		}
		CalcRec(Z, rowCount, colCount, count, sum, i, j + 1);
	}
	else{
		
		CalcRec(Z, rowCount, colCount, count, sum, i + 1, 0);
	}
}


