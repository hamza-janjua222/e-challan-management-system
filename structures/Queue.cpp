#include "Queue.h"
using namespace std;

Queue::Queue()
{
    front = NULL;
    rear = NULL;
}
bool Queue::isEmpty()
{
    if(front == NULL)
    {
        return true;
    }
    else
    {
        return  false;
    }
}
void Queue::enqueue(Challan challan)
{
    QNode* newNode = new QNode(challan);
    if(rear == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    //Challan Added in Queue
}
Challan Queue::dequeue()
{
    if(isEmpty())
    {
        cout<<"No Challan found"<<endl;
        return Challan();
    }
    else
    {
        QNode* temp = front;
        Challan challan = front->data;
        front = front->next;
        if(front == NULL)// If the queue becomes empty after dequeue
        {
            rear = NULL;// Update rear to NULL as well
        }
        delete temp;
        return challan;
    }
}
Challan Queue::Front()
{
    if(isEmpty())
    {
        cout<<"No Challan found"<<endl;
        return Challan();
    }
    else
    {
        return front->data;
    }
}
bool Queue::removeByID(int challanId)
{
    if(isEmpty())
    {
        cout<<"No Challan found"<<endl;
        return false;
    }
    else if(front->data.challanId == challanId)
    {
        QNode* temp = front;
        front = front->next;
        if(front == NULL)
        {
            rear = NULL;
        }
        delete temp;
        cout<<"Challan Removed"<<endl;
        return true;
    }
    else 
    {
        QNode* current = front;
        while(current->next != NULL)
        {
            if(current->next->data.challanId == challanId)
            {
                QNode* temp = current->next;
                if(temp == rear)// If the node to be removed is the rear node
                {
                    rear = current;// Update rear to the previous node
                }
                current->next = temp->next;
                delete temp;
                cout<<"Challan Removed"<<endl;
                return true;
            }
            current = current->next;
        }
        cout<<"Challan Not Found"<<endl;
        return false;
    }
}
void Queue::display()
{
    if(isEmpty())
    {
        cout<<"No Challan found"<<endl;
        return;
    }
    else 
    {
        QNode* temp = front;
        while(temp != NULL)
        {
            temp->data.display();
            temp = temp->next;
        }
    }
}
Queue::~Queue()
{
    QNode* temp = front;
    while (temp != NULL)
    {
        QNode* next = temp->next;
        delete temp;
        temp = next;
    }
    front = NULL;
    rear = NULL;
}