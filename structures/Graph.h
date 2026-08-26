#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
using namespace std;

const int maxZones = 20;

struct AdjZone
{
    int      zoneIndex;
    AdjZone* next;
    AdjZone(int index)
    {
        zoneIndex = index;
        next      = NULL;
    }
};
struct Zone
{
    string   name;
    int      violationCount;
    AdjZone* head;
    Zone()
    {
        name           = "";
        violationCount = 0;
        head           = NULL;
    }
};
class Graph
{
public:
    Zone zones[maxZones];
    int  zoneCount;

    Graph();
    ~Graph();
    int    addNewZone(string name);
    int    findZone(string name);
    void   addEdge(string zone1, string zone2);
    void   addViolation(string zoneName);
    void   displayZones();
    void   displayNeighbors(string zoneName);
    void   bfs(string startZone);
    string getHotspot();
};

#endif