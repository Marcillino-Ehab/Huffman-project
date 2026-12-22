#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class FrequencyCounter
{
private:
	int freq[256];

public:
	FrequencyCounter()
	{
		for (int i = 0; i < 256; i++)
		{
			freq[i] = 0;
		}
	}

	int CalculateFrequency(string path)
	{
		// Remove surrounding quotes if user used Copy as path
		if (path.length() >= 2 && path[0] == '"' && path[path.length() - 1] == '"')
		{
			path = path.substr(1, path.length() - 2);
		}

		for (int i = 0; i < 256; i++)
		{
			freq[i] = 0;
		}

		ifstream file(path, ios::binary);
		if (!file.is_open())
		{
			return -1; 
		}

		// Read character by character
		char ch;
		while (file.get(ch))
		{
			freq[(unsigned char)ch]++;
		}

		file.close();
		return 1;
	}

	int getFreq(int i) const
	{
		if (i < 0 || i >= 256)
			return 0;

		return freq[i];
	}

	void Display()
	{
		bool found = false;

		for (int i = 0; i < 256; i++)
		{
			if (freq[i] > 0)
			{
				if (!found)
				{
					cout << "\nCharacter\tFrequency\n";
					cout << "-------------------------\n";
					found = true;
				}

				unsigned char c = (unsigned char)i;

				if (c == ' ')
					cout << "[Space]";
				else if (c == '\n')
					cout << "\\n";
				else if (c == '\r')
					cout << "\\r";
				else if (c == '\t')
					cout << "\\t";
				else
					cout << c;

				cout << "\t\t" << freq[i] << "\n";
			}
		}

		if (!found)
		{
			cout << "The file is empty!\n";
		}
	}
};

int main()
{
	string path;
	FrequencyCounter fc;

	cout << "Enter file path: ";
	getline(cin, path);

	int res = fc.CalculateFrequency(path);

	if (res == -1)
	{
		cout << "Cannot open file!\n";
	}
	else if (res == 1)
	{
		fc.Display();
	}

	return 0;
}