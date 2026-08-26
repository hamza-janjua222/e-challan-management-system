#include "AVLTree.h"
using namespace std;

AVLTree::AVLTree()
{ 
	root = NULL;
}
int AVLTree::height(AVLNode* node)
{
	if (node == NULL) 
	{
		return 0;
	}
	else 
	{
		return node->height;
	}
}
int AVLTree::getBalance(AVLNode* node) 
{
	if (node == NULL)
	{
		return 0;
	}
	else
	{
		return height(node->left) - height(node->right);
	}
}

AVLNode* AVLTree::RotateRight(AVLNode* y) 
{
	AVLNode* x = y->left;
	AVLNode* t2 = x->right;

	x->right = y;
	y->left = t2;

	y->height = 1 + max(height(y->left), height(y->right));
	x->height = 1 + max(height(x->left), height(x->right));

	return x;
}

AVLNode* AVLTree::RotateLeft(AVLNode* x) 
{
	AVLNode* y = x->right;
	AVLNode* t2 = y->left;

	y->left = x;
	x->right = t2;

	x->height = 1 + max(height(x->left), height(x->right));
	y->height = 1 + max(height(y->left), height(y->right));

	return y;
}

AVLNode* AVLTree::Insert(AVLNode* node, Challan challan)
{
	if (node == NULL)
	{
		return new AVLNode(challan);
	}
	else if (challan.fineAmount < node->data.fineAmount) 
	{
		node->left = Insert(node->left, challan);
	}
	else 
	{
		node->right = Insert(node->right, challan);
	}

	node->height = 1 + max(height(node->left), height(node->right));
	int balance = getBalance(node);

	if (balance > 1 && challan.fineAmount < node->left->data.fineAmount) 
	{
		return RotateRight(node);
	}
	if (balance > 1 && challan.fineAmount >= node->left->data.fineAmount)
	{
		node->left = RotateLeft(node->left);
		return RotateRight(node);
	}
	if (balance < -1 && challan.fineAmount >= node->right->data.fineAmount) 
	{
		return RotateLeft(node);
	}
	if (balance < -1 && challan.fineAmount < node->right->data.fineAmount)
	{
		node->right = RotateRight(node->right);
		return RotateLeft(node);
	}

	return node;
}

