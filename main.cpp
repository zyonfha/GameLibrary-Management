#include "header.h"
#include <iostream>
using namespace std;

int main() {
    List L;
    L.first = nullptr;

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n";
        cout << "========================================\n";
        cout << "       GAME LIBRARY MANAGEMENT          \n";
        cout << "========================================\n";
        cout << "  1. Add Game\n";
        cout << "  2. Delete Game\n";
        cout << "  3. Find Game\n";
        cout << "  4. Show All Games\n";
        cout << "----------------------------------------\n";
        cout << "  5. Add Play History\n";
        cout << "  6. Delete Play History\n";
        cout << "  7. Find Play History\n";
        cout << "  8. Show Play History\n";
        cout << "----------------------------------------\n";
        cout << "  9. Show All Library Data\n";
        cout << " 10. Library Statistics\n";
        cout << "  0. Exit\n";
        cout << "========================================\n";
        cout << "Choose Menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            Game* newGame = createParent();
            insertParent(L, newGame);
        } else if (pilihan == 2) {
            int id;
            cout << "Enter Game ID: ";
            cin >> id;
            deleteParent(L, id);
        } else if (pilihan == 3) {
            int id;
            cout << "Enter Game ID: ";
            cin >> id;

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
        } else if (pilihan == 4) {
            printParent(L);
        } else if (pilihan == 5) {
            int id;
            cout << "Enter Game ID: ";
            cin >> id;

            Game* parent = findParent(L, id);

            if (parent == nullptr) {
                cout << "Game tidak ditemukan!\n";
            } else {
                PlayHistory* newHistory = createChild();

                if (findChild(L, newHistory->historyId) != nullptr) {
                    cout << "History ID sudah digunakan!\n";
                } else {
                    insertChild(parent, newHistory);
                }
            }
        } else if (pilihan == 6) {
            int gameId;
            cout << "Enter Game ID: ";
            cin >> gameId;

            Game* parent = findParent(L, gameId);

            if (parent == nullptr) {
                cout << "Game tidak ditemukan!\n";
            } else {
                int historyId;
                cout << "Enter History ID: ";
                cin >> historyId;

                deleteChild(parent, historyId);
            }
        } else if (pilihan == 7) {
            int historyId;
            cout << "Enter History ID: ";
            cin >> historyId;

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
        } else if (pilihan == 8) {
            int id;
            cout << "Enter Game ID: ";
            cin >> id;

            Game* parent = findParent(L, id);
            printChild(parent);
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 10) {
            showStatistics(L);
        } else if (pilihan == 0) {
            cout << "\nTerima kasih telah menggunakan ";
            cout << "Game Library Management!\n";
        } else {
            cout << "Menu tidak valid!\n";
        }
    }

    return 0;
}
