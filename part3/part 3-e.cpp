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