void AVLTree::insert(Challan challan)
{
	root = Insert(root, challan);
	cout << "Challan " << challan.challanId << " inserted." << endl;
}
void AVLTree::Inorder(AVLNode* node) // to display the challans from minimum fine to maximum fine
{
	if (node == NULL)
	{
		return;
	}
	Inorder(node->left);
	node->data.display();
	Inorder(node->right);
}
void AVLTree::display() 
{
	if (root == NULL) 
	{
		cout << "No challans found!" << endl;
		return;
	}
	else 
	{
		cout << "\nAll Challans (Sorted by Fine Amount)" << endl;
		cout << "--------------------------" << endl;
		Inorder(root);
		cout << "--------------------------" << endl;
	}
}
void AVLTree::findRange(AVLNode* node, int minFine,int maxFine) // to find and display challans with fine
	// amount between minFine and maxFine
{
	if (node == NULL) 
	{
		return;
	}
	if (node->data.fineAmount >minFine) 
	{
		findRange(node->left, minFine, maxFine);
	}
	if (node->data.fineAmount >= minFine && node->data.fineAmount <= maxFine) 
	{
		node->data.display();
	}
	if (node->data.fineAmount < maxFine) 
	{
		findRange(node->right, minFine, maxFine);
	}
}
void AVLTree::searchRange(int minFine, int maxFine) 
{
	cout << "\nChallans with Fine between " << minFine << " and " << maxFine
		<< endl;
	cout << "--------------------------" << endl;
	findRange(root, minFine, maxFine);
	cout << "--------------------------" << endl;
}
AVLNode* AVLTree::FindMin(AVLNode* node)
{
	if (node == NULL) 
	{
		return NULL;
	}
	while (node->left != NULL) 
	{
		node = node->left;
	}
	return node;
}
AVLNode* AVLTree::FindMax(AVLNode* node)
{
	if (node == NULL)
	{
		return NULL;
	}
	while (node->right != NULL) 
	{
		node = node->right;
	}
	return node;
}
void AVLTree::displayMin() 
{
	AVLNode* node = FindMin(root);
	if (node == NULL) 
	{
		cout << "No challans found!" << endl;
	}
	else
	{
		cout << "\nCheapest Fine : " << endl;
		node->data.display();
	}
}
void AVLTree::displayMax() 
{
	AVLNode* node = FindMax(root);
	if (node == NULL) 
	{
		cout << "No challans found!" << endl;
	}
	else 
	{
		cout << "\nMost Expensive Fine : " << endl;
		node->data.display();
	}
}
int AVLTree::findFineByID(AVLNode* node, int challanId)
{
	if (node == NULL) 
	{
		return -1; // Return -1 if not found
	}
	if (node->data.challanId == challanId) 
	{
		return node->data.fineAmount;
	}
	int left = findFineByID(node->left, challanId);

	if (left != -1) // If found in left subtree, return the fine amount
	{
		return left;
	}
	else 
	{
		return findFineByID(node->right, challanId); // Otherwise, search in right subtree
	}
}
AVLNode* AVLTree::DeleteByIDandFine(AVLNode* node, int fineAmount,int challanId)
{
	if (node == NULL) 
	{
		return node;
	}
	else if (fineAmount < node->data.fineAmount) 
	{
		node->left = DeleteByIDandFine(node->left, fineAmount, challanId);
	}
	else if (fineAmount > node->data.fineAmount) 
	{
		node->right = DeleteByIDandFine(node->right, fineAmount, challanId);
	}
	else
	{
		if (node->data.challanId == challanId) 
		{
			if (node->left == NULL)
			{
				AVLNode* temp = node->right;
				delete node;
				return temp;
			}
			else if (node->right == NULL) 
			{
				AVLNode* temp = node->left;
				delete node;
				return temp;
			}
			else 
			{
				AVLNode* temp = FindMin(node->right);
				node->data = temp->data;
				node->right = DeleteByIDandFine(node->right, temp->data.fineAmount,temp->data.challanId);
			}
		}
		else
		{
			node->right = DeleteByIDandFine(node->right, fineAmount, challanId);
		}
	}

	if (node == NULL) // If the tree had only one node then return
	{
		return node;
	}

	node->height = 1 + max(height(node->left), height(node->right));
	int balance = getBalance(node);

	if (balance > 1 && getBalance(node->left) >= 0)
	{
		return RotateRight(node);
	}
	if (balance > 1 && getBalance(node->left) < 0) 
	{
		node->left = RotateLeft(node->left);
		return RotateRight(node);
	}
	if (balance < -1 && getBalance(node->right) <= 0) 
	{
		return RotateLeft(node);
	}
	if (balance < -1 && getBalance(node->right) > 0) 
	{
		node->right = RotateRight(node->right);
		return RotateLeft(node);
	}

	return node;
}

void AVLTree::deleteChallan(int challanId) 
{
	int fine = findFineByID(root, challanId);
	if (fine == -1) 
	{
		cout << "Challan " << challanId << " not found!" << endl;
		return;
	}
	root = DeleteByIDandFine(root, fine, challanId);
	cout << "Challan " << challanId << " deleted." << endl;
}

void AVLTree::updateStatus(AVLNode* node, int challanId, string newStatus) // appeal challan fix , was displaying a paid challan Unpaid.
{
	if (node == NULL)
	{
		return;
	}
	if (node->data.challanId == challanId)
	{
		node->data.status = newStatus;
	}
	updateStatus(node->left, challanId, newStatus);
	updateStatus(node->right, challanId, newStatus);
}

void AVLTree::destroyTree(AVLNode* node)
{
	if (node != NULL)
	{
		destroyTree(node->left);
		destroyTree(node->right);
		delete node;
	}
}
AVLTree::~AVLTree()
{
	destroyTree(root);
	root = NULL;
}