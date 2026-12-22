#include <iostream>
using namespace std;

// node used in the priority queue linked list
struct PQNode
{
	unsigned char ch;
	long long freq;
	PQNode* next;

	PQNode(unsigned char c = '\0', long long f = 0)
	{
		ch = c;
		freq = f;
		next = nullptr;
	}
};

// Priority queue as a sorted linked list (smallest freq first)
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

	// Frees all remaining PQNode elements in the queue
	~PriorityQueue()
	{
		while (header != nullptr)
		{
			PQNode* tmp = header;
			header = header->next;
			delete tmp;
		}
	}

	bool isEmpty() const
	{
		return (header == nullptr);
	}

	int getSize() const
	{
		return count;
	}

	// Sorted insert: keep the list ascending by frequency
	void Enqueue(unsigned char c, long long f)
	{
		PQNode* tmp = new PQNode(c, f);

		// Goes at the front if the queue is empty or this node is the smallest
		if (header == nullptr || f < header->freq)
		{
			tmp->next = header;
			header = tmp;
			count++;
			return;
		}

		// Otherwise walk until we find where it belongs
		PQNode* it = header;
		while (it->next != nullptr && it->next->freq <= f)
		{
			it = it->next;
		}

		tmp->next = it->next;
		it->next = tmp;
		count++;
	}

	// The smallest node is always at the front, so this is O(1)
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

	void Display() const
	{
		PQNode* it = header;
		while (it != nullptr)
		{
			if (it->ch == ' ')
				cout << "[Space]";
			else if (it->ch == '\n')
				cout << "\\n";
			else if (it->ch == '\r')
				cout << "\\r";
			else if (it->ch == '\t')
				cout << "\\t";
			else
				cout << it->ch;

			cout << ":" << it->freq << " -> ";
			it = it->next;
		}
		cout << "NULL\n";
	}
};