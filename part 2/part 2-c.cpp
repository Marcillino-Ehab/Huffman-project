//[PART 2c] the node of the Huffman tree
struct HuffmanNode
{
	unsigned char ch;
	unsigned long long freq;
	HuffmanNode* left;
	HuffmanNode* right;

	HuffmanNode(unsigned char c = 0, unsigned long long f = 0, HuffmanNode* l = nullptr, HuffmanNode* r = nullptr)
	{
		ch = c;
		freq = f;
		left = l;
		right = r;
	}

	bool IsLeaf()
	{
		return left == nullptr && right == nullptr;
	}
};