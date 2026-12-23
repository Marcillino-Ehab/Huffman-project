// 2.a and 2.b: Min Heap implemented using a fixed array
class MinHeap
{
private:
    static const int MAX_SIZE = 256;
    HuffmanNode* data[MAX_SIZE];
    int size = 0;

    bool Less(const HuffmanNode* a, const HuffmanNode* b) const
    {
        if (a->freq != b->freq)
            return a->freq < b->freq;

        return (a->ch & 0xFF) < (b->ch & 0xFF);
    }

    void Swap(int i, int j)
    {
        HuffmanNode* temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }

    void HeapifyUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;

            if (!Less(data[i], data[parent]))
                break;

            Swap(i, parent);
            i = parent;
        }
    }

    void HeapifyDown(int i)
    {
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < size && Less(data[left], data[smallest]))
                smallest = left;

            if (right < size && Less(data[right], data[smallest]))
                smallest = right;

            if (smallest == i)
                break;

            Swap(i, smallest);
            i = smallest;
        }
    }

public:
    bool Empty() const
    {
        return size == 0;
    }

    int Size() const
    {
        return size;
    }

    bool Push(HuffmanNode* node)
    {
        if (size >= MAX_SIZE)
            return false;

        data[size] = node;
        HeapifyUp(size);
        size++;

        return true;
    }

    HuffmanNode* Pop()
    {
        if (size == 0)
            return nullptr;

        HuffmanNode* top = data[0];
        size--;

        if (size > 0)
        {
            data[0] = data[size];
            HeapifyDown(0);
        }

        return top;
    }
};
