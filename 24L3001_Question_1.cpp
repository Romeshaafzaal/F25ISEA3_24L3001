#include <iostream>
#include <string>
#include <conio.h>
using namespace std;
void convertToLowerCase(string& str) {
	for (int i = 0; i < str.length(); i++) {
		if (str[i] >= 65 && str[i] < 97) {
			str[i] += 32;
		}
	}
}
bool checkPalindrome(string& s) {
	convertToLowerCase(s);
	int start = 0;
	int end = s.length() - 1;
	while (start < end) {
		if (s[start] != s[end]) {
			return false;
		}
		start++;
		end--;
	}
	return true;
}

int main() { 
	while (true) {
		cout << "Enter a string to check if it is a palindrome (press ESC to terminate): " << endl;
		 
		char temp = _getch(); 
		if (temp == 27) {
			cout << "Program terminated!" << endl;
			break;
			 
		}
		string word; 
		cout << temp;
		getline(cin, word);
		word = temp + word;
		if (checkPalindrome(word)) {
			cout << "Palindrome" << endl;

		}
		else {
			cout << "Not Palindrome" << endl;
		}
	}
}