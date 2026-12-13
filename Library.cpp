#include "header.h"
#include <iostream>
using namespace std;

// =====================================
// HELPER VALIDASI & AUTO ID
// =====================================

int inputValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || cin.peek() != '\n' || value <= 0) {
            cout << "[ERROR] Input harus berupa angka bulat positif (lebih dari 0)!\n";
            cin.clear();
            cin.ignore(10000, '\n');
        } else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

double inputValidDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || cin.peek() != '\n' || value <= 0) {
            cout << "[ERROR] Input harus berupa angka positif!\n";
            cin.clear();
            cin.ignore(10000, '\n');
        } else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

string inputValidText(string prompt) {
    string text;
    while (true) {
        cout << prompt;
        getline(cin >> ws, text);
        if (text == "") {
            cout << "[ERROR] Input tidak boleh kosong!\n";
        } else {
            return text;
        }
    }
}

string inputValidGenre(string prompt) {
    string genre;
    while (true) {
        cout << prompt;
        getline(cin >> ws, genre);

        bool hasDigit = false;
        for (int i = 0; i < (int)genre.length(); i++) {
            if (genre[i] >= '0' && genre[i] <= '9') {
                hasDigit = true;
                break;
            }
        }

        if (genre == "") {
            cout << "[ERROR] Genre tidak boleh kosong!\n";
        } else if (hasDigit) {
            cout << "[ERROR] Genre tidak boleh mengandung angka!\n";
        } else {
            return genre;
        }
    }
}

string toLowerStr(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

int generateGameId(List &L) {
    int id = 1;
    while (findParent(L, id) != nullptr) {
        id++;
    }
    return id;
}

int generateHistoryId(List &L) {
    int id = 1;
    while (findChild(L, id) != nullptr) {
        id++;
    }
    return id;
}

bool isDuplicateGame(List &L, string title, int excludeId) {
    Game* current = L.first;
    string target = toLowerStr(title);

    while (current != nullptr) {
        if (current->id != excludeId && toLowerStr(current->title) == target) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// =====================================
// PARENT (GAME) OPERATIONS
// =====================================

Game* createParent(List &L) {
    cout << "\n===== ADD NEW GAME =====\n";

    string title = inputValidText("Game Title   : ");
    if (isDuplicateGame(L, title)) {
        cout << "[ERROR] Game \"" << title << "\" sudah ada di Library!\n";
        return nullptr;
    }

    Game* newGame = new Game;
    newGame->id = generateGameId(L);
    newGame->title = title;
    newGame->developer = inputValidText("Developer    : ");
    newGame->genre = inputValidGenre("Genre        : ");
    newGame->firstHistory = nullptr;
    newGame->next = nullptr;

    cout << "Auto Game ID : " << newGame->id << "\n";
    return newGame;
}

void insertParent(List &L, Game* newGame) {
    if (newGame == nullptr) return;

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

void editParent(List &L, int id) {
    Game* target = findParent(L, id);
    if (target == nullptr) {
        cout << "Game tidak ditemukan!\n";
        return;
    }

    cout << "\n===== EDIT GAME (ID: " << target->id << ") =====\n";
    cout << "Title Lama     : " << target->title << "\n";
    cout << "Developer Lama : " << target->developer << "\n";
    cout << "Genre Lama     : " << target->genre << "\n";
    cout << "----------------------------------\n";

    string newTitle = inputValidText("Title Baru     : ");
    if (isDuplicateGame(L, newTitle, target->id)) {
        cout << "[ERROR] Judul game tersebut sudah digunakan game lain!\n";
        return;
    }

    target->title = newTitle;
    target->developer = inputValidText("Developer Baru : ");
    target->genre = inputValidGenre("Genre Baru     : ");

    cout << "Data Game berhasil diperbarui!\n";
}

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

        PlayHistory* h = current->firstHistory;
        while (h != nullptr) {
            PlayHistory* temp = h;
            h = h->next;
            delete temp;
        }

        delete current;
        cout << "Game berhasil dihapus dari Library! (ID " << id << " tersedia kembali)\n";
    }
}

void sortParent(List &L, int sortBy) {
    if (L.first == nullptr || L.first->next == nullptr) {
        cout << "Data game terlalu sedikit untuk diurutkan.\n";
        return;
    }

    bool swapped;
    do {
        swapped = false;
        Game* curr = L.first;

        while (curr->next != nullptr) {
            bool needSwap = false;

            if (sortBy == 1) {
                if (curr->id > curr->next->id) {
                    needSwap = true;
                }
            } else if (sortBy == 2) {
                string g1 = toLowerStr(curr->genre);
                string g2 = toLowerStr(curr->next->genre);
                if (g1 > g2 || (g1 == g2 && toLowerStr(curr->title) > toLowerStr(curr->next->title))) {
                    needSwap = true;
                }
            }

            if (needSwap) {
                int tempId = curr->id;
                curr->id = curr->next->id;
                curr->next->id = tempId;

                string tempTitle = curr->title;
                curr->title = curr->next->title;
                curr->next->title = tempTitle;

                string tempDev = curr->developer;
                curr->developer = curr->next->developer;
                curr->next->developer = tempDev;

                string tempGenre = curr->genre;
                curr->genre = curr->next->genre;
                curr->next->genre = tempGenre;

                PlayHistory* tempHist = curr->firstHistory;
                curr->firstHistory = curr->next->firstHistory;
                curr->next->firstHistory = tempHist;

                swapped = true;
            }
            curr = curr->next;
        }
    } while (swapped);

    cout << "Daftar game berhasil diurutkan!\n";
}

void printParent(List &L) {
    if (L.first == nullptr) {
        cout << "\nGame Library masih kosong!\n";
    } else {
        Game* current = L.first;
        cout << "\n========== GAME LIBRARY ==========\n";
        while (current != nullptr) {
            cout << "\nGame ID Baru     : " << current->id;
            cout << "\nTitle        : " << current->title;
            cout << "\nDeveloper    : " << current->developer;
            cout << "\nGenre        : " << current->genre;
            cout << "\n----------------------------------\n";
            current = current->next;
        }
    }
}

// =====================================
// CHILD (PLAY HISTORY) OPERATIONS
// =====================================

PlayHistory* createChild(List &L) {
    PlayHistory* newHistory = new PlayHistory;

    cout << "\n===== ADD PLAY HISTORY =====\n";
    newHistory->historyId = generateHistoryId(L);
    cout << "Auto History ID : " << newHistory->historyId << "\n";

    newHistory->playerName = inputValidText("Player Name     : ");
    newHistory->playDate = inputValidText("Play Date       : ");
    newHistory->hoursPlayed = inputValidDouble("Hours Played    : ");
    newHistory->status = inputValidText("Status          : ");
    newHistory->next = nullptr;

    return newHistory;
}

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

void editChild(List &L, int historyId) {
    PlayHistory* target = findChild(L, historyId);
    if (target == nullptr) {
        cout << "Play History tidak ditemukan!\n";
        return;
    }

    cout << "\n===== EDIT PLAY HISTORY (ID: " << target->historyId << ") =====\n";
    cout << "Player Lama : " << target->playerName << "\n";
    cout << "Date Lama   : " << target->playDate << "\n";
    cout << "Hours Lama  : " << target->hoursPlayed << "\n";
    cout << "Status Lama : " << target->status << "\n";
    cout << "----------------------------------\n";

    target->playerName = inputValidText("Player Baru : ");
    target->playDate = inputValidText("Date Baru   : ");
    target->hoursPlayed = inputValidDouble("Hours Baru  : ");
    target->status = inputValidText("Status Baru : ");

    cout << "Play History berhasil diperbarui!\n";
}

void deleteChild(Game* parent, int historyId) {
    if (parent == nullptr) {
        cout << "Game tidak ditemukan!\n";
    } else {
        PlayHistory* current = parent->firstHistory;
        PlayHistory* previous = nullptr;

        while (current != nullptr && current->historyId != historyId) {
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
            delete current;
            cout << "Play History berhasil dihapus! (History ID " << historyId << " tersedia kembali)\n";
        }
    }
}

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
// PRINT ALL & STATISTICS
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
        cout << "Average Hours      : " << totalHours / totalHistory << " hours\n";
    } else {
        cout << "Average Hours      : 0 hours\n";
    }
    cout << "========================================\n";
}

