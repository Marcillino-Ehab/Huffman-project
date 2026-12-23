// Generate Huffman codes
void GenerateCodes(const HuffmanNode* node, const string& current, string codes[256])
{
    if (node == nullptr)
        return;

    if (node->IsLeaf())
    {
        // A file with one unique character gets the code "0".
        codes[node->ch & 0xFF] = current.empty() ? "0" : current;
        return;
    }

    GenerateCodes(node->left, current + "0", codes);
    GenerateCodes(node->right, current + "1", codes);
}