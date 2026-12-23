
//load the code table and total from .cod
bool loadCodesFromFile(const string& codFilePath, string codes[256], long long& total)
{
	for (int i = 0; i < 256; i++)
	{
		codes[i] = "";
	}
	total = 0;

	ifstream inFile(codFilePath);
	if (!inFile.is_open())
		return false;

	int uniqueCount = 0;
	if (!(inFile >> total >> uniqueCount))
	{
		inFile.close();
		return false;
	}

	for (int k = 0; k < uniqueCount; k++)
	{
		int asciiVal;
		string code;

		if (!(inFile >> asciiVal >> code))
		{
			inFile.close();
			return false;
		}

		if (asciiVal >= 0 && asciiVal < 256)
		{
			codes[asciiVal] = code;
		}
	}

	inFile.close();
	return true;
}

	//[PART 6b helper] rebuilds the tree from a code table: 0 goes left, 1 goes right
	void RebuildFromCodes(const string loadedCodes[256])
	{
		destroyTree(root);
		root = nullptr;

		root = new HuffmanNode();
		bool hasCodes = false;

		for (int i = 0; i < 256; i++)
		{
			codes[i] = loadedCodes[i];

			if (loadedCodes[i].empty())
				continue;

			hasCodes = true;
			HuffmanNode* curr = root;

			for (int j = 0; j < (int)loadedCodes[i].length(); j++)
			{
				if (loadedCodes[i][j] == '0')
				{
					if (curr->left == nullptr)
						curr->left = new HuffmanNode();
					curr = curr->left;
				}
				else if (loadedCodes[i][j] == '1')
				{
					if (curr->right == nullptr)
						curr->right = new HuffmanNode();
					curr = curr->right;
				}
			}

			curr->ch = static_cast<unsigned char>(i);
		}

		//No codes at all (empty file): no tree
		if (!hasCodes)
		{
			delete root;
			root = nullptr;
		}
	}

	//[PART 6b] gets the Huffman information from the .cod file only (no original file needed)
	//Loading the .cod file and rebuilding the tree from it
	bool LoadFromCodFile(const string& codFilePath, long long& total)
	{
		string loadedCodes[256];

		if (!loadCodesFromFile(codFilePath, loadedCodes, total))
			return false;

		RebuildFromCodes(loadedCodes);
		return true;
	}