#ifndef LIST_H
#define LIST_H

#include "models.h"

//Cấu trúc node
typedef struct Node {
    Alarm data;
    struct Node* next;
} Node;

//Khai báo hàm
Node* createNode(Alarm a);
void  pushBack(Node** head, Alarm a);
int existsId(Node* head, int id);
int   deleteById(Node** head, int id);
Node* findById(Node* head, int id);
void findByTag(Node* head, const char* tag);
void  printList(Node* head);
void printAlarm(Alarm a);
void  freeList(Node** head);
int   listToArray(Node* head, Alarm arr[], int maxSize);
void sortByPriority(Alarm arr[], int n);
void sortByTime(Alarm arr[], int n);
void printArray(Alarm arr[], int n);


#endif
