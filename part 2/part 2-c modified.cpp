// Huffman tree node
struct HuffmanNode
{
    char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char c = 0,
                int f = 0,
                HuffmanNode* l = nullptr,
                HuffmanNode* r = nullptr)
        : ch(c), freq(f), left(l), right(r)
    {
    }

    bool IsLeaf() const
    {
        return left == nullptr && right == nullptr;
    }
};