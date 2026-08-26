#include "LinkedList.h"
using namespace std;

LinkedList::LinkedList()
{
    head=NULL;
}
void LinkedList::insertAtFront(Challan challan)
{
    Node*newNode=new Node(challan);
    newNode->next=head;
    head=newNode;
}
void LinkedList::display()
{
    if(head==NULL)
    {
        cout<<"No challans found!"<<endl;
        return;
    }
    else
    {
        Node*temp=head;
        while(temp!=NULL)
        {
            temp->data.display();
            temp=temp->next;
        }
    }
}
bool LinkedList::deleteChallan(int challanId)
{
    if(head==NULL)
    {
        cout<<"No challans found!"<<endl;
        return false;
    }
    else if(head->data.challanId==challanId)
    {    
        Node*temp=head;
        head=head->next;
        delete temp;
        cout<<"challan deleted!"<<endl;
        return true;
        
    }
    else
    {
        Node*current=head;
        while(current->next!=NULL)
        {
            if(current->next->data.challanId==challanId)
            {
            Node*temp=current->next;
            current->next=temp->next;
            delete temp;
            cout<<"challan deleted!"<<endl;
            return true;
            }
            current=current->next;
        }
    }
    cout<<"Challan not found!"<<endl;
    return false;
}
Challan* LinkedList::searchByID(int challanId)
{
    if(head==NULL)
    {
        cout<<"No challans found!"<<endl;
        return NULL;
    }
    else
    {
        Node*temp=head;
        while(temp!=NULL)
        {
            if(temp->data.challanId==challanId)
            {
                return &temp->data; // Return pointer to challan
            }
            temp=temp->next;
        }
    }
    cout<<"Challan not found!"<<endl;
    return NULL;
}
LinkedList::~LinkedList()
{
    Node* temp = head;
    while (temp != NULL)
    {
        Node* next = temp->next;
        delete temp;
        temp = next;
    }
    head = NULL;
}