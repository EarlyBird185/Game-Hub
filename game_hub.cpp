#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <limits>

using namespace std;

// ============================================
// FILE HANDLING - Score Management
// ============================================
const string SCORE_FILE = "game_scores.txt";

struct PlayerScore {
    string playerName;
    string gameName;
    int score;
    string date;
};

// Save score to file
void saveScore(const string& playerName, const string& gameName, int score) {
    ofstream file(SCORE_FILE.c_str(), ios::app);
    if (file.is_open()) {
        time_t now = time(0);
        string date = ctime(&now);
        date = date.substr(0, date.length() - 1); // Remove newline
        file << playerName << "|" << gameName << "|" << score << "|" << date << endl;
        file.close();
        cout << "Score saved successfully!" << endl;
    } else {
        cout << "Error: Could not save score!" << endl;
    }
}

// Display all scores from file
void displayScores() {
    ifstream file(SCORE_FILE.c_str());
    if (!file.is_open()) {
        cout << "No scores found yet. Play some games first!" << endl;
        return;
    }

    cout << "========== LEADERBOARD ==========" << endl;
    cout << "Player Name | Game | Score | Date" << endl;
    cout << "---------------------------------" << endl;

    string line;
    while (getline(file, line)) {
        size_t pos1 = line.find("|");
        size_t pos2 = line.find("|", pos1 + 1);
        size_t pos3 = line.find("|", pos2 + 1);

        if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
            string player = line.substr(0, pos1);
            string game = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string score = line.substr(pos2 + 1, pos3 - pos2 - 1);
            string date = line.substr(pos3 + 1);

            cout << player << " | " << game << " | " << score << " | " << date << endl;
        }
    }
    cout << "=================================" << endl;
    file.close();
}

// Get player name
string getPlayerName() {
    string name;
    cout << "Enter your name: ";
    getline(cin, name);
    cin.ignore();
    if (name.empty()) name = "Player";
    return name;
}

// ============================================
// GAME 1: NUMBER GUESSING GAME
// ============================================
void playNumberGuessingGame(const string& playerName) {
    cout << "========== NUMBER GUESSING GAME ==========" << endl;
    cout << "I'm thinking of a number between 1 and 100." << endl;
    cout << "Can you guess it?" << endl;

    srand(time(0));
    int secretNumber = rand() % 100 + 1;
    int guess;
    int attempts = 0;
    int maxAttempts = 7;
    int score = 0;

    cout << "You have " << maxAttempts << " attempts." << endl;

    // LOOP: Keep guessing until correct or out of attempts
    while (attempts < maxAttempts) {
        cout << "Attempt " << (attempts + 1) << "/" << maxAttempts << endl;
        cout << "Enter your guess (1-100): ";

        // Input validation
        while (!(cin >> guess)) {
            cout << "Invalid input! Please enter a number: ";
            cin.clear();
           cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }

        attempts++;

        // CONDITIONALS: Check the guess
        if (guess < 1 || guess > 100) {
            cout << "Please enter a number between 1 and 100!" << endl;
            attempts--; // Don't count invalid attempts
        } else if (guess < secretNumber) {
            cout << "Too low! Try a higher number." << endl;
        } else if (guess > secretNumber) {
            cout << "Too high! Try a lower number." << endl;
        } else {
            cout << "🎉 CONGRATULATIONS! You guessed it in " << attempts << " attempts!" << endl;
            // Calculate score based on attempts used
            score = (maxAttempts - attempts + 1) * 10;
            cout << "Your score: " << score << " points!" << endl;
            saveScore(playerName, "Number Guessing", score);
            return;
        }
    }

    // If loop ends without correct guess
    cout << "Game Over! The number was: " << secretNumber << endl;
    cout << "Better luck next time!" << endl;
    saveScore(playerName, "Number Guessing", 0);
}

// ============================================
// GAME 2: TIC TAC TOE
// ============================================

// Function to display the board
void displayBoard(const char board[3][3]) {
    cout << "0   1   2" << endl;
    cout << "   +---+---+---+" << endl;
    for (int i = 0; i < 3; i++) {
        cout << " " << i << " | ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }
        cout << endl;
        cout << "   +---+---+---+" << endl;
    }
    cout << endl;
}

// Check if current player wins
bool checkWin(const char board[3][3], char player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
    }
    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player)
            return true;
    }
    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

// Check if board is full (draw)
bool isBoardFull(const char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ')
                return false;
        }
    }
    return true;
}

