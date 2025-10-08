#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>
using namespace std;

const int maxWords = 32;
const int maxTries = 7;
const string wordFile = "words.txt";

string words[maxWords];

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

char convertToLower(char input) {
    if (input >= 'A' && input <= 'Z')
        return input + 32;
    return input;
}

bool isValidAlphabet(char ch) {
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
        return true;
    }
    return false;
}

int check(char guess, const string& actual_word, string& hide) {
    int correct = 0;
    guess = convertToLower(guess);
    for (int i = 0; i < (int)actual_word.length(); i++) {
        if (guess == convertToLower(actual_word[i]) && hide[i] != actual_word[i]) {
            hide[i] = actual_word[i];
            correct++;
        }
    }
    return correct;
}

void loadFile(const string& filename, string data[], int maxCount, int& loaded) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Unable to open file " << filename << endl;
        exit(1);
    }
    loaded = 0;
    string line;
    while (getline(file, line) && loaded < maxCount) {
        if (!line.empty() && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);
        if (line.empty()) continue;
        data[loaded++] = line;
    }
    file.close();
}

void playGame(const string words[], int wordCount) {
    int index = rand() % wordCount;
    string word = words[index];
    string hide(word.length(), '_');
    for (int i = 0; i < (int)word.length(); i++) {
        if (word[i] == ' ')
            hide[i] = ' ';
    }

    int tries = maxTries;
    char guess;
    string message = "Let's begin!";

    while (tries > 0) {
        clearScreen();
        cout << "Lives left: " << tries << endl;
        cout << "Word: " << hide << endl;
        cout << message << endl;
        cout << "Enter your guess: ";
        cin >> guess;

        if (!isValidAlphabet(guess)) {
            message = "Invalid input. Enter a letter.";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        int found = check(guess, word, hide);

        if (found == 0) {
            tries--;
            message = "Incorrect guess! Try again!";
        }
        else {
            message = "Good guess!";
        }

        if (hide == word) {
            clearScreen();
            cout << "Congratulations! You guessed the word correctly!" << endl;
            cout << "The word was: " << word << endl;
            return;
        }
    }

    clearScreen();
    cout << "You lost! No lives remaining!" << endl;
    cout << "The word was: " << word << endl;
    cout << "Better luck next time!" << endl;
}

int main() {
    srand(time(0));
    cout << "Welcome to Hangman!" << endl;
    cout << "Guess the word before you run out of lives!" << endl;

    int loadedWords = 0;
    loadFile(wordFile, words, maxWords, loadedWords);

    if (loadedWords == 0) {
        cout << "No words loaded. Exiting." << endl;
        return 1;
    }

    playGame(words, loadedWords);
    return 0;
}
