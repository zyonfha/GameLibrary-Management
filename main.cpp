#include "header.h"
#include <iostream>
using namespace std;

int main() {
    List L;
    L.first = nullptr;

    initDummyData(L); // <--- PASTE DI SINI

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n";
        cout << "========================================\n";
        cout << "       GAME LIBRARY MANAGEMENT          \n";
        cout << "========================================\n";
        cout << "  1. Add Game\n";
        cout << "  2. Edit Game\n";
        cout << "  3. Delete Game\n";
        cout << "  4. Find Game\n";
        cout << "  5. Show All Games\n";
        cout << "  6. Sort Games (By ID / Genre)\n";
        cout << "----------------------------------------\n";
        cout << "  7. Add Play History\n";
        cout << "  8. Edit Play History\n";
        cout << "  9. Delete Play History\n";
        cout << " 10. Find Play History\n";
        cout << " 11. Show Play History\n";
        cout << "----------------------------------------\n";
        cout << " 12. Show All Library Data\n";
        cout << " 13. Library Statistics\n";
        cout << "  0. Exit\n";
        cout << "========================================\n";
        cout << "Choose Menu: ";
        cin >> pilihan;

        if (cin.fail() || cin.peek() != '\n') {
            cout << "[ERROR] Menu harus berupa angka!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        if (pilihan == 1) {
            Game* newGame = createParent(L);
            insertParent(L, newGame);
        } else if (pilihan == 2) {
            int id = inputValidInt("Enter Game ID to Edit: ");
            editParent(L, id);
        } else if (pilihan == 3) {
            int id = inputValidInt("Enter Game ID: ");
            deleteParent(L, id);
        } else if (pilihan == 4) {
            int id = inputValidInt("Enter Game ID: ");
            Game* result = findParent(L, id);

            if (result != nullptr) {
                cout << "\nGame Found!\n";
                cout << "ID        : " << result->id << "\n";
                cout << "Title     : " << result->title << "\n";
                cout << "Developer : " << result->developer << "\n";
                cout << "Genre     : " << result->genre << "\n";
            } else {
                cout << "Game tidak ditemukan!\n";
            }
        } else if (pilihan == 5) {
            printParent(L);
        } else if (pilihan == 6) {
            cout << "\nSort By:\n";
            cout << "1. Game ID (Ascending)\n";
            cout << "2. Genre (A - Z)\n";
            int sortChoice = inputValidInt("Choose Sort Method: ");
            if (sortChoice == 1 || sortChoice == 2) {
                sortParent(L, sortChoice);
                printParent(L);
            } else {
                cout << "[ERROR] Pilihan sorting tidak valid!\n";
            }
        } else if (pilihan == 7) {
            int id = inputValidInt("Enter Game ID: ");
            Game* parent = findParent(L, id);

            if (parent == nullptr) {
                cout << "Game tidak ditemukan!\n";
            } else {
                PlayHistory* newHistory = createChild(L);
                insertChild(parent, newHistory);
            }
        } else if (pilihan == 8) {
            int historyId = inputValidInt("Enter History ID to Edit: ");
            editChild(L, historyId);
        } else if (pilihan == 9) {
            int gameId = inputValidInt("Enter Game ID: ");
            Game* parent = findParent(L, gameId);

            if (parent == nullptr) {
                cout << "Game tidak ditemukan!\n";
            } else {
                int historyId = inputValidInt("Enter History ID: ");
                deleteChild(parent, historyId);
            }
        } else if (pilihan == 10) {
            int historyId = inputValidInt("Enter History ID: ");
            PlayHistory* result = findChild(L, historyId);

            if (result != nullptr) {
                cout << "\nPlay History Found!\n";
                cout << "History ID : " << result->historyId << "\n";
                cout << "Player     : " << result->playerName << "\n";
                cout << "Date       : " << result->playDate << "\n";
                cout << "Hours      : " << result->hoursPlayed << "\n";
                cout << "Status     : " << result->status << "\n";
            } else {
                cout << "Play History tidak ditemukan!\n";
            }
        } else if (pilihan == 11) {
            int id = inputValidInt("Enter Game ID: ");
            Game* parent = findParent(L, id);
            printChild(parent);
        } else if (pilihan == 12) {
            printAll(L);
        } else if (pilihan == 13) {
            showStatistics(L);
        } else if (pilihan == 0) {
            cout << "\nTerima kasih telah menggunakan Game Library Management!\n";
        } else {
            cout << "Menu tidak valid!\n";
        }
    }

    return 0;
}