// AI move for single player
void aiMove(char board[3][3]) {
    // Try to win
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                if (checkWin(board, 'O')) return;
                board[i][j] = ' ';
            }
        }
    }

    // Block player from winning
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                if (checkWin(board, 'X')) {
                    board[i][j] = 'O';
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }

    // Take center if available
    if (board[1][1] == ' ') {
        board[1][1] = 'O';
        return;
    }

    // Take a corner
    int corners[4][2] = {{0,0}, {0,2}, {2,0}, {2,2}};
    for (int k = 0; k < 4; k++) {
        if (board[corners[k][0]][corners[k][1]] == ' ') {
            board[corners[k][0]][corners[k][1]] = 'O';
            return;
        }
    }

    // Take any available space
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                return;
            }
        }
    }
}

void playTicTacToe(const string& playerName) {
    cout << "========== TIC TAC TOE ==========" << endl;
    cout << "1. Single Player (vs AI)" << endl;
    cout << "2. Two Players" << endl;
    cout << "Choose mode (1-2): ";

    int mode;
    cin >> mode;
    bool singlePlayer = (mode == 1);

    char board[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    char currentPlayer = 'X';
    int moves = 0;
    int score = 0;

    // LOOP: Game continues until win or draw
    while (true) {
        displayBoard(board);

        if (singlePlayer && currentPlayer == 'O') {
            cout << "AI is thinking..." << endl;
            aiMove(board);
            moves++;

            if (checkWin(board, 'O')) {
                displayBoard(board);
                cout << "AI wins! Better luck next time!" << endl;
                saveScore(playerName, "Tic Tac Toe", 0);
                return;
            }
        } else {
            int row, col;
            cout << "Player " << currentPlayer << ", enter row (0-2): ";
            cin >> row;
            cout << "Enter column (0-2): ";
            cin >> col;

            // CONDITIONALS: Validate move
            if (row < 0 || row > 2 || col < 0 || col > 2) {
                cout << "Invalid position! Try again." << endl;
                continue;
            }
            if (board[row][col] != ' ') {
                cout << "Position already taken! Try again." << endl;
                continue;
            }

            board[row][col] = currentPlayer;
            moves++;

            if (checkWin(board, currentPlayer)) {
                displayBoard(board);
                if (singlePlayer && currentPlayer == 'X') {
                    cout << "You win! Amazing!" << endl;
                    score = 50;
                } else {
                    cout << "Player " << currentPlayer << " wins!" << endl;
                    score = 50;
                }
                saveScore(playerName, "Tic Tac Toe", score);
                return;
            }
        }

        // Check for draw
        if (isBoardFull(board)) {
            displayBoard(board);
            cout << "It's a draw!" << endl;
            saveScore(playerName, "Tic Tac Toe", 10);
            return;
        }

        // Switch player
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

// ============================================
// GAME 3: HANGMAN
// ============================================

// Word list for hangman
vector<string> getWordList() {
    return {
        "PROGRAMMING", "COMPUTER", "ALGORITHM", "VARIABLE", "FUNCTION",
        "CONDITIONAL", "LOOP", "ARRAY", "POINTER", "CLASS",
        "OBJECT", "INHERITANCE", "POLYMORPHISM", "ENCAPSULATION", "ABSTRACTION",
        "COMPILER", "DEBUGGER", "SYNTAX", "SEMANTIC", "RECURSION",
        "ITERATION", "DATABASE", "NETWORK", "SECURITY", "ENCRYPTION",
        "PYTHON", "JAVA", "JAVASCRIPT", "TYPESCRIPT", "ASSEMBLY",
        "KERNEL", "MEMORY", "PROCESSOR", "GRAPHICS", "INTERFACE",
        "FRAMEWORK", "LIBRARY", "REPOSITORY", "VERSION", "CONTROL"};
}

// Display hangman figure based on wrong attempts
void displayHangman(int wrongAttempts) {
    string stages[] = {
        "  +---+\n      |\n      |\n      |\n      |\n=========",
        "  +---+\n  O   |\n      |\n      |\n      |\n=========",
        "  +---+\n  O   |\n  |   |\n      |\n      |\n=========",
        "  +---+\n  O   |\n /|   |\n      |\n      |\n=========",
        "  +---+\n  O   |\n /|\  |\n      |\n      |\n=========",
        "  +---+\n  O   |\n /|\  |\n /    |\n      |\n=========",
        "  +---+\n  O   |\n /|\  |\n / \  |\n      |\n========="
    };

    if (wrongAttempts < 7) {
        cout << stages[wrongAttempts] << endl;
    }
}

// Display current word state with guessed letters
void displayWord(const string& word, const vector<bool>& guessed) {
    cout << "Word: ";
    for (size_t i = 0; i < word.length(); i++) {
        if (guessed[i]) {
            cout << word[i] << " ";
        } else {
            cout << "_ ";
        }
    }
    cout << endl;
}

void playHangman(const string& playerName) {
    cout << "========== HANGMAN ==========" << endl;
    cout << "Guess the programming-related word!" << endl;

    vector<string> words = getWordList();
    srand(time(0));
    string word = words[rand() % words.size()];

    vector<bool> guessed(word.length(), false);
    vector<char> wrongGuesses;
    int maxWrong = 6;
    int wrongAttempts = 0;
    int score = 0;

    // LOOP: Keep guessing until win or hangman complete
    while (wrongAttempts < maxWrong) {
        displayHangman(wrongAttempts);
        displayWord(word, guessed);

        // Show wrong guesses
        if (!wrongGuesses.empty()) {
            cout << "Wrong guesses: ";
            for (char c : wrongGuesses) {
                cout << c << " ";
            }
            cout << endl;
        }

        cout << "Attempts remaining: " << (maxWrong - wrongAttempts) << endl;
        cout << "Enter a letter: ";

        char guess;
        cin >> guess;
        guess = toupper(guess);

        // Validate input
        if (!isalpha(guess)) {
            cout << "Please enter a valid letter!" << endl;
            continue;
        }

        // Check if already guessed
        bool alreadyGuessed = false;
        for (char c : wrongGuesses) {
            if (c == guess) alreadyGuessed = true;
        }
        for (size_t i = 0; i < word.length(); i++) {
            if (guessed[i] && word[i] == guess) alreadyGuessed = true;
        }

        if (alreadyGuessed) {
            cout << "You already guessed that letter!" << endl;
            continue;
        }

        // Check if guess is in word
        bool found = false;
        for (size_t i = 0; i < word.length(); i++) {
            if (word[i] == guess) {
                guessed[i] = true;
                found = true;
            }
        }

        // CONDITIONALS: Handle correct/incorrect guess
        if (found) {
            cout << "✓ Correct!" << endl;

            // Check if word is complete
            bool allGuessed = true;
            for (bool g : guessed) {
                if (!g) allGuessed = false;
            }

            if (allGuessed) {
                displayWord(word, guessed);
                cout << "🎉 CONGRATULATIONS! You guessed the word: " << word << endl;
                score = (maxWrong - wrongAttempts) * 10 + word.length() * 5;
                cout << "Your score: " << score << " points!" << endl;
                saveScore(playerName, "Hangman", score);
                return;
            }
        } else {
            wrongGuesses.push_back(guess);
            wrongAttempts++;
            cout << "✗ Wrong guess!" << endl;
        }
    }

    // Game over - hangman complete
    displayHangman(wrongAttempts);
    cout << "========>GAME OVER!<==========\n\n The word was: " << word << endl;
    cout << "Better luck next time!" << endl;
    saveScore(playerName, "Hangman", 0);
}

// ============================================
// MAIN MENU
// ============================================
void displayMenu() {
    cout << "\n\n\n" << endl;
    cout << "<----------------------------------------------GAME HUB------------------------------------->              ║" << endl;
    cout << "\n\n\n" << endl;
    cout << "=======================================================" << endl;
    cout << "== \t 1. Number Guessing Game                        ==" << endl;
    cout << "==\t  2. Tic Tac Toe                                 ==" << endl;
    cout << "==\t  3. Hangman                                     ==" << endl;
    cout << "==\t  4. View Leaderboard                            ==" << endl;
    cout << "==\t  5. Exit                                        ==" << endl;
    cout << "======================================================�" << endl;
    cout << "Enter your choice (1-5): ";
}

int main() {
    cout << "Welcome to the Game Hub!" << endl;
    string playerName = getPlayerName();
    cout << "Hello, " << playerName << "! Let's play!" << endl;

    int choice;
    bool running = true;

    // MAIN LOOP: Keep showing menu until exit
    while (running) {
        displayMenu();

        // Input validation
        while (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number (1-5): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }

        // CONDITIONALS: Route to selected game
        switch (choice) {
            case 1:
                playNumberGuessingGame(playerName);
                break;
            case 2:
                playTicTacToe(playerName);
                break;
            case 3:
                playHangman(playerName);
                break;
            case 4:
                displayScores();
                break;
            case 5:
                cout << "Thanks for playing, " << playerName << "! Goodbye!" << endl;
                running = false;
                break;
            default:
                cout << "Invalid choice! Please select 1-5." << endl;
        }
    }

    return 0;
}
