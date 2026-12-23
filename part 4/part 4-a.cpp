	string codes[256];

	//[PART 4a] recursive function that walks the tree
	//Going left adds a '0' to the code and going right adds a '1'
	void GenerateCodes(HuffmanNode* recNode, string currentCode)
	{
		if (recNode == nullptr)
			return;

		if (recNode->IsLeaf())
		{
			codes[recNode->ch] = currentCode;
			return;
		}

		GenerateCodes(recNode->left, currentCode + "0");
		GenerateCodes(recNode->right, currentCode + "1");
	}

	//[PART 4a] generates the code of every character
	//Generating the binary code of every character in the tree
	void GenerateCodes()
	{
		for (int i = 0; i < 256; i++)
			codes[i] = "";

		GenerateCodes(root, "");
	}

	//[PART 4a] gives the code of one character
	//Getting the code of one character
	string GetCode(unsigned char c)
	{
		return codes[c];
	}