#include<iostream>
#include<fstream>
#include<string>

using namespace std;

//[PART 1c - MINE] the frequency table
class FrequencyTable
{
private:
	unsigned long long freq[256];

	//Helper Functions:
	//[PART 1c] makes each character readable when printing the table
	string DisplayName(unsigned char c)
	{
		if (c == '\n')
			return "'\\n' (newline)";
		if (c == '\t')
			return "'\\t' (tab)";
		if (c == ' ')
			return "' ' (space)";
		if (c == '\r')
			return "'\\r' (carriage return)";

		if (c >= 32 && c <= 126)
			return string("'") + static_cast<char>(c) + "'";
		else
			return to_string(static_cast<int>(c)) + " (non-printable)";
	}
public:
	FrequencyTable()
	{
		for (int i = 0; i < 256; i++)
			freq[i] = 0;
	}

	//[PART 1c] (also touches 1b: reading the file, and 1d: an empty file gives an empty table)
	//Reading the file and counting each character
	bool BuildTable(const string& filename)
	{
		ifstream inFile(filename, ios::binary);

		if (!inFile.is_open())
		{
			cerr << "Error opening file: " << filename << endl;
			return false;
		}

		char ch;
		while (inFile.get(ch))
		{
			unsigned char c = static_cast<unsigned char>(ch);
			freq[c]++;
		}

		inFile.close();
		return true;
	}

	//[PART 1c] gives the count of one character (used by 3a)
	//Getting the count of one character
	unsigned long long GetFrequency(unsigned char c)
	{
		return freq[c];
	}

	//[PART 1c] prints the frequency table
	//Printing the table
	void PrintTable()
	{
		unsigned long long total = 0;
		int unique = 0;

		cout << "Character Frequency Table:" << endl;

		for (int i = 0; i < 256; i++)
		{
			if (freq[i] > 0)
			{
				cout << DisplayName(static_cast<unsigned char>(i)) << ": " << freq[i] << endl;
				total += freq[i];
				unique++;
			}
		}

		if (total == 0)
		{
			cout << "Frequency table is empty." << endl;
			return;
		}

		cout << "Total unique characters: " << unique << endl;
		cout << "Total characters counted: " << total << endl;
	}
};