// =====================================
// DUMMY DATA
// =====================================

void initDummyData(List &L) {
    // --- GAME 1 ---
    Game* g1 = new Game;
    g1->id = generateGameId(L);
    g1->title = "Elden Ring";
    g1->developer = "FromSoftware";
    g1->genre = "Action RPG";
    g1->firstHistory = nullptr;
    g1->next = nullptr;
    insertParent(L, g1);

    PlayHistory* h1 = new PlayHistory;
    h1->historyId = generateHistoryId(L);
    h1->playerName = "Raja";
    h1->playDate = "2026-11-10";
    h1->hoursPlayed = 45.5;
    h1->status = "Completed";
    h1->next = nullptr;
    insertChild(g1, h1);

    PlayHistory* h2 = new PlayHistory;
    h2->historyId = generateHistoryId(L);
    h2->playerName = "Farhan";
    h2->playDate = "2026-11-15";
    h2->hoursPlayed = 18.0;
    h2->status = "Playing";
    h2->next = nullptr;
    insertChild(g1, h2);

    // --- GAME 2 ---
    Game* g2 = new Game;
    g2->id = generateGameId(L);
    g2->title = "Valorant";
    g2->developer = "Riot Games";
    g2->genre = "Tactical Shooter";
    g2->firstHistory = nullptr;
    g2->next = nullptr;
    insertParent(L, g2);

    PlayHistory* h3 = new PlayHistory;
    h3->historyId = generateHistoryId(L);
    h3->playerName = "Raja";
    h3->playDate = "2026-12-01";
    h3->hoursPlayed = 120.0;
    h3->status = "Active dong";
    h3->next = nullptr;
    insertChild(g2, h3);

    // --- GAME 3 ---
    Game* g3 = new Game;
    g3->id = generateGameId(L);
    g3->title = "Stardew Valley";
    g3->developer = "ConcernedApe";
    g3->genre = "Simulation";
    g3->firstHistory = nullptr;
    g3->next = nullptr;
    insertParent(L, g3);

    PlayHistory* h4 = new PlayHistory;
    h4->historyId = generateHistoryId(L);
    h4->playerName = "Vio";
    h4->playDate = "2026-12-05";
    h4->hoursPlayed = 32.5;
    h4->status = "Completed";
    h4->next = nullptr;
    insertChild(g3, h4);

    // --- GAME 4 (Tanpa Play History) ---
    Game* g4 = new Game;
    g4->id = generateGameId(L);
    g4->title = "Cyberpunk 2077";
    g4->developer = "CD Projekt Red";
    g4->genre = "Action RPG";
    g4->firstHistory = nullptr;
    g4->next = nullptr;
    insertParent(L, g4);
}