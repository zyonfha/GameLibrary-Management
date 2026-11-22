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

        switch (pilihan) {
            case 1: {
                Game* newGame = createParent();
                insertParent(L, newGame);
                break;
            }

            case 2: {
                int id;
                cout << "Enter Game ID: ";
                cin >> id;
                deleteParent(L, id);
                break;
            }

            case 3: {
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
                    cout << "Year      : " << result->releaseYear << "\n";
                } else {
                    cout << "Game tidak ditemukan!\n";
                }
                break;
            }

            case 4: {
                printParent(L);
                break;
            }

            case 5: {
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
                break;
            }

            case 6: {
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
                break;
            }

            case 7: {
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
                break;
            }

            case 8: {
                int id;
                cout << "Enter Game ID: ";
                cin >> id;

                Game* parent = findParent(L, id);
                printChild(parent);
                break;
            }

            case 9: {
                printAll(L);
                break;
            }

            case 10: {
                showStatistics(L);
                break;
            }

            case 0: {
                cout << "\nTerima kasih telah menggunakan ";
                cout << "Game Library Management!\n";
                break;
            }

            default: {
                cout << "Menu tidak valid!\n";
                break;
            }
        }
    }

    return 0;
}
