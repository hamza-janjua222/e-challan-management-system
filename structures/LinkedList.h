#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include<iostream>
#include <string>
#include "../objects/Challan.h"
using namespace std;

struct Node
{
    Challan data;// challan object
    Node*   next;
    Node(Challan challan)
    {
        data = challan; //object copy
        next = NULL;
    }
};
class LinkedList
{
public:

Node*head;

LinkedList();
~LinkedList();
void insertAtFront(Challan challan);
void display();
bool deleteChallan(int challanId);
Challan* searchByID(int challanId); // Returns pointer to challan

};
#endif 