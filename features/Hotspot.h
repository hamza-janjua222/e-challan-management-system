#ifndef HOTSPOT_H
#define HOTSPOT_H

#include <iostream>
#include <string>
#include "../structures/Graph.h"
using namespace std;

void displayAllZones(Graph& graph)
{
	graph.displayZones();
}

void findHotspot(Graph& graph)
{
	cout << "\n--- Hotspot Zone ---" << endl;
	string hotspot = graph.getHotspot();
	cout << "Zone with most violations: " << hotspot << endl;
}

void runBFS(Graph& graph)
{
	string zoneName;
	cout << "\n--- BFS Zone Analysis ---" << endl;
	cout << "Available Zones : F-6 | G-9 | I-8 | I-10 | Blue Area | Saddar" << endl;
	cin.ignore();
	cout << "Enter Zone Name : ";
	getline(cin, zoneName);

	// This will display the zone and all its reachable neighbors along with their violation counts
	graph.bfs(zoneName);
}

void displayNeighbors(Graph& graph)
{
	string zoneName;
	cin.ignore();
	cout << "\n--- Zone Neighbors ---" << endl;
	cout << "Available Zones : F-6 | G-9 | I-8 | I-10 | Blue Area | Saddar" << endl;
	cout << "Enter Zone Name : ";
	getline(cin, zoneName);

	if (zoneName.empty())
	{
		cout << "Zone name cannot be empty." << endl;
		return;
	}
	// This will display all neighboring zones of the given zone
	graph.displayNeighbors(zoneName);
}

#endif