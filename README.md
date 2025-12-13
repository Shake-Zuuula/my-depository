# my-depository
August 2025:
I made changes! 
Now I am using the terminal to make changes! 

December 10th, 2025: 

# bfna-ver2

    //bfna.cpp
    //Dagan Vasquez, Michael Risher's CSC-5 class
    //December 4th, 2025
    //"Rommel vs Montgomery: Battle for North Africa" Microsoft PowerShell-based C++ (Battleship-inspired) game.
    //A sequel to WWI Artillery Bombardment game
    //PowerShell terminal game with new features and gameplay loop. 

    #include <iostream>   //console io
    #include <iomanip>    //formatting
    #include <cmath>      //math functions 
    #include <cstdlib>    //rand, srand, exit
    #include <fstream>    //files input/output
    #include <string>     //std::string
    #include <ctime>      //RNG seed
    #include <vector>     //STL vectors

    using std::cin;
    using std::cout;
    using std::endl;
    using std::string;
    using std::vector;

    //Function prototypes
    void printIntro(const string &title = "Rommel vs Montgomery: Battle for North Africa"); //default arg
    void displayStats(const string &commander, float ammo, float men, float supplies);
    int getIntInRange(const string &prompt, int low, int high);
    char getCharChoice(const string &prompt, const string &choices);

    void initBoard(char board[][10], int rows, int cols);
    void placeShipsRandom(char board[][10], int rows, int cols, const int ships[], int nShips);
    bool attackPosition(char board[][10], int rows, int cols, int r, int c);
    bool allShipsSunk(char board[][10], int rows, int cols);

    void displayBoard(char board[][10], int rows, int cols, bool hideShips);
    void displayBoard(const vector<char> &flatBoard); //overloaded

    void boardToVector(char board[][10], int rows, int cols, vector<char> &out);
    void vectorToBoard(const vector<char> &in, char board[][10], int rows, int cols);

    bool resolveAttrition(float &ammo, float &men, float &supplies, float costAmmo, float costMen, float costSup);
    float randomFloat(float low, float high);

    void bubbleSortScores(vector<int> &scores, vector<string> &names);
    void selectionSortInts(int arr[], int n);
    int binarySearchScores(const vector<int> &sortedScores, int target);

    void saveScores(const vector<string> &names, const vector<int> &scores, const string &filename);
    void loadScores(vector<string> &names, vector<int> &scores, const string &filename);

    int linearSearchInt(const int arr[], int n, int key);
    void clearCin();

    //ai function
    void aiRandomMove(int &r, int &c, char known[][10]); //static variable

    //main function
    int main() {
    //local variables
    const int ROWS = 10;
    const int COLS = 10;
    char rommelBoard[10][10];
    char montyBoard[10][10];
    int ships[] = {5, 4, 3}; //single demenisonal array
    const int nShips = 3;
    vector<string> highNames;
    vector<int> highScores;

    //ai memory arrays
    char aiMemoryForRommel[10][10];
    char aiMemoryForMonty[10][10];

    srand(static_cast<unsigned int>(time(nullptr))); //seed RNG

    //Initialize AI memory to unknown.
    for (int rr = 0; rr < ROWS; ++rr)
        for (int cc = 0; cc < COLS; ++cc) {
            aiMemoryForRommel[rr][cc] = '?';
            aiMemoryForMonty[rr][cc]  = '?';
        }

    printIntro(); //default argument

    //number of players validation
    cout << "Select mode:\n1 - Single Player (vs AI)\n2 - Two Player\n";
    int players = getIntInRange("Enter mode (1 or 2): ", 1, 2);

    //determines if 0 or 1 is human-controlled
    bool rommelHuman = true;
    bool montyHuman  = true;
    if (players == 1) {
        cout << "Play as (R)ommel or (M)ontgomery?\n";
        char side = getCharChoice("Choose [R/M]: ", "RMrMm");
        if (side == 'R' || side == 'r') {
            rommelHuman = true;
            montyHuman  = false; //Monty is AI
        } else {
            rommelHuman = false; //Rommel is AI
            montyHuman  = true;
        }
    }

    //initialize boards and place ships
    initBoard(rommelBoard, ROWS, COLS);
    initBoard(montyBoard, ROWS, COLS);
    //selection sort
    selectionSortInts(ships, nShips);
    placeShipsRandom(rommelBoard, ROWS, COLS, ships, nShips);
    placeShipsRandom(montyBoard, ROWS, COLS, ships, nShips);

    //load high scores
    loadScores(highNames, highScores, "highscores.txt");

    //game state variables
    float rommelAmmo = 100.0f, rommelMen = 100.0f, rommelSupplies = 100.0f;
    float montyAmmo  = 100.0f, montyMen  = 100.0f, montySupplies  = 100.0f;
    int turn = 0; //0 Rommel, 1 Montgomery
    int moves = 0;

    //main gameplay loop
    while (true) {
        cout << "\n=== Turn " << moves + 1 << " ===\n";
        if (turn == 0) cout << "Rommel's turn\n"; else cout << "Montgomery's turn\n";

        //display stats
        if (turn == 0) displayStats("Rommel", rommelAmmo, rommelMen, rommelSupplies);
        else displayStats("Montgomery", montyAmmo, montyMen, montySupplies);

        bool isHuman = (turn == 0 ? rommelHuman : montyHuman);

        //human menu or auto fire ai
        char action = 'F';
        if (isHuman) {
            cout << "Actions: (F)ire at enemy, (S)how boards, (Q)uit\n";
            action = getCharChoice("Choose action [F/S/Q]: ", "FSQfsq");
        } else {
            action = 'F'; //ai can only fire to keep gameplay going
        }

        switch (action) {
            case 'F': case 'f': {
                int r = 0, c = 0;
                if (isHuman) {
                    //validate coordinates
                    r = getIntInRange("Enter row (0-9): ", 0, 9);
                    c = getIntInRange("Enter col (0-9): ", 0, 9);
                } else {
                    //ai chooses a random square to fire at
                    if (turn == 0) aiRandomMove(r, c, aiMemoryForRommel);
                    else             aiRandomMove(r, c, aiMemoryForMonty);
                }

                bool hit = false;
                if (turn == 0) {
                    hit = attackPosition(montyBoard, ROWS, COLS, r, c);
                    //ai memory update
                    if (turn == 0) aiMemoryForRommel[r][c] = (hit ? 'X' : 'o');

                    //ammo conditional operator
                    float costAmmo = hit ? 5.0f : 10.0f;
                    float costMen  = hit ? 1.0f : 2.5f;
                    float costSup  = 2.0f;

                    if (!resolveAttrition(rommelAmmo, rommelMen, rommelSupplies, costAmmo, costMen, costSup)) {
                        cout << "Rommel's forces collapsed due to attrition!\n";
                        saveScores(highNames, highScores, "highscores.txt");
                        exit(0); //exit() function
                    }
                } else {
                    hit = attackPosition(rommelBoard, ROWS, COLS, r, c);
                    aiMemoryForMonty[r][c] = (hit ? 'X' : 'o');

                    float costAmmo = hit ? 6.0f : 9.0f;
                    float costMen  = hit ? 1.2f : 2.0f;
                    float costSup  = 2.0f;

                    if (!resolveAttrition(montyAmmo, montyMen, montySupplies, costAmmo, costMen, costSup)) {
                        cout << "Montgomery's forces collapsed due to attrition!\n";
                        saveScores(highNames, highScores, "highscores.txt");
                        exit(0);
                    }
                }

                //feedback for human player
                if (isHuman) cout << (hit ? "It's a hit!\n" : "Miss.\n");

                //increment moves and turns
                ++moves;
                turn = (turn == 0 ? 1 : 0);
                break;
            }

            case 'S': case 's': {
                if (!isHuman) break; //ai cannot look at the board
                cout << "Rommel's board (ships hidden):\n";
                displayBoard(rommelBoard, ROWS, COLS, true);
                cout << "Montgomery's board (your view):\n";
                vector<char> flat;
                boardToVector(montyBoard, ROWS, COLS, flat);
                displayBoard(flat); //overloaded function
                break;
            }

            case 'Q': case 'q': {
                if (!isHuman) break; //ai cannot quit the game
                cout << "Quit game? Save high scores? (Y/N): ";
                char ans; cin >> ans; clearCin();
                if (ans == 'Y' || ans == 'y') saveScores(highNames, highScores, "highscores.txt");
                cout << "Goodbye.\n";
                return 0;
            }

            default:
                cout << "Invalid action.\n";
        } //end of switch

        //victory checks
        if (allShipsSunk(montyBoard, ROWS, COLS)) {
            cout << "\nRommel wins! Montgomery's ships are all sunk.\n";
            int score = static_cast<int>(rommelAmmo + rommelMen + rommelSupplies) + (100 - moves);
            cout << "Score: " << score << "\nEnter your name: ";
            string name; std::getline(cin, name);
            highNames.push_back(name);
            highScores.push_back(score);
            bubbleSortScores(highScores, highNames); //bubble sort parallel vectors
            saveScores(highNames, highScores, "highscores.txt");
            break;
        }
        if (allShipsSunk(rommelBoard, ROWS, COLS)) {
            cout << "\nMontgomery wins! Rommel's ships are all sunk.\n";
            int score = static_cast<int>(montyAmmo + montyMen + montySupplies) + (100 - moves);
            cout << "Score: " << score << "\nEnter your name: ";
            string name; std::getline(cin, name);
            highNames.push_back(name);
            highScores.push_back(score);
            bubbleSortScores(highScores, highNames);
            saveScores(highNames, highScores, "highscores.txt");
            break;
        }

        //stage attrition modifiers 
        float extra = randomFloat(0.0f, 2.0f);
        rommelSupplies -= extra;
        montySupplies  -= extra;

        //pause/proceed prompt
        if (rommelHuman || montyHuman) {
            char cont;
            do {
                cout << "Continue next turn? (Y/N): ";
                cin >> cont; clearCin();
            } while (cont != 'Y' && cont != 'y' && cont != 'N' && cont != 'n');

            if (cont == 'N' || cont == 'n') {
                cout << "Ending game. Saving high scores.\n";
                saveScores(highNames, highScores, "highscores.txt");
                break;
            }
        }
    } //end of main game loop

    //binary search and display of high scores
    cout << "\nTop High Scores:\n";
    for (int i = 0; i < (int)highScores.size() && i < 10; ++i) {
        cout << std::setw(2) << i + 1 << ". " << highNames[i] << " - " << highScores[i] << "\n";
    }

    //Binary prompt and search
    if (!highScores.empty()) {
        int target = getIntInRange("Enter a score to binary search for: ", 0, 10000);
        int idx = binarySearchScores(highScores, target);
        if (idx >= 0) cout << "Score " << target << " found at position " << idx + 1 << ".\n";
        else cout << "Score " << target << " not found.\n";
    }

    return 0;
    }

    //function definitions

    //introduction
    void printIntro(const string &title) {
    cout << "========================================\n";
    cout << title << "\n";
    cout << "A strategic, attrition-based Battleship variant.\n";
    cout << "Manage ammo, manpower, and supplies to outlast your foe.\n";
    cout << "========================================\n";
    }

    //stats
    void displayStats(const string &commander, float ammo, float men, float supplies) {
    cout << std::fixed << std::setprecision(1);
    cout << commander << " | Ammo: " << ammo << " | Men: " << men << " | Supplies: " << supplies << "\n";
    cout.unsetf(std::ios_base::floatfield);
    }

    //validate integer input w
    int getIntInRange(const string &prompt, int low, int high) {
    int val = low;
    bool ok = false;
    while (!ok) {
        cout << prompt;
        if (!(cin >> val)) {
            cout << "Please enter an integer.\n";
            clearCin();
            continue;
        }
        clearCin();
        if (val < low || val > high) {
            cout << "Out of range. Try again.\n";
            continue;
        }
        ok = true;
    }
    return val;
    }

    //validates a single char
    char getCharChoice(const string &prompt, const string &choices) {
    char ch = '\0';
    bool ok = false;
    while (!ok) {
        cout << prompt;
        if (!(cin >> ch)) { clearCin(); continue; }
        clearCin();
        //independent if and logical operator
        if (choices.find(ch) != string::npos) ok = true;
        if (!ok && choices.find(static_cast<char>(std::toupper(ch))) != string::npos) { ch = static_cast<char>(std::toupper(ch)); ok = true; }
        if (!ok) cout << "Invalid choice. Try again.\n";
    }
    return ch;
    }

    //initialize board 2D array 
    void initBoard(char board[][10], int rows, int cols) {
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            board[r][c] = '.'; // '.' empty
    }

    //place 'ships' randomly and ensure no 'collisions'
    void placeShipsRandom(char board[][10], int rows, int cols, const int ships[], int nShips) {
    for (int i = 0; i < nShips; ++i) {
        int len = ships[i];
        bool placed = false;
        int attempts = 0;
        while (!placed && attempts < 1000) {
            int r = rand() % rows;
            int c = rand() % cols;
            int dir = rand() % 2; //0 = horizontal, 1 = vertical
            bool can = true;
            if (dir == 0) {
                if (c + len > cols) can = false;
                for (int k = 0; k < len && can; ++k) if (board[r][c + k] != '.') can = false;
            } else {
                if (r + len > rows) can = false;
                for (int k = 0; k < len && can; ++k) if (board[r + k][c] != '.') can = false;
            }
            if (can) {
                if (dir == 0) for (int k = 0; k < len; ++k) board[r][c + k] = 'S';
                else for (int k = 0; k < len; ++k) board[r + k][c] = 'S';
                placed = true;
            }
            ++attempts;
        }
    }
    }

    //attack position on the board. return true if hit. 
    bool attackPosition(char board[][10], int rows, int cols, int r, int c) {
    if (r < 0 || r >= rows) return false;
    if (c < 0 || c >= cols) return false;
    if (board[r][c] == 'S') { board[r][c] = 'X'; return true; }
    if (board[r][c] == '.') { board[r][c] = 'o'; return false; }
    //if spot is already targeted, then it will be considered a miss.
    return false;
    }

    // Check if all 'ships' 'sunk'.
    bool allShipsSunk(char board[][10], int rows, int cols) {
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            if (board[r][c] == 'S') return false;
    return true;
    }

    //display 2d board
    void displayBoard(char board[][10], int rows, int cols, bool hideShips) {
    cout << "  ";
    for (int c = 0; c < cols; ++c) cout << c % 10;
    cout << "\n";
    for (int r = 0; r < rows; ++r) {
        cout << r % 10 << " ";
        for (int c = 0; c < cols; ++c) {
            char ch = board[r][c];
            if (hideShips && ch == 'S') cout << '.';
            else cout << ch;
        }
        cout << "\n";
    }
    }

    //overloaded displayBoard
    void displayBoard(const vector<char> &flatBoard) {
    int size = (int)flatBoard.size();
    int cols = 10;
    for (int i = 0; i < size; ++i) {
        cout << flatBoard[i];
        if ((i + 1) % cols == 0) cout << "\n";
    }
    }

    //convert 2D board to flat vector
    void boardToVector(char board[][10], int rows, int cols, vector<char> &out) {
    out.clear();
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            out.push_back(board[r][c]);
    }

    //convert flat vector to 2D board
    void vectorToBoard(const vector<char> &in, char board[][10], int rows, int cols) {
    int idx = 0;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            board[r][c] = in[idx++];
    }

    //attr check
    bool resolveAttrition(float &ammo, float &men, float &supplies, float costAmmo, float costMen, float costSup) {
    ammo -= costAmmo;
    men  -= costMen;
    supplies -= costSup;
    //nested if and logical checks
    if (ammo <= 0.0f) {
        ammo = 0.0f;
        if (men <= 0.0f) { men = 0.0f; return false; }
    }
    if (men <= 0.0f || supplies <= 0.0f) return false;
    return true;
    }

    //random float generator
    float randomFloat(float low, float high) {
    float base = static_cast<float>(rand()) / RAND_MAX;
    float bias = pow(base, 1.2f); //pow
    return low + bias * (high - low);
    }

    // Bubble sort for descending scores and names
    void bubbleSortScores(vector<int> &scores, vector<string> &names) {
    int n = (int)scores.size();
    if (n <= 1) return;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 0; i < n - 1; ++i) {
            if (scores[i] < scores[i + 1]) {
                int tmp = scores[i]; scores[i] = scores[i + 1]; scores[i + 1] = tmp;
                string tname = names[i]; names[i] = names[i + 1]; names[i + 1] = tname;
                swapped = true;
            }
        }
    }
    }

    //selection sort
    void selectionSortInts(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        int tmp = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = tmp;
    }
    }

    //binary search on descending-sorted vector scores
    //static counter to satisfy the static variable
    int binarySearchScores(const vector<int> &sortedScores, int target) {
    static int calls = 0; //static variable 
    ++calls;
    int lo = 0;
    int hi = (int)sortedScores.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (sortedScores[mid] == target) return mid;
        if (sortedScores[mid] < target) hi = mid - 1; //descending order
        else lo = mid + 1;
    }
    return -1;
    }

    //simple linear search (returns index or -1)
    int linearSearchInt(const int arr[], int n, int key) {
    for (int i = 0; i < n; ++i)
        if (arr[i] == key) return i;
    return -1;
    }

    //saving high scores
    void saveScores(const vector<string> &names, const vector<int> &scores, const string &filename) {
    std::ofstream ofs(filename.c_str());
    if (!ofs) {
        cout << "Warning: could not open " << filename << " for saving.\n";
        return;
    }
    int n = (int)names.size();
    for (int i = 0; i < n; ++i) ofs << names[i] << "," << scores[i] << "\n";
    ofs.close();
    }

    //load high scores if exist
    void loadScores(vector<string> &names, vector<int> &scores, const string &filename) {
    std::ifstream ifs(filename.c_str());
    if (!ifs) return;
    string line;
    while (std::getline(ifs, line)) {
        size_t pos = line.find(',');
        if (pos == string::npos) continue;
        string nm = line.substr(0, pos);
        int sc = std::atoi(line.substr(pos + 1).c_str());
        names.push_back(nm);
        scores.push_back(sc);
    }
    ifs.close();
    }

    //input clearing
    void clearCin() {
    cin.clear();
    cin.ignore(10000, '\n');
    }


    void aiRandomMove(int &r, int &c, char known[][10]) {
    static int calls = 0;
    ++calls;
    //ai tries random picks until an unknown square is found
    int attempts = 0;
    while (true) {
        r = rand() % 10;
        c = rand() % 10;
        if (known[r][c] == '?') {
            //mark as tried here with symbol
            known[r][c] = 't'; //'t' = tried and will update to either 'x' or 'o'
            return;
        }
        ++attempts;
        //fallback mechanic; if too many attempts, will ensure termination.
        if (attempts > 200) {
            for (int rr = 0; rr < 10; ++rr)
                for (int cc = 0; cc < 10; ++cc)
                    if (known[rr][cc] == '?') {
                        r = rr; c = cc; known[r][c] = 't'; return;
                    }
        }
    }
    }

Ver1 ---> Ver2:
Added simple computer AI for single player and optional co-op mode. 
Added an option to search for a specific high score using binary search
