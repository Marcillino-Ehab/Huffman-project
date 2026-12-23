#include <iostream>
#include <fstream>
#include <string>

using namespace std;
struct PQNode
{
	unsigned char ch;
	long long freq;
	bool isLeaf;
	PQNode* left;
	PQNode* right;
	PQNode* next;

	PQNode(unsigned char c = '\0', long long f = 0, bool leaf = true)
	{
		ch = c;
		freq = f;
		isLeaf = leaf;
		left = nullptr;
		right = nullptr;
		next = nullptr;
	}
};

// .cod layout: total, uniqueCount, then one "<byte> <code>" line per unique byte.
// For testing only the real .cod writer is SaveCodes (Part 4-b).
bool saveCodesToFile(const string& codFilePath, const string codes[256], long long total)
{
	ofstream outFile(codFilePath);
	if (!outFile.is_open())
		return false;

	int uniqueCount = 0;
	for (int i = 0; i < 256; i++)
	{
		if (!codes[i].empty())
			uniqueCount++;
	}

	outFile << total << "\n" << uniqueCount << "\n";

	for (int i = 0; i < 256; i++)
	{
		if (!codes[i].empty())
		{
			outFile << i << " " << codes[i] << "\n";
		}
	}

	outFile.close();
	return true;
}

// load the code table and total from .cod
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

// rebuild the decoding tree from codes only
PQNode* rebuildDecodingTree(const string codes[256])
{
	bool hasCodes = false;
	for (int i = 0; i < 256; i++)
	{
		if (!codes[i].empty())
		{
			hasCodes = true;
			break;
		}
	}

	if (!hasCodes)
		return nullptr;

	PQNode* root = new PQNode('\0', 0, false);

	for (int i = 0; i < 256; i++)
	{
		if (codes[i].empty())
			continue;

		PQNode* curr = root;
		string code = codes[i];

		for (int j = 0; j < (int)code.length(); j++)
		{
			if (code[j] == '0')
			{
				if (curr->left == nullptr)
					curr->left = new PQNode('\0', 0, false);

				curr = curr->left;
			}
			else if (code[j] == '1')
			{
				if (curr->right == nullptr)
					curr->right = new PQNode('\0', 0, false);

				curr = curr->right;
			}
		}

		curr->ch = (unsigned char)i;
		curr->isLeaf = true;
	}

	return root;
}

// Post-order free
void destroyTree(PQNode* root)
{
	if (root == nullptr)
		return;

	destroyTree(root->left);
	destroyTree(root->right);
	delete root;
}

// test for Part 4-d
int main()
{
	// Compression side: "a b\n" -> 4 chars, 9 bits
	string originalCodes[256];
	originalCodes[(unsigned char)'a'] = "0";
	originalCodes[(unsigned char)'b'] = "10";
	originalCodes[(unsigned char)' '] = "110";
	originalCodes[(unsigned char)'\n'] = "111";

	long long totalChars = 4;
	saveCodesToFile("sample.cod", originalCodes, totalChars);

	// Decompression side: only .cod is used
	string loadedCodes[256];
	long long loadedTotal = 0;

	if (!loadCodesFromFile("sample.cod", loadedCodes, loadedTotal))
	{
		cout << "Failed to open .cod file!\n";
		return -1;
	}

	PQNode* decodeRoot = rebuildDecodingTree(loadedCodes);

	// 2 bytes in .com = 16 bits: 9 valid + 7 padding zeros
	string paddedBitStream = "0110101110000000";

	PQNode* curr = decodeRoot;
	long long decodedCount = 0;

	cout << "Decoded text (stopping after " << loadedTotal << " chars): ";

	// Stop as soon as we have all original chars, so padding is ignored
	for (long long i = 0; i < (long long)paddedBitStream.length() && decodedCount < loadedTotal; i++)
	{
		curr = (paddedBitStream[i] == '0') ? curr->left : curr->right;

		if (curr != nullptr && curr->isLeaf)
		{
			if (curr->ch == '\n')
				cout << "\\n";
			else
				cout << curr->ch;

			decodedCount++;
			curr = decodeRoot;
		}
	}
	cout << "\n";

	destroyTree(decodeRoot);
	return 0;
}