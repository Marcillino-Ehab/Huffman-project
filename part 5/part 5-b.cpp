#include <fstream>
#include <string>

using namespace std;

// Part 5-b: pack encodedBits into inputFile.com (document.txt -> document.txt.com)
// Returns: 1 success, -2 can't create .com, -3 write failed
int WriteCompressedFile(const string& inputFile, const string& encodedBits)
{
	string comName = inputFile + ".com";

	ofstream outFile(comName.c_str(), ios::binary);
	if (!outFile.is_open())
		return -2;

	unsigned char buffer = 0;   // bits waiting to fill a full byte
	int bitCount = 0;           // how many bits are currently in buffer

	for (long long i = 0; i < (long long)encodedBits.length(); i++)
	{
		// shift left and put the new bit on the right
		buffer = (buffer << 1) | (encodedBits[i] - '0');
		bitCount++;

		// 8 bits collected -> write one byte
		if (bitCount == 8)
		{
			outFile.put((char)buffer);
			buffer = 0;
			bitCount = 0;
		}
	}

	// leftover bits (< 8): pad the right side with zeros and write the last byte
	if (bitCount > 0)
	{
		buffer = (unsigned char)(buffer << (8 - bitCount));
		outFile.put((char)buffer);
	}

	outFile.close();
	if (!outFile.good())
		return -3;

	return 1;
}