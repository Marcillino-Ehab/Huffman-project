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