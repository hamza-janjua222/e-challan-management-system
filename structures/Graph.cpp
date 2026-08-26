#include "Graph.h"
using namespace std;

Graph::Graph()
{
    zoneCount = 0;
}
int Graph::addNewZone(string name) // Add new zone
{
    if(zoneCount >=maxZones) 
    {
        cout << "Max zones reached." << endl;
        return -1;
    }
    zones[zoneCount].name           = name;
    zones[zoneCount].violationCount = 0;
    zones[zoneCount].head           = NULL;
    zoneCount++;
    return zoneCount - 1;
}
int Graph::findZone(string name) //find zone
{
    for(int i = 0; i < zoneCount; i++)
    {
        if(zones[i].name == name)
        {
            return i;
        }
    }
    return -1;
}
void Graph::addEdge(string zone1, string zone2)
{
    int i = findZone(zone1);
    int j = findZone(zone2);
    if(i == -1 || j == -1)
    {
        cout << "Zone not found." << endl;
        return;
    }
    AdjZone* newNode1  = new AdjZone(j);   // Add zone2 to zone1's adjacency list
    newNode1->next     = zones[i].head;
    zones[i].head      = newNode1;

    AdjZone* newNode2  = new AdjZone(i);      // Add zone1 to zone2's adjacency list
    newNode2->next     = zones[j].head;
    zones[j].head      = newNode2;
}
void Graph::addViolation(string zoneName)
{
    int i = findZone(zoneName);
    if(i == -1)
    {
        cout << "Zone not found." << endl;
        return;
    }
    else
    {
        zones[i].violationCount++;
    }
}
void Graph::displayZones()
{
    cout << "\nAll Zones" << endl;
    cout << "--------------------------" << endl;
    for(int i = 0; i < zoneCount; i++)
    {
        cout << zones[i].name << " | Violations: " << zones[i].violationCount << endl;
    }
    cout << "--------------------------" << endl;
}
void Graph::displayNeighbors(string zoneName)
{
    int i = findZone(zoneName);
    if(i == -1)
    {
        cout << "Zone not found." << endl;
        return;
    }
    cout << "\nNeighbors of " << zoneName << ":" << endl;
    cout << "--------------------------" << endl;
    AdjZone* temp = zones[i].head;
    if(temp == NULL)
    {
        cout << "No neighbors." << endl;
    }
    else
    {
        while(temp != NULL)
        {
            cout << zones[temp->zoneIndex].name << endl;
            cout << " Voilations : " << zones[temp->zoneIndex].violationCount << endl;
            temp = temp->next;
        }
    }
    cout << "--------------------------" << endl;
}
void Graph::bfs(string startZone)//To find all zones reachable from startZone and display their violation counts
{
    int start = findZone(startZone);
    if(start == -1)
    {
        cout << "Zone not found." << endl;
        return;
    }
    bool visited[maxZones];
    for(int i = 0; i < maxZones; i++)
    {
        visited[i] = false;
    }
    int queue[maxZones];      // Simple queue implementation using array
    int front = 0;
    int rear  = 0;
    queue[rear] = start;     // Enqueue starting zone
    rear++;
    visited[start] = true;
    cout << "\nBFS from " << startZone << ":" << endl;
    cout << "--------------------------" << endl;
    while(front < rear)
    {
        int current = queue[front];  // Dequeue
        front++;
        cout << zones[current].name << " | Violations: " << zones[current].violationCount << endl;
        AdjZone* temp = zones[current].head;  // Enqueue all unvisited neighbors
        while(temp != NULL)
        {
            if(!visited[temp->zoneIndex])
            {
                visited[temp->zoneIndex] = true;
                queue[rear] = temp->zoneIndex;
                rear++;
            }
            temp = temp->next;
        }
    }
    cout << "--------------------------" << endl;
}
string Graph::getHotspot()
{
    if(zoneCount == 0)
    {
        return "No zones found.";
    }
    int maxIndex = 0;
    for(int i = 1; i < zoneCount; i++)
    {
        if(zones[i].violationCount > zones[maxIndex].violationCount)
        {
            maxIndex = i;
        }
    }
    if (zones[maxIndex].violationCount == 0)
    {
        return "None";
    }
    return zones[maxIndex].name;
}
Graph::~Graph()
{
    for (int i = 0; i < zoneCount; i++)
    {
        AdjZone* temp = zones[i].head;
        while (temp != NULL)
        {
            AdjZone* next = temp->next;
            delete temp;
            temp = next;
        }
        zones[i].head = NULL;
    }
}