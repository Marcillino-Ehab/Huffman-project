	//[PART 5a] encoding the contents of the original file using the generated codes
	string Encode(const string& filename)
	{
		string encoded = "";

		ifstream inFile(filename, ios::binary);

		if (!inFile.is_open())
		{
			cerr << "Error opening file: " << filename << endl;
			return encoded;
		}

		char ch;
		while (inFile.get(ch))
		{
			unsigned char c = static_cast<unsigned char>(ch);
			encoded += codes[c];
		}

		inFile.close();
		return encoded;
	}