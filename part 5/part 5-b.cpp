// 5.a + 5.b: encode the file and write full bytes to the .com file
// returns the number of padding zeros added (0-7)
int WriteCompressed(ifstream& in, ofstream& com, const string codes[256])
{
    int buffer = 0;       // collects bits until it has 8
    int bitCount = 0;     // how many bits are in the buffer now
    char c;

    while (in.get(c))
    {
        const string& code = codes[c & 0xFF];

        for (size_t i = 0; i < code.size(); i++)
        {
            buffer = ((buffer << 1) | (code[i] - '0')) & 0xFF;
            bitCount++;

            if (bitCount == 8)
            {
                com.put(static_cast<char>(buffer));
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    return WritePadding(com, buffer, bitCount);       
}
