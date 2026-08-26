#ifndef SEARCHFILTER_H
#define SEARCHFILTER_H

#include <iostream>
#include <string>
#include "../structures/AVLTree.h"
#include "../structures/HashTable.h"
using namespace std;

void searchByRange(AVLTree& tree)
{
    int minFine, maxFine;
    cout << "\n--- Search by Fine Range ---" << endl;
    cout << "Fine Ranges     : 500 | 1000 | 1500 | 2000 | 3000" << endl;
    cout << "Enter Minimum Fine : ";
    cin >> minFine;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return;
    }
    cout << "Enter Maximum Fine : ";
    cin >> maxFine;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        return;
    }
    tree.searchRange(minFine, maxFine);
}

void findMinMaxFine(AVLTree& tree)
{
    cout << "\n--- Min / Max Fine ---" << endl;
    tree.displayMin();
    tree.displayMax();
}

void filterByCity(HashTable& hashtable)
{
    string city;
    cin.ignore();
    cout << "\n--- Filter by City ---"     << endl;
    cout << "Available Cities:"            << endl;
    cout << "  1. Islamabad"              << endl;
    cout << "  2. Rawalpindi"             << endl;
    cout << "  3. Lahore"                 << endl;
    cout << "  4. Karachi"               << endl;
    cout << "Enter City : ";
    getline(cin, city);

    cout << "\nVehicles in " << city << endl;
    cout << "--------------------------" << endl;

    bool found = false;

    for(int i = 0; i < arrSize; i++)
    {
        if(hashtable.state[i] == FULL && hashtable.VehicleList[i].city == city)
        {
            hashtable.VehicleList[i].displaySummary();
            found = true;
        }
    }

    if(!found)
    {
        cout << "No vehicles found in " << city << endl;
    }

    cout << "--------------------------" << endl;
}

bool filterZoneHelper(AVLNode* node, string zoneName, bool found)
{
    if(node == NULL)
    {
        return found;
    }
    else
    {
    found = filterZoneHelper(node->left, zoneName, found);
    if(node->data.location == zoneName)
    {
        node->data.display();
        found = true;
    }
    found = filterZoneHelper(node->right, zoneName, found);
    return found;
    }
}

void filterByZone(AVLTree& tree)
{
    string zoneName;
    cin.ignore();
    cout << "\n--- Filter by Zone ---" << endl;
    cout << "Available Zones : F-6 | G-9 | I-8 | I-10 | Blue Area | Saddar" << endl;
    cout << "Enter Zone Name : ";
    getline(cin, zoneName);

    cout << "\nChallans issued in " << zoneName << endl;
    cout << "--------------------------" << endl;

    bool found = false;
    found = filterZoneHelper(tree.root, zoneName, found);

    if(!found)
    {
        cout << "No challans found in " << zoneName << endl;
    }

    cout << "--------------------------" << endl;
}
#endif