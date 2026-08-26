#ifndef AVLTREE_H
#define AVLTREE_H

#include "../objects/Challan.h"
#include <iostream>
#include <string>

using namespace std;

struct AVLNode 
{
	Challan data;
	AVLNode* left;
	AVLNode* right;
	int height;

	AVLNode(Challan challan) 
	{
		data = challan;
		left = right = NULL;
		height = 1;
	}
};

class AVLTree 
{
public:
	AVLNode* root;

	AVLTree();
	~AVLTree();
	void destroyTree(AVLNode* node);

	int height(AVLNode* node);
	int getBalance(AVLNode* node);
	AVLNode* RotateRight(AVLNode* y);
	AVLNode* RotateLeft(AVLNode* x);

	AVLNode* Insert(AVLNode* node, Challan challan);
	void insert(Challan challan); // calls Insert and updates root

	void Inorder(AVLNode* node);
	void display();
	// challan search by fine range
	void findRange(AVLNode* node, int minFine, int maxFine);
	void searchRange(int minFine, int maxFine);

	AVLNode* FindMin(AVLNode* node);
	AVLNode* FindMax(AVLNode* node);
	void displayMin();
	void displayMax();

	int findFineByID(AVLNode* node, int challanId);
	AVLNode* DeleteByIDandFine(AVLNode* node, int fineAmount, int challanId);
	void deleteChallan(int challanId); // Calls Delete and updates root
	void updateStatus(AVLNode* node, int challanId, string newStatus);  // appeal challan fix , was displaying a paid challan Unpaid.
};

#endif