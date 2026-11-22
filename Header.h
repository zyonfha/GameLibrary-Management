#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <iostream>
using namespace std;

// CHILD
struct PlayHistory {
    int historyId;
    string playerName;
    string playDate;
    double hoursPlayed;
    string status;

    PlayHistory* next;
};

// PARENT
struct Game {
    int id;
    string title;
    string developer;
    string genre;

    PlayHistory* firstHistory;
    Game* next;
};

// LIST
struct List {
    Game* first;
};


Game* createParent();
void insertParent(List &L, Game* newGame);
void deleteParent(List &L, int id);
Game* findParent(List &L, int id);
void printParent(List &L);

// CHILD OPERATIONS
PlayHistory* createChild();
void insertChild(Game* parent, PlayHistory* newHistory);
void deleteChild(Game* parent, int historyId);
PlayHistory* findChild(List &L, int historyId);
void printChild(Game* parent);

void printAll(List &L);

void showStatistics(List &L);


#endif // HEADER_H_INCLUDED
