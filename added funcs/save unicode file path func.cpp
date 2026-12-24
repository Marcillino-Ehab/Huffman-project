//ai code
string SafeName(const filesystem::path& p)
{
    string s;
    for (wchar_t wc : p.filename().wstring())
        s += (wc < 128) ? static_cast<char>(wc) : '?';
    return s;
}