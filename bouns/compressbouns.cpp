int CompressRecursive(wstring path, bool askContinue = false,int maxRounds = MAX_ROUNDS)
{

    if (path.empty())
        path = selectFile();
    if (path.empty())
    {
        cout << "No file selected.\n";
        return 0;
    }
      if (maxRounds < 1 || maxRounds > MAX_ROUNDS)
        maxRounds = MAX_ROUNDS;

    wstring current = path;
    int rounds = 0;

    while (rounds < MAX_ROUNDS)
    {
        cout << "\n===== Round " << rounds + 1 << " =====\n";
        int result = compress(current);

        if (result == 2)               
        {
            if (rounds == 0)
                return 1;
            break;
        }
        if (result != 0)
        {
            if (rounds == 0)
                return result;
            break;
        }
        if (!filesystem::exists(current + L".com"))
        {
            if (rounds == 0)
                return 1;              
            break;
        }
        current += L".com";
        rounds++;
