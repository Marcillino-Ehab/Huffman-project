    // read the matching .cod file: document.txt.com -> document.txt.cod
    filesystem::path codPath = comPath;
    codPath.replace_extension(L".cod");

    string codes[256];
    int totalChars = 0;

    if (!LoadCodes(codPath.wstring(), codes, totalChars))
    {
        cerr << "Error: the matching .cod file is missing or corrupt.\n";
        return 1;
    }

    cout << "Selected: " << comPath.string() << '\n';
    cout << "Original file had " << totalChars << " characters.\n";

    // rebuild the decoding tree from the codes only
    HuffmanNode* root = nullptr;

    if (totalChars > 0)
    {
        root = new HuffmanNode();

        for (int i = 0; i < 256; i++)
        {
            if (codes[i].empty())
                continue;

            HuffmanNode* node = root;

            for (char bit : codes[i])
            {
                HuffmanNode*& next = (bit == '0') ? node->left : node->right;

                if (next == nullptr)
                    next = new HuffmanNode();

                node = next;
            }

            node->ch = static_cast<char>(i);      // this node is a leaf
        }
    }