 int uniqueCount = 0;
    for (int i = 0; i < 256; i++)
        if (!codes[i].empty())
            uniqueCount++;

    outFile << totalChars << '\n' << uniqueCount << '\n';

    for (int i = 0; i < 256; i++)
        if (!codes[i].empty())
            outFile << i << ' ' << codes[i] << '\n';

    if (!outFile)
    {
        cerr << "Error while writing the .cod file.\n";
        return false;
    }

    cout << "\nCodes saved to: " << codePath.string() << '\n';
    return true;
}