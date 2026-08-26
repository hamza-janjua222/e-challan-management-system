#ifndef STACK_H
#define STACK_H

#include "../objects/Challan.h"
#include <iostream>
#include <string>

using namespace std;

struct SNode
{
	Challan data;
	SNode* next;
	SNode(Challan challan)
	{
		data = challan;
		next = NULL;
	}
};

class Stack
{
public:
	SNode* top;

	Stack();
	~Stack();
	void push(Challan challan); // Add a challan to the stack
	Challan pop(); // Remove and return the top challan from the stack
	Challan Top(); // Return the top challan from the stack without removing it
	bool isEmpty();
	void display();
	void updateStatus(int challanId, string newStatus);// appeal challan fix , was displaying a paid challan Unpaid.
	
};

#endif