#include <fstream>
#include <string>
#include <cctype>

using namespace std;
// Remove surrounding quotes (e.g. "C:\path\file.com") if present
string CleanPath(string path)
{
	if (path.length() >= 2 && path[0] == '"' && path[path.length() - 1] == '"')
		path = path.substr(1, path.length() - 2);

	return path;
}
// Part 6-a: validate .com, locate its .cod, load codes + tree.
// Returns:
//   1  = success
//  -1  = invalid extension or cannot open .com
//  -2  = missing or unreadable .cod
//  -3  = exists but has no codes
int LoadForDecompression(string& comFile, string& codFile,
                         string codes[256], long long& total, PQNode*& root)
{
	root = nullptr;
	codFile = "";
	comFile = CleanPath(comFile);

	if (comFile.length() <= 4)
		return -1;

	// Case-insensitive extension check (handles .COM, .Com, ...)
	string ext = comFile.substr(comFile.length() - 4);
	for (char& c : ext)
		c = (char)tolower((unsigned char)c);

	if (ext != ".com")
		return -1;

	ifstream checkCom(comFile.c_str(), ios::binary);
	if (!checkCom.is_open())
		return -1;
	checkCom.close();

	// Strip ".com" and append ".cod"
	string baseName = comFile.substr(0, comFile.length() - 4);
	codFile = baseName + ".cod";

	if (!loadCodesFromFile(codFile, codes, total))
		return -2;

	root = rebuildDecodingTree(codes);

	// A non-empty file should always produce a tree
	if (total > 0 && root == nullptr)
		return -3;

	return 1;
} 