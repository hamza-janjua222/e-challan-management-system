#include <iostream>
#include <string>
#include "objects/Vehicle.h"
#include "objects/Challan.h"
#include "features/ChallanOps.h"
#include "features/Hotspot.h"
#include "features/Reports.h"
#include "features/SearchFilter.h"
#include "features/VehicleMgmt.h"
#include "structures/AVLTree.h"
#include "structures/Graph.h"
#include "structures/HashTable.h"
#include "structures/LinkedList.h"
#include "structures/Queue.h"
#include "structures/Stack.h"

using namespace std;

void initializeZones(Graph& graph)
{
	graph.addNewZone("F-6");
	graph.addNewZone("G-9");
	graph.addNewZone("I-8");
	graph.addNewZone("I-10");
	graph.addNewZone("Blue Area");
	graph.addNewZone("Saddar");

	graph.addEdge("F-6", "Blue Area");
	graph.addEdge("F-6", "G-9");
	graph.addEdge("G-9", "I-8");
	graph.addEdge("I-8", "I-10");
	graph.addEdge("Blue Area", "Saddar");
}

void populateTestData(HashTable& hashtable, AVLTree& tree, Queue& queue, Stack& stack, Graph& graph) {
	// 1. Register Vehicles (Covering different cities, types, and conditions)
	hashtable.insertVehicle(Vehicle("ABC-123", "John Doe", "Islamabad", "Car", "Corolla", 2015));
	hashtable.insertVehicle(Vehicle("XYZ-789", "Jane Smith", "Rawalpindi", "Bike", "Honda", 2020));
	hashtable.insertVehicle(Vehicle("LMN-456", "Ali Khan", "Lahore", "Truck", "Hino", 2010));
	hashtable.insertVehicle(Vehicle("DEF-001", "Sara Ahmed", "Karachi", "Bus", "Toyota", 2018));
	hashtable.insertVehicle(Vehicle("GHI-222", "Usman", "Islamabad", "Rickshaw", "Sazgar", 2021));
	hashtable.insertVehicle(Vehicle("BLK-999", "Bad Driver", "Islamabad", "Car", "Civic", 2022));

	// Helper lambda to seamlessly mimic issueChallan & payChallan logic without cin interruptions
	auto addTestChallan = [&](string regNo, string violation, string date, string zoneName, bool isPaid) {
		Vehicle* vehicle = hashtable.searchVehicle(regNo);
		if (vehicle == NULL) return;

		nextChallanId++;
		string status = isPaid ? "Paid" : "Unpaid";
		Challan challan(nextChallanId, regNo, violation, status, date, zoneName);

		tree.insert(challan);

		if (vehicle->historyHead == NULL) {
			vehicle->historyHead = new LinkedList();
		}
		vehicle->historyHead->insertAtFront(challan);

		if (!isPaid) {
			queue.enqueue(challan); // Only unpaid challans go into the queue
		}
		stack.push(challan); // All recent challans can go into the stack to view/appeal
		graph.addViolation(zoneName);

		vehicle->violationCount++;
		if (vehicle->violationCount >= BLACKLIST_THRESHOLD) {
			vehicle->isBlacklisted = true;
		}
		};

	// 2. Issue Challans (Covering different scenarios & zones)

	// Normal unpaid challans
	addTestChallan("ABC-123", "Signal Break", "01-05-2026", "F-6", false);
	addTestChallan("ABC-123", "Over Speed", "05-05-2026", "Blue Area", false);

	// A challan that has already been resolved/paid
	addTestChallan("XYZ-789", "No Helmet", "10-04-2026", "G-9", true);

	// Mixed status history for a single vehicle
	addTestChallan("LMN-456", "Wrong Parking", "12-05-2026", "I-8", false);
	addTestChallan("LMN-456", "Signal Break", "15-05-2026", "Saddar", true);

	// Edge cases mapping for Find Min / Max Fine 
	addTestChallan("GHI-222", "Other", "18-05-2026", "Saddar", false);         // Fine 500 (Min Fine)
	addTestChallan("DEF-001", "Over Speed", "19-05-2026", "Blue Area", false); // Fine 3000 (Max Fine)

	// Triggering Blacklist feature (requires exactly 5 violations)
	addTestChallan("BLK-999", "Over Speed", "01-01-2026", "F-6", false);
	addTestChallan("BLK-999", "Signal Break", "15-02-2026", "G-9", false);
	addTestChallan("BLK-999", "Wrong Parking", "20-03-2026", "I-8", false);
	addTestChallan("BLK-999", "No Helmet", "10-04-2026", "I-10", false);
	addTestChallan("BLK-999", "Over Speed", "05-05-2026", "Blue Area", false); // 5th offense -> Blacklisted!

	cout << "\n[System] Test data loaded successfully! 6 Vehicles and 12 Challans created.\n";
}


