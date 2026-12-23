// Frequency table
class FrequencyTable
{
private:
    int freq[256]{};

    string DisplayName(int c) const        // c = 0..255
    {
        if (c == '\n') return "'\\n' (newline)";
        if (c == '\t') return "'\\t' (tab)";
        if (c == ' ')  return "' ' (space)";
        if (c == '\r') return "'\\r' (carriage return)";

        if (c >= 32 && c <= 126)
            return string("'") + static_cast<char>(c) + "'";

        return to_string(c) + " (non-printable)";
    }

public:
    bool BuildTable(const wstring& filename)
    {
        for (int i = 0; i < 256; i++)
            freq[i] = 0;

        ifstream inFile(filesystem::path(filename), ios::binary);

        if (!inFile.is_open())
        {
            cerr << "Error opening file!\n";
            return false;
        }

        char buffer[4096];

        while (inFile.read(buffer, sizeof(buffer)) || inFile.gcount() > 0)
        {
            streamsize n = inFile.gcount();

            for (streamsize i = 0; i < n; i++)
                freq[buffer[i]]++;          
        }

        return true;
    }

    int GetFrequency(int c) const
    {
        return freq[c ];
    }

    int TotalCount() const
    {
        int total = 0;

        for (int i = 0; i < 256; i++)
            total += freq[i];

        return total;
    }

    int UniqueCount() const
    {
        int unique = 0;

        for (int i = 0; i < 256; i++)
            if (freq[i] > 0)
                unique++;

        return unique;
    }

    bool IsEmpty() const
    {
        return TotalCount() == 0;
    }

    bool IsSingleChar() const
    {
        return UniqueCount() == 1;
    }

    void PrintTable() const
    {
        cout << "\nCharacter Frequency Table:\n";

        for (int i = 0; i < 256; i++)
        {
            if (freq[i] > 0)
                cout << DisplayName(i) << ": " << freq[i] << '\n';
        }

        cout << "Total unique characters: " << UniqueCount() << '\n';
        cout << "Total characters counted: " << TotalCount() << '\n';
    }
};