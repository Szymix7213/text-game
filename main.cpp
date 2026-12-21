#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

enum class Difficulty {
    Easy = 1,
    Medium = 2,
    Hard = 3
};

struct DifficultyConfig {
    std::string label;
    int maxNumber;
    int maxAttempts;
};

struct ScoreEntry {
    std::string difficultyLabel;
    int attempts;
};

void clearInvalidInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cout << "To nie jest liczba. Sprobuj ponownie.\n";
            clearInvalidInput();
            continue;
        }
        if (value < minVal || value > maxVal) {
            std::cout << "Podaj liczbe z zakresu od " << minVal << " do " << maxVal << ".\n";
            continue;
        }
        return value;
    }
}

bool askPlayAgain() {
    while (true) {
        std::cout << "\nChcesz zagrac jeszcze raz? (t/n): ";
        char answer = '\0';
        if (!(std::cin >> answer)) {
            clearInvalidInput();
            continue;
        }
        clearInvalidInput();

        if (answer == 't' || answer == 'T') {
            return true;
        }
        if (answer == 'n' || answer == 'N') {
            return false;
        }
        std::cout << "Wpisz 't' (tak) lub 'n' (nie).\n";
    }
}

DifficultyConfig getDifficultyConfig(Difficulty diff) {
    switch (diff) {
        case Difficulty::Easy:
            return {"Latwy", 50, 10};
        case Difficulty::Medium:
            return {"Sredni", 100, 7};
        case Difficulty::Hard:
            return {"Trudny", 250, 8};
    }
    return {"Sredni", 100, 7};
}

Difficulty chooseDifficulty() {
    std::cout << "\nWybierz poziom trudnosci:\n";
    std::cout << "1. Latwy   (1 - 50,  max 10 prob)\n";
    std::cout << "2. Sredni  (1 - 100, max 7 prob)\n";
    std::cout << "3. Trudny  (1 - 250, max 8 prob)\n";

    const int choice = readIntInRange("Twoj wybor (1-3): ", 1, 3);
    return static_cast<Difficulty>(choice);
}

int generateSecretNumber(int maxNumber) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, maxNumber);
    return dist(gen);
}

std::vector<ScoreEntry> loadHighScores(const std::string& filename) {
    std::vector<ScoreEntry> scores;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return scores;
    }

    ScoreEntry entry;
    while (inFile >> entry.difficultyLabel >> entry.attempts) {
        scores.push_back(entry);
    }

    std::sort(scores.begin(), scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.attempts < b.attempts;
    });

    if (scores.size() > 5) {
        scores.resize(5);
    }
    return scores;
}

void saveHighScores(const std::string& filename, const std::vector<ScoreEntry>& scores) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "Uwaga: nie udalo sie zapisac wynikow do pliku.\n";
        return;
    }

    for (const auto& entry : scores) {
        outFile << entry.difficultyLabel << " " << entry.attempts << "\n";
    }
}

void addAndSaveScore(const std::string& filename, const std::string& difficultyLabel, int attempts) {
    std::vector<ScoreEntry> scores = loadHighScores(filename);
    scores.push_back({difficultyLabel, attempts});

    std::sort(scores.begin(), scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.attempts < b.attempts;
    });

    if (scores.size() > 5) {
        scores.resize(5);
    }

    saveHighScores(filename, scores);
}

void printHighScores(const std::string& filename) {
    const std::vector<ScoreEntry> scores = loadHighScores(filename);
    std::cout << "\n=== TOP 5 WYNIKOW (MNIEJ PROB = LEPIEJ) ===\n";
    if (scores.empty()) {
        std::cout << "Brak zapisanych wynikow.\n";
        return;
    }

    for (std::size_t i = 0; i < scores.size(); ++i) {
        std::cout << (i + 1) << ". [" << scores[i].difficultyLabel << "] "
                  << scores[i].attempts << " prob\n";
    }
}

int playRound(const DifficultyConfig& config) {
    const int secretNumber = generateSecretNumber(config.maxNumber);
    const bool isEven = (secretNumber % 2 == 0);
    int attempts = 0;

    std::cout << "\nWylosowalem liczbe od 1 do " << config.maxNumber
              << ". Masz maksymalnie " << config.maxAttempts << " prob!\n";

    while (attempts < config.maxAttempts) {
        if (attempts >= 2) {
            std::cout << "Podpowiedz: liczba jest "
                      << (isEven ? "parzysta" : "nieparzysta") << ".\n";
        }

        const int remaining = config.maxAttempts - attempts;
        const std::string prompt = "Proba " + std::to_string(attempts + 1) +
                                 " (pozostalo: " + std::to_string(remaining) +
                                 ") - podaj liczbe: ";

        const int guess = readIntInRange(prompt, 1, config.maxNumber);
        attempts++;

        if (guess < secretNumber) {
            std::cout << "Za malo!\n";
        } else if (guess > secretNumber) {
            std::cout << "Za duzo!\n";
        } else {
            std::cout << "\nBrawo! Odgadles liczbe " << secretNumber
                      << " w " << attempts << " probach!\n";
            return attempts;
        }
    }

    std::cout << "\nKoniec prob! Ukryta liczba to byla: " << secretNumber << ".\n";
    return -1;
}

int main() {
    const std::string scoresFile = "highscores.txt";

    std::cout << "=== ZGADNIJ LICZBE (C++17) ===\n";
    printHighScores(scoresFile);

    do {
        const Difficulty difficulty = chooseDifficulty();
        const DifficultyConfig config = getDifficultyConfig(difficulty);

        const int attemptsUsed = playRound(config);
        if (attemptsUsed > 0) {
            addAndSaveScore(scoresFile, config.label, attemptsUsed);
        }

        printHighScores(scoresFile);
    } while (askPlayAgain());

    std::cout << "Do zobaczenia!\n";
    return 0;
}