//-------------------------------------------------------------
// [PART 3a] a list node that carries a Huffman (sub)tree
// It is a PQNode (so the LinkedList accepts it) plus a pointer to the tree
//-------------------------------------------------------------
struct TreePQNode : public PQNode
{
	HuffmanNode* tree;

	TreePQNode(HuffmanNode* t)
	{
		ch = t->ch;
		freq = static_cast<long long>(t->freq);
		tree = t;
	}
};

class HuffmanTree
{
private:
	HuffmanNode* root;

	//Helper Functions:
	//[PART 3a helper] deletes the whole tree (so no memory is wasted)
	void destroyTree(HuffmanNode* recNode)
	{
		if (recNode == nullptr)
			return;
		destroyTree(recNode->left);
		destroyTree(recNode->right);
		delete recNode;
	}

	//[PART 3a helper] puts a tree in the sorted list
	void InsertTree(LinkedList& list, HuffmanNode* t)
	{
		list.InsertSorted(new TreePQNode(t));
	}

	//[PART 3a helper] removes the smallest node from the sorted list and gives back its tree
	HuffmanNode* RemoveSmallest(LinkedList& list)
	{
		PQNode* n = list.RemoveFirst();
		if (n == nullptr)
			return nullptr;

		TreePQNode* tn = static_cast<TreePQNode*>(n);
		HuffmanNode* t = tn->tree;
		delete tn;
		return t;
	}
public:
	HuffmanTree()
	{
		root = nullptr;
	}
	~HuffmanTree()
	{
		destroyTree(root);
	}

	//[PART 3a - covers 3b, 3c, 3d, 3e, 3f too] builds the Huffman tree
	//Building the Huffman tree from the frequency table
	void BuildTree(FrequencyTable& table)
	{
		destroyTree(root);
		root = nullptr;

		LinkedList list;	//sorted linked list (smallest frequency first)

		//Step 1 [PART 3a]: create a leaf for every character that appears and insert it in the list
		for (int i = 0; i < 256; i++)
		{
			unsigned char c = static_cast<unsigned char>(i);
			unsigned long long f = table.GetFrequency(c);
			if (f > 0)
				InsertTree(list, new HuffmanNode(c, f));
		}

		//[PART 1d] Empty file: no tree
		if (list.getSize() == 0)
			return;

		//[PART 1d] Only one unique character: put it under a parent so it still gets a code
		if (list.getSize() == 1)
		{
			HuffmanNode* only = RemoveSmallest(list);
			root = new HuffmanNode(0, only->freq, only, nullptr);
			return;
		}

		//Step 2 [PARTS 3b, 3c, 3d, 3e]: repeatedly take the two smallest, combine them, insert the new node back
		while (list.getSize() > 1)
		{
			HuffmanNode* first = RemoveSmallest(list);
			HuffmanNode* second = RemoveSmallest(list);

			HuffmanNode* parent = new HuffmanNode(0, first->freq + second->freq, first, second);
			InsertTree(list, parent);
		}

		//Step 3 [PART 3e]: the last node left is the root
		root = RemoveSmallest(list);
	}

	//[helper for later parts] gives the root of the tree
	//Getting the root of the tree
	HuffmanNode* GetRoot()
	{
		return root;
	}
};