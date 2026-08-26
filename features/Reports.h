#ifndef REPORTS_H
#define REPORTS_H

#include <iostream>
#include <string>
#include "../structures/HashTable.h"
#include "../structures/AVLTree.h"
#include "../structures/Queue.h"
#include "../structures/Graph.h"
using namespace std;


int countNodes(AVLNode* node)//count total challans in the AVL tree
{
	if (node == NULL)
	{
		return 0;
	}
	return 1 + countNodes(node->left) + countNodes(node->right);
}

int countUnpaid(AVLNode* node)
{
	if (node == NULL)
	{
		return 0;
	}
	int count = 0;
	if (node->data.status == "Unpaid")
	{
		count = 1;
	}
	return count + countUnpaid(node->left) + countUnpaid(node->right);
}

int totalFines(AVLNode* node)
{
	if (node == NULL)
	{
		return 0;
	}
	return node->data.fineAmount + totalFines(node->left) + totalFines(node->right);
}

void generateReport(HashTable& hashtable, AVLTree& tree, Queue& queue, Graph& graph)
{
	cout << "\n========== E-CHALLAN REPORT ==========" << endl;

	// Total registered vehicles
	int vehicleCount = 0;
	int blacklisted = 0;
	for (int i = 0; i < arrSize; i++)
	{
		if (hashtable.state[i] == FULL)
		{
			vehicleCount++;
			if (hashtable.VehicleList[i].isBlacklisted) 
			{
				blacklisted++;
			}
		}
	}
	cout << "Total Vehicles     : " << vehicleCount << endl;
	cout << "Blacklisted        : " << blacklisted << endl;

	// Total challans
	int total = countNodes(tree.root);
	int unpaid = countUnpaid(tree.root);
	int paid = total - unpaid;
	int revenue = totalFines(tree.root);

	cout << "Total Challans     : " << total << endl;
	cout << "Paid Challans      : " << paid << endl;
	cout << "Unpaid Challans    : " << unpaid << endl;
	cout << "Total Fines (PKR)  : " << revenue << endl;
	string hotspotName = graph.getHotspot();
	int hotspotVoilations = 0;
	if (hotspotName != "No zones found.")
	{
		int index = graph.findZone(hotspotName);
		if (index != -1)
		{
			hotspotVoilations = graph.zones[index].violationCount;
		}
	}
	cout << "Hotspot Zone       : " << hotspotName << " ( " <<hotspotVoilations << " Voilations )"<<endl;

	cout << "======================================" << endl;
}

#endif