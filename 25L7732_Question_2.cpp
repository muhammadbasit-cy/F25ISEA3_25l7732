#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <set>


const int MAX_MISTAKES = 7;
const std::string WORD_FILE = "wordslist.txt";
bool loadWordsFromFile(const std::string& filename, std::vector<std::string>& wordList) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ERROR: Could not open the word file: " << filename << std::endl;
        std::cerr << "Please ensure '" << filename << "' is in the same directory as the program." << std::endl;
        return false;
    }

    std::string word;
    while (std::getline(file, word)) {

        std::string cleaned_word;
        for (char c : word) {
            if (std::isalpha(c)) {
                cleaned_word += std::toupper(c);
            }
        }
        if (!cleaned_word.empty()) {
            wordList.push_back(cleaned_word);
        }
    }

    if (wordList.empty()) {
        std::cerr << "ERROR: The word file is empty or contains no valid words." << std::endl;
        return false;
    }

    file.close();
    return true;
}

std::string chooseRandomWord(const std::vector<std::string>& wordList) {
    if (wordList.empty()) {
        return "";
    }
    int randomIndex = std::rand() % wordList.size();
    return wordList[randomIndex];
}

std::string getDisplayStatus(const std::string& secretWord, const std::set<char>& guessedLetters) {
    std::string display = "";
    for (char letter : secretWord) {
        if (guessedLetters.count(letter)) {
            display += letter;
        } else {
            display += "_";
        }
        display += " ";
    }
    return display;
}

void runGame(const std::string& secretWord) {
    int mistakesRemaining = MAX_MISTAKES;
    std::set<char> guessedLetters;
    std::set<char> wrongGuesses;
    bool wordGuessed = false;

    std::cout << "\n--- Hangman Game Started ---" << std::endl;
    std::cout << "The word has " << secretWord.length() << " letters." << std::endl;

    while (mistakesRemaining > 0 && !wordGuessed) {
        std::string display = getDisplayStatus(secretWord, guessedLetters);
        std::cout << "\nWord: " << display << std::endl;
        std::cout << "Mistakes remaining: " << mistakesRemaining << "/" << MAX_MISTAKES << std::endl;
        std::cout << "Wrong guesses: [";
        for (char c : wrongGuesses) {
            std::cout << c << " ";
        }
        std::cout << "]" << std::endl;

        std::string input;
        std::cout << "Guess a letter or the whole word: ";
        std::getline(std::cin >> std::ws, input); 

        std::transform(input.begin(), input.end(), input.begin(), ::toupper);

        if (input.empty()) {
            std::cout << "Invalid input. Please guess a letter or the word." << std::endl;
            continue;
        }

        if (input.length() > 1) {
            if (input == secretWord) {
                wordGuessed = true;
                break;
            } else {
                std::cout << "Incorrect word guess! You lose 1 mistake." << std::endl;
                mistakesRemaining--;
                continue;
            }
        }

        char guess = input[0];

        if (!std::isalpha(guess)) {
            std::cout << "Invalid input. Please enter only a letter." << std::endl;
            continue;
        }

        if (guessedLetters.count(guess) || wrongGuesses.count(guess)) {
            std::cout << "You already guessed the letter '" << guess << "'. Try a new one." << std::endl;
            continue;
        }

        if (secretWord.find(guess) != std::string::npos) {

            std::cout << "Correct guess! '" << guess << "' is in the word." << std::endl;
            guessedLetters.insert(guess);

            bool allRevealed = true;
            for (char letter : secretWord) {
                if (guessedLetters.find(letter) == guessedLetters.end()) {
                    allRevealed = false;
                    break;
                }
            }
            if (allRevealed) {
                wordGuessed = true;
            }

        } else {
            std::cout << "Wrong guess! '" << guess << "' is not in the word." << std::endl;
            wrongGuesses.insert(guess);
            mistakesRemaining--;
        }
    }

    std::cout << "\n=======================================================" << std::endl;
    if (wordGuessed) {
        std::cout << "CONGRATULATIONS! YOU SAVED THE HANGMAN!" << std::endl;
        std::cout << "The word was: " << secretWord << std::endl;
    } else {
        std::cout << "GAME OVER! YOU RAN OUT OF MISTAKES." << std::endl;
        std::cout << "The secret word was: " << secretWord << std::endl;
    }
    std::cout << "=======================================================" << std::endl;
}


int main() {

    std::srand(static_cast<unsigned int>(std::time(0)));

    std::vector<std::string> wordList;

    if (!loadWordsFromFile(WORD_FILE, wordList)) {
        return 1;
    }

    char playAgain = 'Y';
    while (playAgain == 'Y') {
        std::string secretWord = chooseRandomWord(wordList);

        if (secretWord.empty()) {
            std::cerr << "Error: Could not select a secret word." << std::endl;
            break;
        }

        runGame(secretWord);
   
        std::cout << "\nDo you want to play another round? (Y/N): ";
        std::string input;
        std::getline(std::cin >> std::ws, input);
        if (!input.empty()) {
            playAgain = std::toupper(input[0]);
        } else {
            playAgain = 'N';
        }
    }

    std::cout << "\nThanks for playing Hangman!" << std::endl;
    return 0;
}
