#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

struct PlayHistory {
    int historyId;
    string playerName;
    string playDate;
    double hoursPlayed;
    string status;
    PlayHistory* next;
};

struct Game {
    int id;
    string title;
    string developer;
    string genre;
    PlayHistory* firstHistory;
    Game* next;
};

struct List {
    Game* first;
};

// Helper & Validasi
int inputValidInt(string prompt);
double inputValidDouble(string prompt);
string inputValidText(string prompt);
string inputValidGenre(string prompt);
string toLowerStr(string s);
int generateGameId(List &L);
int generateHistoryId(List &L);
bool isDuplicateGame(List &L, string title, int excludeId = -1);

// Parent (Game)
Game* createParent(List &L);
void insertParent(List &L, Game* newGame);
Game* findParent(List &L, int id);
void editParent(List &L, int id);
void deleteParent(List &L, int id);
void sortParent(List &L, int sortBy);
void printParent(List &L);

// Child (PlayHistory)
PlayHistory* createChild(List &L);
void insertChild(Game* parent, PlayHistory* newHistory);
PlayHistory* findChild(List &L, int historyId);
void editChild(List &L, int historyId);
void deleteChild(Game* parent, int historyId);
void printChild(Game* parent);

// Print All & Statistik
void printAll(List &L);
void showStatistics(List &L);
void printAll(List &L);
void showStatistics(List &L);

// Dummy Data
void initDummyData(List &L);

#endif