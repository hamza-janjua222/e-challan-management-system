#include "Stack.h"
using namespace std;

Stack::Stack()
{
	top = NULL;
}

bool Stack::isEmpty()
{
	if (top == NULL)
	{
		return true;
	}
	else
	{
		return false;
	}
}
void Stack::push(Challan challan)
{
	SNode* newNode = new SNode(challan);
	newNode->next = top;
	top = newNode;
	//Challan Added in Stack
}

Challan Stack::pop()
{
	if (isEmpty())
	{
		cout << "No Challan found" << endl;
		return Challan(); // Return a default challan object
	}
	else
	{
		SNode* temp = top;
		Challan challan = top->data; // Store the data before deleting the node
		top = top->next;
		delete temp;
		return challan; // Return the popped challan object
	}
}

Challan Stack::Top() 
{
	if (isEmpty()) 
	{
		cout << "No Challan found" << endl;
		return Challan();
	}
	else 
	{
		return top->data;
	}
}
void Stack::display()
{
	if (isEmpty())
	{
		cout << "No Challan found" << endl;
		return;
	}
	else 
	{
		SNode* temp = top;
		while (temp != NULL)
		{
			temp->data.display();
			temp = temp->next;
		}
	}
}
void Stack::updateStatus(int challanId, string newStatus) // appeal challan fix , was displaying a paid challan Unpaid.
{
	SNode* temp = top;
	while (temp != NULL)
	{
		if (temp->data.challanId == challanId)
		{
			temp->data.status = newStatus;
			return;
		}
		temp = temp->next;
	}
}
Stack::~Stack()
{
	SNode* temp = top;
	while (temp != NULL)
	{
		SNode* next = temp->next;
		delete temp;
		temp = next;
	}
	top = NULL;
}
