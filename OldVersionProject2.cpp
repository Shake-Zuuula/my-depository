//Dagan Vasquez
//CSC-5-17A 48381
//Poject 1: C++ knock-off Battleship game
//Professor Mark Lehr
//11/12/26
//system libraries
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;
//constants
const int board_size = 10;
const int num_ships = 5;
const int max_name = 30;
const char WATER = '.';
const char SHIP = 'S';
const char HIT = 'X';
const char MISS = 'O';
//structures
//c string and dynamically slloctaed array for ships
struct Ship {
char name[max_name];//c string
int length;
int hits;
bool sunk;
//dynamically allocated array of coordinates
//row/column for one ship 'S' part
int (*positions)[2];
};
//dynamically allocated board memory and dynamically allocated array of 'S' structures
struct Player {
string name;//std::string
char** board;//dynamic 2D array
Ship* ships;//dynamic array of structures
int ships_remaining;
};
//binary file saving/loading
struct GameState {
int turn;
int game_over;
char player_name[max_name];
char player_board[board_size][board_size];
char computer_board[board_size][board_size];
int player_ships_remaining;
int computer_ships_remaining;
};
//function prototypes
char** allocateBoard();
void deallocateBoard(char** board);
Ship createShip(const char name[], int length);
void allocateShipPositions(Ship* ship);
void deallocateShip(Ship* ship);
Player createPlayer(const string& name);
void initializePlayer(Player* player);
void destroyPlayer(Player* player);
void clearBoard(char** board);
void displayBoard(char ** board, bool hide_ships);
bool placeShip(Player* player, int ship_index, int row, int column, char direction);
void placeAllPlayerShips(Player* player);
void placeAllComputerShips(Player* player);
bool validPlacement(Player* player, Player* computer);
bool attack(Player* defender, int row, int column);
bool allShipsSunk(const Player* player);
void playerTurn(Player* player, Player* computer);
void computerTurn(Player* computer, Player* player);
int getIntInput(const string& prompt, int min, int max);
char getCharInput(const string& prompt);
void setupGame(Player* player, Player* computer);
GameState createGameState(const Player& player, const Player& computer, int turn);
void applyGameState(const GameState& state, Player* player, Player* computer, int* turn);
bool saveGame(const Player& player, const Player& computer, int turn, const char filename[]);
bool loadGame(Player* player, Player* computer, int* turn, const char filename[]);
void copyBoardToArray(char destination[board_size][board_size], char** source);
void copyArrayToBoard(char** destination, const char source[board_size][board_size]);
void printShipStatus(const Player& player);
//execution
int main(){
srand(static_cast<unsigned int>(time(nullptr)));
cout << "====================================\n";
cout << "====================================\n";
cout << "     Definitely Not Battleship\n";
cout << "Created by Dagan Vasquez for CSC-5-17A\n";
cout << "    Professor Mark Lehr's Class\n";
cout << "          11/12/26 Build\n";
cout << "====================================\n";
cout << "====================================\n";
Player player = createPlayer("Player");
Player computer = createPlayer("Computer");
int choice;
cout << "1. New Game\n";
cout << "2. Load Game\n";
choice = getIntInput("Enter option: ", 1, 2);
int turn = 0;
if (choice == 2){
if (!loadGame(&player, &computer, &turn,"not_battleship_save.dat")){
cout << "\nNo valid save file found.\n";
cout << "\nStarting a new game.\n\n";
setupGame(&player, &computer);
}
}
else{
setupGame(&player, &computer);
}
bool gameOver = false;
while (!gameOver){
cout << "\nYour Turn:\n";
cout << "\n----------\n";
cout << "\nYour Board:\n";
displayBoard(player.board, false);
cout << "\n----------\n";
cout << "\nEnemy Board:\n";
displayBoard(computer.board, true);
cout << "\n----------\n";
printShipStatus(player);
playerTurn(&player, &computer);
if (allShipsSunk(&computer)){
cout <<"\nAll enemy ships have been sunk, you win the game!!!\n";
gameOver = true;
break;
}
cout << "\nEnter for Computer's Turn.\n";
cin.ignore(1000, '\n');
cin.get();
cout << "\nComputer's Turn:\n";
cout << "\n----------\n";
computerTurn(&computer, &player);
if (allShipsSunk(&player)){
cout <<"\n All of your ships have been sunk. You lost the game :(\n";
gameOver = true;
break;
}
turn++;
cout << "\nDo you want to save the game? (y/n): ";
char saveChoice;
cin >> saveChoice;
if (saveChoice == 'y' || saveChoice == 'Y'){
if (saveGame(player, computer, turn, "not_battleship_save.dat")){
cout << "Game saved successfully.\n";
}
}
}
cout <<"Thank you for playing Definitely Not Battleship!\n";
//destroy dynamically allocated resources to avoid memory leaks
destroyPlayer(&player);
destroyPlayer(&computer);
return 0;
}
//dynamic memory functions
//allocate 2d array for 'char** board' and dynamically allocated 'board_size'
char** allocateBoard(){
char** board = new char*[board_size];
for (int i = 0; i < board_size; i++){
board[i] = new char[board_size];
}
return board;
}
//deallocate 2d array
void deallocateBoard(char** board){
if (board == nullptr) return;
for (int i = 0; i < board_size; i++){
delete[]board[i];
}
delete[]board;
}
void clearBoard(char** board){
for (int row = 0; row < board_size; row++){
for (int column = 0; column < board_size; column++){
board[row][column] = WATER;
}
}
}
//ship functions
//returns a structure by value
Ship createShip(const char name[], int length){
Ship ship{};
//copy c string to structure
strncpy(ship.name, name, max_name -1);
ship.name[max_name -1] = '\0';
ship.length = length;
ship.hits = 0; 
ship.sunk = false;
ship.positions = nullptr;
return ship;
}
//receive structure through pointer
void allocateShipPositions(Ship* ship){
ship->positions = new int[ship->length][2];
for (int i = 0; i < ship->length; i++){
ship->positions[i][0] = -1;
ship->positions[i][1] = -1;
}
}
//receives a structure through pointer and deletes allocated dynamic memory
void deallocateShip(Ship* ship){
delete[] ship->positions;
ship->positions = nullptr;
}
//player functions
Player createPlayer(const string& name){
Player player;
//std::string
player.name = name;
//dynamically allocate board
player.board = allocateBoard();
//dynamically allocate array of structures
player.ships = new Ship[num_ships];
player.ships_remaining = num_ships;
clearBoard(player.board);
const char* names[num_ships] = {"Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer"};
const int lengths[num_ships] = {5, 4, 3, 3, 2};
for (int i = 0; i < num_ships; i++){
//accessing dynamically allocated structure
//using pointer offset notion
Ship* currentShip = player.ships + i;
*currentShip = createShip(names[i], lengths[i]);
allocateShipPositions(currentShip);
}
return player;
}
void initializePlayer(Player* player){
clearBoard(player->board);
for (int i = 0; i < num_ships; i++){
player->ships[i].hits = 0; 
player->ships[i].sunk = false;
}
player->ships_remaining = num_ships;
}
//receives structure by pointer
void destroyPlayer(Player* player){
if (player == nullptr) return;
//delete dynamically allocated ship positions arrays
for (int i = 0; i < num_ships; i++){
deallocateShip(player->ships + i);
}
//delete dynamic array of ship structures
delete[] player->ships;
player->ships = nullptr;
//delete dynamic 2d board
deallocateBoard(player->board);
player->board = nullptr;
}
//board display
void displayBoard(char** board, bool hideShips){
cout << "\n    ";
for (int column = 0; column < board_size; column++){
cout << setw(2) << column + 1 << " ";
}
cout << "\n";
for (int row = 0; row < board_size; row++){
cout << setw(2) << row + 1 << " ";
for (int column = 0; column < board_size; column++){
char value = board[row][column];
if(hideShips && value == SHIP){
value = WATER;
}
cout << " " << value << " "; 
}
cout << "\n";
}
}
//ship placement
bool isValidPlacement(Player* player, int shipIndex, int row, int column, char direction){
int length = player->ships[shipIndex].length;
for (int i = 0; i < length; i++){
int newRow = row;
int newColumn = column;
if (direction == 'H')
newColumn += i;
else
newRow += i;
if (newRow < 0 || newRow >= board_size || newColumn < 0 || newColumn >= board_size){
return false;
}
if (player->board[newRow][newColumn] != WATER){
return false;
}
}
return true;
}
bool placeShip(Player* player, int shipIndex, int row, int column, char direction){
Ship* ship = player->ships + shipIndex;
if (!isValidPlacement(player, shipIndex, row, column, direction)){
return false;
}
for (int i = 0; i < ship->length; i++){
int newRow = row;
int newColumn = column;
if (direction == 'H')
newColumn += i;
else
newRow += i;
player->board[newRow][newColumn] = SHIP;
//array pointer notation
ship->positions[i][0] = newRow;
ship->positions[i][1] = newColumn;
}
return true;
}
void placeAllPlayerShips(Player* player){
cout << "\nPlace your ships.\n";
for (int i = 0; i < num_ships; i++){
Ship* ship = player->ships + i;
cout << "\nShip: " << ship->name << " (" << ship->length << " spaces\n";
displayBoard(player->board, false);
int row = getIntInput("Starting Row (1-10): ", 1, 10);
int column = getIntInput("Starting Column (1-10): ", 1, 10);
char direction = getCharInput("Direction (H/V): ");
direction = static_cast<char>(toupper(direction));
while (direction != 'H' && direction != 'V'){
cout << "Please enter H for Horizontal or V for Vertical.\n";
direction = getCharInput("Direction (H/V): ");
direction = static_cast<char>(toupper(direction));
}
while (!placeShip(player, i, row -1, column -1, direction)){
cout << "Invalid Placement. Try Again.\n";
row = getIntInput("Starting Row (1-10): ", 1, 10);
column = getIntInput("Starting Column (1-10): ", 1, 10);
direction = getCharInput("Direction (H/V): ");
direction = static_cast<char>(toupper(direction));
}
}
}
//computer places ships randomly
void placeComputerShips(Player* player){
for (int i = 0; i < num_ships; i++){
bool placed = false;
while (!placed){
int row = rand() % board_size;
int column = rand() % board_size;
char direction;
if (rand() % 2 == 0)
direction = 'H';
else
direction = 'V';
placed = placeShip(player, i, row, column, direction);
}
}
}
//attack functions
bool attack(Player* defender, int row, int column){
if (row < 0 || row >= board_size || column < 0 || column >= board_size){
return false;
}
if (defender->board[row][column] == HIT || defender->board[row][column] == MISS){
return false;
}
if (defender->board[row][column] == SHIP){
defender->board[row][column] = HIT;
//search dynamically allocated array of structures
for (int i = 0; i < num_ships; i++){
Ship* ship = defender->ships + i;
for (int j = 0; j < ship->length; j++){
if (ship->positions[j][0] == row && ship->positions[j][1] == column){
ship->hits++;
if (ship->hits == ship->length){
ship->sunk = true;
defender->ships_remaining--;
cout << "You sunk the " << ship->name << "!\n";
}
else{
cout << "Hit!\n";
}
return true;
}
}
}
}
else{
defender->board[row][column] = MISS;
cout << "Miss!\n";
}
return true;
}
bool allShipsSunk(const Player* player){
return player->ships_remaining == 0;
}
//player turn
void playerTurn(Player* player, Player* computer){
int row;
int column;
while (true){
row = getIntInput("\nChoose enemy row (1-10): ", 1, 10);
column = getIntInput("Choose enemy column (1-10): ", 1, 10);
row--;
column--;
char current = computer->board[row][column];
if (current == HIT || current == MISS){
cout << "You have already attacked this coordinate, try again.\n";
continue;
}
attack(computer, row, column);
break;
}
}
//computer turn
void computerTurn(Player* computer, Player* player){
int row;
int column;
do{
row = rand() % board_size;
column = rand() % board_size;
} while (player->board[row][column] == HIT || player->board[row][column] == MISS);
cout << "Computer attacks row " << row + 1 << ", column " << column + 1 << "\n";
char location = player->board[row][column];
attack(player, row, column); 
if (location == SHIP){
cout << "The enemy has hit your ship!\n";
}
}
//input functions
int getIntInput(const string& prompt, int min, int max){
int value;
while (true){
cout << prompt;
if (cin >> value && value >= min && value <= max){
return value;
}
cout << "Invalid input. Try again.\n";
cin.clear();
cin.ignore(1000, '\n');
}
}
char getCharInput(const string& prompt){
char value;
cout << prompt; 
cin >> value;
return value;
}
//game setup
void setupGame(Player* player, Player* computer){
initializePlayer(player);
initializePlayer(computer);
cout << "Enter your name: ";
cin.ignore(1000, '\n');
getline(cin, player->name);
//std::string to c-string
strncpy(player->ships[0].name, "Carrier", max_name - 1);
player->ships[0].name[max_name -1] = '\0';
placeAllPlayerShips(player);
cout << "\nEnemy is placing ships...\n";
placeComputerShips(computer);
cout << "Computer ships placed.\n";
}
//binary file save/load
//dynamic board into a fixed-size array for saving structure to written binary file
void copyBoardToArray(char destination[board_size][board_size], char** source){
for (int row = 0; row < board_size; row++){
for (int column = 0; column < board_size; column++){
destination[row][column] = source[row][column];
}
}
}
//copy fixed-size array back into dynamically allocated board
void copyArrayToBoard(char** destination, const char source[board_size][board_size]){
for (int row = 0; row < board_size; row++){
for (int column = 0; column < board_size; column++){
destination[row][column] = source[row][column];
}
}
}
//value structure
GameState createGameState(const Player& player, const Player& computer, int turn){
GameState state{};
state.turn = turn;
state.game_over = 0;
//std string to c string
strncpy(state.player_name, player.name.c_str(), max_name - 1);
state.player_name[max_name - 1] = '\0';
copyBoardToArray(state.player_board, player.board);
copyBoardToArray(state.computer_board, computer.board);
state.player_ships_remaining = player.ships_remaining;
state.computer_ships_remaining = computer.ships_remaining;
return state;
}
//save game
bool saveGame(const Player& player, const Player& computer, int turn, const char filename[]){
GameState state = createGameState(player, computer, turn);
ofstream file(filename, ios::binary);
if (!file){
cout << "Unable to open save file.\n";
return false;
}
//Binary write
file.write(reinterpret_cast<const char*>(&state), sizeof(GameState));
file.close();
return true;
}
//load game
bool loadGame(Player* player, Player* computer, int* turn, const char filename[]){
ifstream file(filename, ios::binary);
if (!file){
return false;
}
GameState state{};
//binary read
file.read(reinterpret_cast<char*>(&state), sizeof(GameState));
if (!file){
file.close();
return false;
}
file.close();
applyGameState(state, player, computer, turn);
return true;
}
//apply loaded state
void applyGameState(const GameState& state, Player* player, Player* computer, int* turn){
*turn = state.turn;
//convert c string back to std string
player->name = state.player_name;
copyArrayToBoard(player->board, state.player_board);
copyArrayToBoard(computer->board, state.computer_board);
player->ships_remaining = state.player_ships_remaining;
computer->ships_remaining = state.computer_ships_remaining;
//reconstruct ship hit/sunk information from board
for (int p = 0; p < 2; p++){
Player* current_player;
if (p == 0)
current_player = player;
else
current_player = computer;
for (int i = 0; i < num_ships; i++){
Ship* ship = current_player->ships + i;
ship->hits = 0; 
ship->sunk = false;
for (int j = 0; j < ship->length; j++){
int row = ship->positions[j][0];
int column = ship->positions[j][1];
if (row >= 0 && column >= 0){
if (current_player->board[row][column] == HIT){
ship->hits++;
}
}
}
if (ship->hits == ship->length){
ship->sunk = true;
}
}
}
}
//ship status
void printShipStatus(const Player& player){
cout << "\nYour Ships:\n";
//pointer to first structure
Ship* ptr = player.ships;
for (int i = 0; i < num_ships; i++){
//pointer arithmetic (ptr + i points to the i-th ship)
Ship* ship = ptr + i;
cout << " " << ship->name << " - "; 
if (ship->sunk){
cout << "Sunk\n";
}
else{
cout << "Alive\n";
}
cout << "\n";
}
}