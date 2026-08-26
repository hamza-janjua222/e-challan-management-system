#ifndef CHALLANOPS_H
#define CHALLANOPS_H

#include <iostream>
#include <string>
#include "../objects/Vehicle.h"
#include "../objects/Challan.h"
#include "../structures/HashTable.h"
#include "../structures/AVLTree.h"
#include "../structures/LinkedList.h"
#include "../structures/Queue.h"
#include "../structures/Stack.h"
#include "../structures/Graph.h"
using namespace std;

static int nextChallanId = 1000;

void issueChallan(HashTable& hashtable, AVLTree& tree, Queue& queue, Stack& stack, Graph& graph)
{
    string regNo, violation, date, zoneName;

    cout << "\n--- Issue Challan ---" << endl;
    cout << "Enter Registration No  : ";
    cin >> regNo;

    Vehicle* vehicle = hashtable.searchVehicle(regNo);

    if(vehicle == NULL)
    {
        cout << "Vehicle not registered." << endl;
        return;
    }

    cin.ignore();
    cout << "Enter Violation Type   : " << endl;
    cout << "  1. Signal Break" << endl;
    cout << "  2. Over Speed" << endl;
    cout << "  3. No Helmet" << endl;
    cout << "  4. Wrong Parking" << endl;
    cout << "  5. Other" << endl;
    cout << "Enter choice           : ";
    int choice;
    cin >> choice;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        choice = 5;
    }
    if(choice == 1)
    {
        violation = "Signal Break";
    }
    else if(choice == 2)
    {
        violation = "Over Speed";
    }
    else if(choice == 3)
    {
        violation = "No Helmet";
    }
    else if(choice == 4)
    {
        violation = "Wrong Parking";
    }
    else if(choice == 5)
    {
        violation = "Other";
    }
    else
    {
        violation = "Other";
    }

    cin.ignore();
    cout << "Enter Date (DD-MM-YYYY): ";
    getline(cin, date);
    cout << "Available Zones        : " << endl;
    cout << "  F-6 | G-9 | I-8 | I-10 | Blue Area | Saddar" << endl;
    cout << "Enter Zone Name        : ";
    getline(cin, zoneName);

    nextChallanId++;                                // Increment global challan ID for unique identification
    Challan challan(nextChallanId, regNo, violation, "Unpaid", date, zoneName);   // Create challan object

    tree.insert(challan);                           //insert challan into AVL tree for fine management
    if(vehicle->historyHead == NULL)
    {
        vehicle->historyHead = new LinkedList();   // Initialize linked list for challan history if it doesn't exist
    }
    LinkedList* list = vehicle->historyHead; 
    list->insertAtFront(challan);                 // Add challan to vehicle's history linked list

    queue.enqueue(challan);                      //enqueue challan to unpaid queue
    stack.push(challan);                        //push challan to stack for appeal management
    graph.addViolation(zoneName);              //graph to track zone violations

    vehicle->violationCount++;                 //update violation count for the vehicle
    if(vehicle->violationCount >= BLACKLIST_THRESHOLD)
    {
        vehicle->isBlacklisted = true;
        cout << "WARNING: Vehicle " << regNo << " is now BLACKLISTED!" << endl;
    }

    cout << "Challan issued successfully!" << endl;
    cout << "Challan ID  : " << nextChallanId << endl;
    cout << "Fine Amount : " << challan.fineAmount  << " PKR" << endl;
}

void payChallan(HashTable& hashtable, AVLTree& tree, Queue& queue,Stack& stack)
{
    int id;
    cout << "\n--- Pay Challan ---" << endl;
    cout << "Enter Challan ID : ";
    cin >> id;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return;
    }
    // Remove from unpaid queue
    bool removed = queue.removeByID(id);
    if(!removed)
    {
        cout << "Challan " << id << " not found in unpaid queue." << endl;
        return;
    }
    // appeal challan fix ,  was displaying a paid challan Unpaid.
    stack.updateStatus(id, "Paid");
    tree.updateStatus(tree.root, id, "Paid");
    // Update status in vehicle's linked list
    for(int i = 0; i < arrSize; i++)
    {
        if(hashtable.state[i] == FULL && hashtable.VehicleList[i].historyHead != NULL)
        {
            LinkedList* list = hashtable.VehicleList[i].historyHead;
            Challan* node = list->searchByID(id);
            if(node != NULL)
            {
                node->status = "Paid";
                cout << "Challan " << id << " marked as Paid." << endl;
                return;
            }
        }
    }
}
void appealChallan(AVLTree& tree, Queue& queue, Stack& stack)
{
    if(stack.isEmpty())
    {
        cout << "No challans to appeal." << endl;
        return;
    }

    cout << "\n--- Appeal Challan ---" << endl;
    cout << "Last issued challan:" << endl;
    Challan top = stack.Top();
    top.display();

    cout << "Confirm appeal? ( 1 = Yes, 0 = No ): ";
    int confirm;
    cin >> confirm;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        confirm = 0;
    }
    if(confirm == 1)
    {
        Challan c = stack.pop();
        tree.deleteChallan(c.challanId);
        queue.removeByID(c.challanId);
        cout << "Challan " << c.challanId << " appealed and removed." << endl;
    }
    else
    {
        cout << "Appeal cancelled." << endl;
    }
}

void viewUnpaidChallans(Queue& q)
{
    q.display();
}

#endif