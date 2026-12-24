// 4.d: read the .cod file without any other information
bool LoadCodes(const wstring& codPath, string codes[256], int& totalChars)
{
    for (int i = 0; i < 256; i++)
        codes[i].clear();

    ifstream in(filesystem::path(codPath), ios::binary);
    if (!in.is_open())
        return false;

    int uniqueCount = 0;
    if (!(in >> totalChars >> uniqueCount) || totalChars < 0 ||
        uniqueCount < 0 || uniqueCount > 256)
        return false;

    for (int k = 0; k < uniqueCount; k++)
    {
        int byteValue;
        string code;

        if (!(in >> byteValue >> code))
            return false;                      // file is incomplete

        if (byteValue < 0 || byteValue > 255)
            return false;

        for (char c : code)
            if (c != '0' && c != '1')
                return false;                  // corrupted code

        codes[byteValue] = code;
    }

    return true;
}
