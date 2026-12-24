// CLI:  Application.exe -c inputfile
//       Application.exe -d filename
// ai helper
int wmain(int argc, wchar_t* argv[])
{
    if (argc == 3)
    {
        wstring option = argv[1];
        wstring file = argv[2];

        if (option == L"-c") return CompressRecursive(file);
        if (option == L"-d") return DecompressRecursive(file, false);
    }
    

    // interactive menu: dialogs, overwrite question, and the window stays open
        // interactive menu: stays open and returns to the menu after every operation
    if (argc == 1)
    {
        while (true)
        {
            cout << "\n==============================\n"
                 << "1) Compress a file\n"
                 << "2) Decompress a file\n"
                 << "3) Exit\n"
                 << "Choice: ";

            int choice = 0;
            if (!(cin >> choice))
            {
                cin.clear();                        // not a number: reset the input
                cin.ignore(10000, '\n');
                cout << "Invalid choice.\n";
                continue;
            }
            cin.ignore(10000, '\n');                // clear the leftover newline

            if (choice == 3)
                break;
            if (choice == 1)
                CompressRecursive(L"");             // opens the dialog each time
            else if (choice == 2)
                DecompressRecursive(L"", true);
            else
                cout << "Invalid choice.\n";
        }                                           // end of while
        return 0;
    }                                               // end of if (argc == 1)
    cout << "Usage:\n"
         << "  Application.exe -c inputfile\n"
         << "  Application.exe -d filename\n";
    return 1;
}
