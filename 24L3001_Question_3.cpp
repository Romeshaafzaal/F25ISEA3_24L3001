#include <iostream>
#include <conio.h>
#include <ctime>
using namespace std;
const int n = 3;
void displayGrid(char** array) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << array[i][j] << "\t";
		}
		cout << endl;
	}
}
char** createGrid() {
	const int n = 3;
	char** arr = new char* [n];
	for (int i = 0; i < n; i++) {
		arr[i] = new char[n];
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			arr[i][j] = '.';
		}
	}
	return arr;
}
bool end(char** array) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (array[i][j] == '.') {
				return false;
			}
		}
	}
	return true;
}
char checkWinner(char** grid, int row, int col) {
	bool win = true;
	//check for horizontal 
	for (int i = 0; i < n; i++) {
		if (grid[row][i] != grid[row][col]) {
			win = false;
			break;
		}
	}
	if (win == true && grid[row][col] == 'X') {
		return 'x';
	}
	else if (win == true && grid[row][col] == 'O') {
		return 'o';
	}
	win = true;
	//check for vertical
	for (int i = 0; i < n; i++) {
		if (grid[i][col] != grid[row][col]) {
			win = false;
			break;
		}
	}
	if (win == true && grid[row][col] == 'X') {
		return 'x';
	}
	else if (win == true && grid[row][col] == 'O') {
		return 'o';
	}
	win = true;
	//check for diagonal 
	win = true;
	for (int i = 0; i < n; i++) {
		if (grid[i][i] != grid[row][col]) {
			win = false;
			break;
		}
	}
	if (win && grid[row][col] != '.') return tolower(grid[row][col]);

	// anti-diagonal
	win = true;
	for (int i = 0; i < n; i++) {
		if (grid[i][n - 1 - i] != grid[row][col]) {
			win = false;
			break;
		}
	}
	if (win && grid[row][col] != '.') return tolower(grid[row][col]);

	if (win == true && grid[row][col] == 'X') {
		return 'x';
	}
	else if (win == true && grid[row][col] == 'O') {
		return 'o';
	}
	return '\0';
}
void deallocateMemory(char** array) {
	for (int i = 0; i < n; i++) {
		delete[] array[i];
	}
	delete[] array;
}
void playGame(char firstTurn[30], char secondTurn[30]) {
	int counter = 0;
	char** grid = createGrid();
	displayGrid(grid);
	char winner = '\0';
	while (true) {
		if (end(grid)) {
			winner = 't';
			break;
		}
		char mark;
		char* currentPlayer;
		if (counter % 2 == 0) {
			currentPlayer = firstTurn;
			mark = 'X';
		}
		else {
			currentPlayer = secondTurn;
			mark = 'O';
		}
		cout << currentPlayer << "'s turn" << endl;
		cout << "Select the index: " << endl;
		int i, j;
		bool placed = false;
		while (!placed) {
			cin >> i >> j;
			if (cin.fail()) {
				cin.clear();
				cin.ignore(1000, '\n');
				cout << "Invalid input! Please enter two integers between 0 and 2." << endl;
				continue;
			}
			if (i < 0 || i >= n || j < 0 || j >= n) {
				cout << "Invalid indices! Please enter numbers between 0 and 2." << endl;
				continue;
			}
			if (grid[i][j] != '.') {
				cout << "Error! Spot is already filled! Enter again" << endl;
				continue;
			}
			// valid empty spot
			grid[i][j] = mark;
			placed = true;
			char check = checkWinner(grid, i, j);
			if (check == 'x' || check == 'o') {
				winner = check;
			}
		}
		if (winner == 'x' || winner == 'o') {
			break;
		}
		counter++;
		system("cls");
		displayGrid(grid);
	}
	system("cls");
	if (winner == 't') {
		cout << "It's a Tie!" << endl;
	}
	else if (winner == 'x') {
		cout << firstTurn << " Wins!" << endl;
	}
	else if (winner == 'o') {
		cout << secondTurn << " Wins!" << endl;
	}
	displayGrid(grid);
	deallocateMemory(grid);
}
int main() {
	char p1[30];
	char p2[30];
	cout << "Enter player 1's name: " << endl;
	cin.getline(p1, 30);
	cout << "Enter player 2's name: " << endl;
	cin.getline(p2, 30);
	int turn;
	cout << "Roll the dice to take turns! \nPress any key..." << endl;
	_getch();
	srand(time(0));
	turn = rand() % 3;
	system("cls");
	if (turn == 1) {
		playGame(p1, p2);
	}
	else {
		playGame(p2, p1);
	}
}
