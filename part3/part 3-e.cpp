#include <iostream>
using namespace std;

struct PQNode
{
	unsigned char ch;
	long long freq;
	bool isLeaf;
	PQNode* left;
	PQNode* right;
	PQNode* next;
	PQNode(unsigned char c = '\0', long long f = 0, bool leaf = true)
	{
		ch = c;
		freq = f;
		isLeaf = leaf;
		left = nullptr;
		right = nullptr;
		next = nullptr;
	}
};
// Minimal PriorityQueue interface for standalone testing
class PriorityQueue
{
private:
	PQNode* header;
	int count;

public:
	PriorityQueue()
	{
		header = nullptr;
		count = 0;
	}
	bool isEmpty() const
	{
		return (header == nullptr);
	}
	int getSize() const
	{
		return count;
	}
	void Enqueue(PQNode* n)
	{
		if (n == nullptr)
			return;

		n->next = nullptr;
		if (header == nullptr || n->freq < header->freq)
		{
			n->next = header;
			header = n;
			count++;
			return;
		}

		PQNode* it = header;
		while (it->next != nullptr && it->next->freq <= n->freq)
		{
			it = it->next;
		}

		n->next = it->next;
		it->next = n;
		count++;
	}

	PQNode* Dequeue()
	{
		if (header == nullptr)
			return nullptr;

		PQNode* minNode = header;
		header = header->next;
		minNode->next = nullptr;
		count--;

		return minNode;
	}
};
// Part 3-e: keep merging until one tree remains
PQNode* buildHuffmanTree(PriorityQueue& pq)
{
	if (pq.isEmpty())
		return nullptr;
	// A file with one unique char gives count == 1, so the loop is skipped
	while (pq.getSize() > 1)
	{
		// Step 3-b: take the two lowest-frequency nodes
		PQNode* left = pq.Dequeue();
		PQNode* right = pq.Dequeue();

		// Step 3-c: build an internal parent (isLeaf = false)
		PQNode* parent = new PQNode('\0', left->freq + right->freq, false);
		parent->left = left;
		parent->right = right;

		// Step 3-d: put the parent back in its sorted position
		pq.Enqueue(parent);
	}
	return pq.Dequeue();
}
// Post-order free used only in this test
void destroyTree(PQNode* root)
{
	if (root == nullptr)
		return;

	destroyTree(root->left);
	destroyTree(root->right);
	delete root;
}
// test for Part 3-e
int main()
{
	PriorityQueue pq;
	// Total freq = 5 + 2 + 9 + 1 = 17
	pq.Enqueue(new PQNode('a', 5, true));
	pq.Enqueue(new PQNode('b', 2, true));
	pq.Enqueue(new PQNode('c', 9, true));
	pq.Enqueue(new PQNode('d', 1, true));

	PQNode* root = buildHuffmanTree(pq);

	if (root != nullptr)
	{
		cout << "Huffman Tree built successfully!\n";
		cout << "Root Frequency (Total): " << root->freq << "\n";
		cout << "Is Root Leaf: " << (root->isLeaf ? "Yes" : "No") << "\n";
		cout << "Queue empty after build: " << (pq.isEmpty() ? "Yes" : "No") << "\n";
	}
	destroyTree(root);
	return 0;
}