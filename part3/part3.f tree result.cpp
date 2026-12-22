bool ValidateNode(const HuffmanNode* node, int& leafCount)
{
    if (node == nullptr)
        return true;

    if (node->IsLeaf())
    {
        leafCount++;
        return true;
    }

    if (node->left == nullptr || node->right == nullptr)
        return false;

    if (node->freq != node->left->freq + node->right->freq)
        return false;

    return ValidateNode(node->left, leafCount) &&
           ValidateNode(node->right, leafCount);
}

bool ValidateHuffmanTree(const HuffmanNode* root, const FrequencyTable& table)
{
    if (root == nullptr)
        return table.IsEmpty();

    int leafCount = 0;

    if (!ValidateNode(root, leafCount))
        return false;

    if (leafCount != table.UniqueCount())
        return false;

    return root->freq == table.TotalCount();
}
