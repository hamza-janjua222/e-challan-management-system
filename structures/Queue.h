#ifndef QUEUE_H
#define QUEUE_H

#include<iostream>
#include<string>
#include "../objects/Challan.h"
using namespace std;

struct QNode
{
	Challan data;
	QNode* next;
	QNode(Challan challan)
	{
		data = challan;
		next = NULL;
	}
};
class Queue
{
public:

	QNode* front;
	QNode* rear;
	Queue();
	~Queue();
	void enqueue(Challan challan);
	Challan dequeue();
	Challan Front();
	bool removeByID(int challanId);
	void display();
	bool isEmpty();
};

#endif