int main()
{
	HashTable hashtable;
	AVLTree tree;
	Queue queue;
	Stack stack;
	Graph graph;

	initializeZones(graph);
	populateTestData(hashtable, tree, queue, stack, graph);
	int choice;

	do
	{
		cout << endl;
		cout << "||========================================||" << endl;
		cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
		cout << "||========================================||" << endl;
		cout << "||              -> MENU <-                ||" << endl;
		cout << "||========================================||" << endl;
		cout << "||  1. Vehicle Management                 ||" << endl;
		cout << "||  2. Challan Operations                 ||" << endl;
		cout << "||  3. Search & Filter                    ||" << endl;
		cout << "||  4. Hotspot Analysis                   ||" << endl;
		cout << "||  5. Generate Report                    ||" << endl;
		cout << "||========================================||" << endl;
		cout << "||               0. Exit                  ||" << endl;
		cout << "||========================================||" << endl;
		cout << "Enter choice : ";
		cin >> choice;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Invalid input. Please enter a number." << endl;
			choice = -1;
			continue;
		}
		if (choice == 1)
		{
			int subChoice;
			cout << endl;
			cout << "||========================================||" << endl;
			cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||         -> VEHICLE MANAGEMENT <-       ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||  1. Register Vehicle                   ||" << endl;
			cout << "||  2. Search Vehicle                     ||" << endl;
			cout << "||  3. Delete Vehicle                     ||" << endl;
			cout << "||  4. Display All Vehicles               ||" << endl;
			cout << "||  5. View Vehicle History               ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||               0. Back                  ||" << endl;
			cout << "||========================================||" << endl;
			cout << "Enter choice : ";
			cin >> subChoice;

			if (cin.fail())
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input. Please enter a number." << endl;
				continue;
			}
			if (subChoice == 1)
			{
				registerVehicle(hashtable);
			}
			else if (subChoice == 2)
			{
				searchVehicle(hashtable);
			}
			else if (subChoice == 3)
			{
				deleteVehicle(hashtable);
			}
			else if (subChoice == 4)
			{
				displayAllVehicles(hashtable);
			}
			else if (subChoice == 5)
			{
				viewVehicleHistory(hashtable);
			}
			else if (subChoice == 0)
			{
				// go back to main menu
			}
			else
			{
				cout << "Invalid choice." << endl;
			}
		}
		else if (choice == 2)
		{
			int subChoice;
			cout << endl;
			cout << "||========================================||" << endl;
			cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||         -> CHALLAN OPERATIONS <-       ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||  1. Issue Challan                      ||" << endl;
			cout << "||  2. Pay Challan                        ||" << endl;
			cout << "||  3. Appeal Challan                     ||" << endl;
			cout << "||  4. View Unpaid Challans               ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||               0. Back                  ||" << endl;
			cout << "||========================================||" << endl;
			cout << "Enter choice : ";
			cin >> subChoice;

			if (cin.fail()) //string fix
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input. Please enter a number." << endl;
				continue;
			}
			if (subChoice == 1)
			{
				issueChallan(hashtable, tree, queue, stack, graph);
			}
			else if (subChoice == 2)
			{
				payChallan(hashtable, tree, queue,stack);
			}
			else if (subChoice == 3)
			{
				appealChallan(tree, queue, stack);
			}
			else if (subChoice == 4)
			{
				viewUnpaidChallans(queue);
			}
			else if (subChoice == 0)
			{
				// go back to main menu
			}
			else
			{
				cout << "Invalid choice." << endl;
			}
		}
		else if (choice == 3)
		{
			int subChoice;
			cout << endl;
			cout << "||========================================||" << endl;
			cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||         -> SEARCH & FILTER <-          ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||  1. Search by Fine Range               ||" << endl;
			cout << "||  2. Find Min / Max Fine                ||" << endl;
			cout << "||  3. Filter by City(Registered Vehicles)||" << endl;
			cout << "||  4. Filter by Zone(Issued Challans)    ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||               0. Back                  ||" << endl;
			cout << "||========================================||" << endl;
			cout << "Enter choice : ";
			cin >> subChoice;

			if (cin.fail()) //string fix
			{
				cin.clear();
				cin.ignore(10000, '\n');
				return -1;
			}
			if (subChoice == 1)
			{
				searchByRange(tree);
			}
			else if (subChoice == 2)
			{
				findMinMaxFine(tree);
			}
			else if (subChoice == 3)
			{
				filterByCity(hashtable);
			}
			else if (subChoice == 4)
			{
				filterByZone(tree);
			}
			else if (subChoice == 0)
			{
				// go back to main menu
			}
			else
			{
				cout << "Invalid choice." << endl;
			}
		}
		else if (choice == 4)
		{
			int subChoice;
			cout << endl;
			cout << "||========================================||" << endl;
			cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||          -> HOTSPOT ANALYSIS <-        ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||  1. Display All Zones                  ||" << endl;
			cout << "||  2. Find Hotspot Zone                  ||" << endl;
			cout << "||  3. BFS Zone Analysis                  ||" << endl;
			cout << "||  4. Display Zone Neighbors             ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||               0. Back                  ||" << endl;
			cout << "||========================================||" << endl;
			cout << "Enter choice : ";
			cin >> subChoice;

			if (cin.fail()) //string fix
			{
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input. Please enter a number." << endl;
				continue;
			}
			if (subChoice == 1)
			{
				displayAllZones(graph);
			}
			else if (subChoice == 2)
			{
				findHotspot(graph);
			}
			else if (subChoice == 3)
			{
				runBFS(graph);
			}
			else if (subChoice == 4)
			{
				displayNeighbors(graph);
			}
			else if (subChoice == 0)
			{
				// go back to main menu
			}
			else
			{
				cout << "Invalid choice." << endl;
			}
		}
		else if (choice == 5)
		{
			generateReport(hashtable, tree, queue, graph);
		}
		else if (choice == 0)
		{
			cout << endl;
			cout << "||========================================||" << endl;
			cout << "||    -> E-CHALLAN MANAGEMENT SYSTEM <-   ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||        THANK YOU FOR USING CMS         ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||           Project Lead    :            ||" << endl;
			cout << "||                                        ||" << endl;
			cout << "||  Hamza Mobin Janjua   - 01-135251-011  ||" << endl;
			cout << "||                                        ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||  Submitted To : Ms.SANEEHA AAMIR       ||" << endl;
			cout << "||  Course : Data Structures & Algorithms ||" << endl;
			cout << "||========================================||" << endl;
			cout << "||          PROGRAM TERMINATED            ||" << endl;
			cout << "||========================================||" << endl;
		}
		else
		{
			cout << "Invalid choice." << endl;
		}

	} while (choice != 0);

	return 0;
}
