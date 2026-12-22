   HuffmanNode* first = heap.Pop();
        HuffmanNode* second = heap.Pop();

        HuffmanNode* parent = new HuffmanNode(0, first->freq + second->freq, first, second);
