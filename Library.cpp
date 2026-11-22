#include "header.h"
#include <iostream>
using namespace std;
// =====================================
// PARENT OPERATIONS
// =====================================

// CREATE PARENT
Game* createParent() {
    Game* newGame = new Game;

    cout << "\n===== ADD NEW GAME =====\n";

    cout << "Game ID: ";
    cin >> newGame->id;

    cout << "Game Title: ";
    cin >> newGame->title;

    cout << "Developer: ";
    cin >> newGame->developer;

    cout << "Genre: ";
    cin >> newGame->genre;

    cout << "Release Year: ";
    cin >> newGame->releaseYear;

    newGame->firstHistory = nullptr;
    newGame->next = nullptr;

    return newGame;
}

// INSERT PARENT
void insertParent(List &L, Game* newGame) {

    if (findParent(L, newGame->id) != nullptr) {

        cout << "Game ID sudah digunakan!\n";

    } else {

        if (L.first == nullptr) {

            L.first = newGame;

        } else {

            Game* current = L.first;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newGame;
        }

        cout << "Game berhasil ditambahkan!\n";
    }
}

// FIND PARENT
Game* findParent(List &L, int id) {

    Game* current = L.first;

    while (current != nullptr) {

        if (current->id == id) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// DELETE PARENT
void deleteParent(List &L, int id) {

    Game* current = L.first;
    Game* previous = nullptr;

    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {

        cout << "Game tidak ditemukan!\n";

    } else {

        if (previous == nullptr) {

            L.first = current->next;

        } else {

            previous->next = current->next;
        }

        // Lepaskan hubungan Parent dan Child
        current->firstHistory = nullptr;
        current->next = nullptr;

        cout << "Game berhasil dihapus dari Library!\n";
    }
}

// PRINT PARENT
void printParent(List &L) {

    if (L.first == nullptr) {

        cout << "\nGame Library masih kosong!\n";

    } else {

        Game* current = L.first;

        cout << "\n========== GAME LIBRARY ==========\n";

        while (current != nullptr) {

            cout << "\nGame ID      : " << current->id;
            cout << "\nTitle        : " << current->title;
            cout << "\nDeveloper    : " << current->developer;
            cout << "\nGenre        : " << current->genre;
            cout << "\nRelease Year : " << current->releaseYear;

            cout << "\n----------------------------------\n";

            current = current->next;
        }
    }
}

// =====================================
// CHILD OPERATIONS
// =====================================

// CREATE CHILD
PlayHistory* createChild() {

    PlayHistory* newHistory = new PlayHistory;

    cout << "\n===== ADD PLAY HISTORY =====\n";

    cout << "History ID: ";
    cin >> newHistory->historyId;

    cout << "Player Name: ";
    cin >> newHistory->playerName;

    cout << "Play Date: ";
    cin >> newHistory->playDate;

    cout << "Hours Played: ";
    cin >> newHistory->hoursPlayed;

    cout << "Status: ";
    cin >> newHistory->status;

    newHistory->next = nullptr;

    return newHistory;
}

// INSERT CHILD
void insertChild(Game* parent, PlayHistory* newHistory) {

    if (parent == nullptr) {

        cout << "Game tidak ditemukan!\n";

    } else {

        if (parent->firstHistory == nullptr) {

            parent->firstHistory = newHistory;

        } else {

            PlayHistory* current = parent->firstHistory;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newHistory;
        }

        cout << "Play History berhasil ditambahkan!\n";
    }
}

// FIND CHILD
PlayHistory* findChild(List &L, int historyId) {

    Game* game = L.first;

    while (game != nullptr) {

        PlayHistory* history = game->firstHistory;

        while (history != nullptr) {

            if (history->historyId == historyId) {
                return history;
            }

            history = history->next;
        }

        game = game->next;
    }

    return nullptr;
}

// DELETE CHILD
void deleteChild(Game* parent, int historyId) {

    if (parent == nullptr) {

        cout << "Game tidak ditemukan!\n";

    } else {

        PlayHistory* current = parent->firstHistory;
        PlayHistory* previous = nullptr;

        while (current != nullptr &&
               current->historyId != historyId) {

            previous = current;
            current = current->next;
        }

        if (current == nullptr) {

            cout << "Play History tidak ditemukan!\n";

        } else {

            if (previous == nullptr) {

                parent->firstHistory = current->next;

            } else {

                previous->next = current->next;
            }

            current->next = nullptr;

            cout << "Play History berhasil dihapus dari daftar!\n";
        }
    }
}

// PRINT CHILD
void printChild(Game* parent) {

    if (parent == nullptr) {

        cout << "Game tidak ditemukan!\n";

    } else {

        cout << "\n===== PLAY HISTORY =====\n";
        cout << "Game: " << parent->title << "\n";

        if (parent->firstHistory == nullptr) {

            cout << "Belum ada Play History.\n";

        } else {

            PlayHistory* current = parent->firstHistory;

            while (current != nullptr) {

                cout << "\nHistory ID   : " << current->historyId;
                cout << "\nPlayer       : " << current->playerName;
                cout << "\nPlay Date    : " << current->playDate;
                cout << "\nHours Played : " << current->hoursPlayed;
                cout << "\nStatus       : " << current->status;

                cout << "\n----------------------------------\n";

                current = current->next;
            }
        }
    }
}

// =====================================
// PRINT ALL
// =====================================

void printAll(List &L) {

    if (L.first == nullptr) {

        cout << "\nGame Library masih kosong!\n";

    } else {

        Game* game = L.first;

        cout << "\n========== ALL GAME LIBRARY ==========\n";

        while (game != nullptr) {

            cout << "\n[GAME]";
            cout << "\nID        : " << game->id;
            cout << "\nTitle     : " << game->title;
            cout << "\nDeveloper : " << game->developer;
            cout << "\nGenre     : " << game->genre;
            cout << "\nYear      : " << game->releaseYear;

            cout << "\n\n[PLAY HISTORY]";

            if (game->firstHistory == nullptr) {

                cout << "\nBelum memiliki Play History.\n";

            } else {

                PlayHistory* history = game->firstHistory;

                while (history != nullptr) {

                    cout << "\nHistory ID : " << history->historyId;
                    cout << "\nPlayer     : " << history->playerName;
                    cout << "\nDate       : " << history->playDate;
                    cout << "\nHours      : " << history->hoursPlayed;
                    cout << "\nStatus     : " << history->status;
                    cout << "\n";

                    history = history->next;
                }
            }

            cout << "\n======================================\n";

            game = game->next;
        }
    }
}

// =====================================
// STATISTICS
// =====================================

void showStatistics(List &L) {

    int totalGames = 0;
    int totalHistory = 0;
    double totalHours = 0;

    Game* game = L.first;

    while (game != nullptr) {

        totalGames++;

        PlayHistory* history = game->firstHistory;

        while (history != nullptr) {

            totalHistory++;
            totalHours += history->hoursPlayed;

            history = history->next;
        }

        game = game->next;
    }

    cout << "\n========== LIBRARY STATISTICS ==========\n";

    cout << "Total Games        : " << totalGames << "\n";
    cout << "Total Play History : " << totalHistory << "\n";
    cout << "Total Hours Played : " << totalHours << " hours\n";

    if (totalHistory > 0) {

        cout << "Average Hours      : "
             << totalHours / totalHistory << " hours\n";

    } else {

        cout << "Average Hours      : 0 hours\n";
    }

    cout << "========================================\n";
}
