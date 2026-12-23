// Build the Huffman tree
HuffmanNode* BuildHuffmanTree(const FrequencyTable& table)
{
    if (table.IsEmpty())
        return nullptr;

    MinHeap heap;

    for (int i = 0; i < 256; i++)
    {
        int f = table.GetFrequency(i);

        if (f > 0)
        {
            if (!heap.Push(new HuffmanNode(static_cast<char>(i), f)))
                return nullptr;
        }
    }

    while (heap.Size() > 1)
    {
        HuffmanNode* first = heap.Pop();
        HuffmanNode* second = heap.Pop();

        HuffmanNode* parent = new HuffmanNode(0, first->freq + second->freq, first, second);

        if (!heap.Push(parent))
        {
            delete parent;
            return nullptr;
        }
    }

    return heap.Pop();
}