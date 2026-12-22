
int ExpectedCompressedSize(const string codes[256],
                           const FrequencyTable& table)
{
    int bits = 0;
    for (int i = 0; i < 256; i++)
        bits += table.GetFrequency(i) * static_cast<int>(codes[i].length());

    return (bits + 7) / 8;
}