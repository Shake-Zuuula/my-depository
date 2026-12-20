//Definitely Not Battleship ver. 2.5,
//built off of Definitely Not Battleship ver. 1.0
//C++ knock-off battleship game
//Dagan Vasquez
//CSC-5-17A 48381 Project 2
//Professor Mark Lehr
//December 18 2026
//Final Project

//System Libraries

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

//Constants

namespace battleship {

constexpr int N=10, FLEET=5, MAX_NAME=32, MAX_POS=5;
constexpr char WATER='.', SHIP='S', HIT='X', MISS='O';
constexpr const char* SAVE_FILE="not_battleship_saves_4.txt";
//Template input validation
template<typename T> T readNumber(const std::string& prompt,T low,T high) {
    T v {
    }
    ;
    for(;;) {
        std::cout<<prompt;
        if(std::cin>>v && v>=low && v<=high) return v;
        std::cout<<"Invalid input. Enter a value from "<<low<<" to "<<high<<".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        }
    }
    std::string readLine(const std::string& prompt) {
        std::string s;
        std::cout<<prompt;
        std::getline(std::cin>>std::ws,s);
        return s;
    }
    char readDirection() {
        char d;
        for(;;) {
            std::cout<<"Direction (H/V): ";
            if(std::cin>>d) {
                d=static_cast<char>(std::toupper(static_cast<unsigned char>(d)));
                if(d=='H'||d=='V')return d;
            }
            std::cout<<"Enter H or V.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        }
    }
    //Structures
    struct Coordinate  {
        int row=0,col=0;
        bool operator==(const Coordinate& o)const {
            return row==o.row&&col==o.col;
        }
        bool operator!=(const Coordinate& o)const {
            return !(*this==o);
        }
        friend std::ostream& operator<<(std::ostream& out,const Coordinate& c) {
            return out<<'('<<c.row+1<<", "<<c.col+1<<')';
        }
    }
    ;
    //C-string ship name and dynamic coordinate array owned by this structure
    //Rule-of-Five operations with deep value semantics
    struct Ship  {
        char name[MAX_NAME] {
        }
        ;
        int length=0,hits=0;
        bool sunk=false;
        int (*positions)[2]=nullptr;
        Ship()=default;
        Ship(const char* n,int len):length(len) {
            std::strncpy(name,n,MAX_NAME-1);
            if(len>0)positions=new int[len][2] {
            }
            ;
        }
        Ship(const Ship& o):length(o.length),hits(o.hits),sunk(o.sunk) {
            std::memcpy(name,o.name,MAX_NAME);
            if(length) {
                positions=new int[length][2];
                for(int i=0;i<length;++i) {
                    positions[i][0]=o.positions[i][0];
                    positions[i][1]=o.positions[i][1];
                }
            }
        }
        Ship& operator=(const Ship& o) {
            if(this!=&o) {
                Ship tmp(o);
                swap(tmp);
            }
            return *this;
        }
        Ship(Ship&& o)noexcept:length(o.length),hits(o.hits),sunk(o.sunk),positions(o.positions) {
            std::memcpy(name,o.name,MAX_NAME);
            o.length=0;
            o.positions=nullptr;
            o.name[0]='\0';
        }
        Ship& operator=(Ship&& o)noexcept {
            if(this!=&o) {
                delete[] positions;
                std::memcpy(name,o.name,MAX_NAME);
                length=o.length;
                hits=o.hits;
                sunk=o.sunk;
                positions=o.positions;
                o.length=0;
                o.positions=nullptr;
                o.name[0]='\0';
            }
            return *this;
        }
        ~Ship() {
            delete[] positions;
        }
        void swap(Ship& o)noexcept {
            std::swap(length,o.length);
            std::swap(hits,o.hits);
            std::swap(sunk,o.sunk);
            std::swap(positions,o.positions);
            char tmp[MAX_NAME];
            std::memcpy(tmp,name,MAX_NAME);
            std::memcpy(name,o.name,MAX_NAME);
            std::memcpy(o.name,tmp,MAX_NAME);
        }
        void setPosition(int i,Coordinate c) {
            positions[i][0]=c.row;
            positions[i][1]=c.col;
        }
        Coordinate position(int i)const {
            return  {
                positions[i][0],positions[i][1]
            }
            ;
        }
        bool contains(Coordinate c)const {
            for(int i=0;i<length;++i)if(position(i)==c)return true;
            return false;
        }
        friend std::ostream& operator<<(std::ostream& out,const Ship& s) {
            return out<<s.name<<" ("<<s.length<<"): "<<(s.sunk?"SUNK":std::to_string(s.hits)+" hit(s)");
        }
    }
    ;
    //Board is a structure with dynamically allocated rows.
    struct Board  {
        char** cells=nullptr;
        Board() {
            cells=new char*[N];
            int made=0;
            try {
                for(;made<N;++made) {
                    cells[made]=new char[N];
                    std::fill(cells[made],cells[made]+N,WATER);
                }
            }
            catch(...) {
                while(made)delete[] cells[--made];
                delete[] cells;
                cells=nullptr;
                throw;
            }
        }
        Board(const Board& o):Board() {
            for(int r=0;r<N;++r)std::copy(o.cells[r],o.cells[r]+N,cells[r]);
        }
        Board& operator=(const Board& o) {
            if(this!=&o)for(int r=0;r<N;++r)std::copy(o.cells[r],o.cells[r]+N,cells[r]);
            return *this;
        }
        Board(Board&& o)noexcept:cells(o.cells) {
            o.cells=nullptr;
        }
        Board& operator=(Board&& o)noexcept {
            if(this!=&o) {
                release();
                cells=o.cells;
                o.cells=nullptr;
            }
            return *this;
        }
        ~Board() {
            release();
        }
        void release() {
            if(cells) {
                for(int r=0;r<N;++r)delete[] cells[r];
                delete[] cells;
                cells=nullptr;
            }
        }
        void clear() {
            for(int r=0;r<N;++r)std::fill(cells[r],cells[r]+N,WATER);
        }
        bool inBounds(Coordinate c)const {
            return c.row>=0&&c.row<N&&c.col>=0&&c.col<N;
        }
        char& at(Coordinate c) {
            if(!inBounds(c))throw std::out_of_range("Board coordinate out of range");
            return cells[c.row][c.col];
        }
        char at(Coordinate c)const {
            if(!inBounds(c))throw std::out_of_range("Board coordinate out of range");
            return cells[c.row][c.col];
        }
        void display(bool hide=false)const {
            std::cout<<"\n    ";
            for(int c=0;c<N;++c)std::cout<<std::setw(2)<<c+1<<' ';
            std::cout<<'\n';
            for(int r=0;r<N;++r) {
                std::cout<<std::setw(2)<<r+1<<"  ";
                for(int c=0;c<N;++c) {
                    char x=cells[r][c];
                    if(hide&&x==SHIP)x=WATER;
                    std::cout<<' '<<x<<"  ";
                }
                std::cout<<'\n';
            }
        }
    }
    ;
    struct Player  {
        std::string name;
        bool human=false;
        Board board;
        Ship* ships=nullptr;
        int shipCount=FLEET,shipsRemaining=FLEET;
        Player(std::string n,bool h):name(std::move(n)),human(h),ships(new Ship[FLEET]) {
            const char* names[FLEET]= {
                "Carrier","Battleship","Cruiser","Submarine","Destroyer"
            }
            ;
            int lens[FLEET]= {
                5,4,3,3,2
            }
            ;
            for(int i=0;i<FLEET;++i)ships[i]=Ship(names[i],lens[i]);
        }
        Player(const Player&)=delete;
        Player& operator=(const Player&)=delete;
        virtual ~Player() {
            delete[] ships;
        }
        void reset() {
            board.clear();
            shipsRemaining=shipCount;
            const char* names[FLEET]= {
                "Carrier","Battleship","Cruiser","Submarine","Destroyer"
            }
            ;
            int lens[FLEET]= {
                5,4,3,3,2
            }
            ;
            for(int i=0;i<FLEET;++i)ships[i]=Ship(names[i],lens[i]);
        }
        bool validPlacement(int i,Coordinate start,char d)const {
            if(i<0||i>=shipCount||(d!='H'&&d!='V'))return false;
            for(int j=0;j<ships[i].length;++j) {
                Coordinate c {
                    start.row+(d=='V'?j:0),start.col+(d=='H'?j:0)
                }
                ;
                if(!board.inBounds(c)||board.at(c)!=WATER)return false;
            }
            return true;
        }
        bool placeShip(int i,Coordinate start,char d) {
            if(!validPlacement(i,start,d))return false;
            for(int j=0;j<ships[i].length;++j) {
                Coordinate c {
                    start.row+(d=='V'?j:0),start.col+(d=='H'?j:0)
                }
                ;
                board.at(c)=SHIP;
                ships[i].setPosition(j,c);
            }
            return true;
        }
        bool receiveAttack(Coordinate c) {
            if(!board.inBounds(c))return false;
            char& cell=board.at(c);
            if(cell==HIT||cell==MISS)return false;
            if(cell==WATER) {
                cell=MISS;
                std::cout<<"Miss!\n";
                return true;
            }
            cell=HIT;
            for(int i=0;i<shipCount;++i)if(ships[i].contains(c)) {
                bool was=ships[i].sunk;
                ++ships[i].hits;
                ships[i].sunk=ships[i].hits==ships[i].length;
                if(!was&&ships[i].sunk) {
                    --shipsRemaining;
                    std::cout<<"The "<<ships[i].name<<" was sunk!\n";
                }
                else std::cout<<"Hit!\n";
                return true;
            }
            throw std::logic_error("Ship cell has no matching ship position");
        }
        bool allSunk()const {
            return shipsRemaining==0;
        }
        virtual void placeFleet()=0;
        virtual Coordinate chooseAttack()=0;
    }
    ;
    struct HumanPlayer:Player  {
        explicit HumanPlayer(std::string n):Player(std::move(n),true) {
        }
        void placeFleet()override {
            std::cout<<"\nPlace your fleet.\n";
            for(int i=0;i<shipCount;++i) {
                bool ok=false;
                while(!ok) {
                    board.display();
                    std::cout<<"\n"<<ships[i]<<"\n";
                    int r=readNumber<int>("Starting row (1-10): ",1,10)-1;
                    int c=readNumber<int>("Starting column (1-10): ",1,10)-1;
                    ok=placeShip(i,{r,c},readDirection());
                    if(!ok)std::cout<<"Invalid or overlapping placement.\n";
                }
            }
        }
        Coordinate chooseAttack()override {
            return  {
                readNumber<int>("Target row (1-10): ",1,10)-1,readNumber<int>("Target column (1-10): ",1,10)-1
            }
            ;
        }
    }
    ;
    struct ComputerPlayer:Player  {
        std::mt19937 rng {
            std::random_device {
            }
            ()
        }
        ;
        explicit ComputerPlayer(std::string n):Player(std::move(n),false) {
        }
        Coordinate randomCoord() {
            std::uniform_int_distribution<int>d(0,N-1);
            return  {
                d(rng),d(rng)
            }
            ;
        }
        void placeFleet()override {
            for(int i=0;i<shipCount;++i)while(!placeShip(i,randomCoord(),randomCoord().row%2?'H':'V')) {
            }
        }
        Coordinate chooseAttack()override {
            return randomCoord();
        }
    }
    ;
    //'Snapshots' use fixed-size value-only structures. Safe to pass by value.
    struct ShipSnapshot  {
        char name[MAX_NAME] {
        }
        ;
        int length=0,hits=0;
        bool sunk=false;
        int positions[MAX_POS][2] {
        }
        ;
    }
    ;
    struct PlayerSnapshot  {
        char name[64] {
        }
        ;
        char board[N][N] {
        }
        ;
        int shipsRemaining=FLEET;
        ShipSnapshot ships[FLEET] {
        }
        ;
    }
    ;
    struct GameSnapshot  {
        char saveName[64] {
        }
        ;
        int turn=0;
        PlayerSnapshot human,computer;
    }
    ;
    void copyText(char* dst,std::size_t cap,const std::string& src) {
        std::strncpy(dst,src.c_str(),cap-1);
        dst[cap-1]='\0';
    }
    PlayerSnapshot makeSnapshot(const Player& p) {
        PlayerSnapshot s {
        }
        ;
        copyText(s.name,sizeof s.name,p.name);
        for(int r=0;r<N;++r)for(int c=0;c<N;++c)s.board[r][c]=p.board.cells[r][c];
        s.shipsRemaining=p.shipsRemaining;
        for(int i=0;i<FLEET;++i) {
            std::memcpy(s.ships[i].name,p.ships[i].name,MAX_NAME);
            s.ships[i].length=p.ships[i].length;
            s.ships[i].hits=p.ships[i].hits;
            s.ships[i].sunk=p.ships[i].sunk;
            for(int j=0;j<p.ships[i].length;++j) {
                auto c=p.ships[i].position(j);
                s.ships[i].positions[j][0]=c.row;
                s.ships[i].positions[j][1]=c.col;
            }
        }
        return s;
    }
    GameSnapshot makeSnapshot(const std::string& n,int turn,const Player& h,const Player& c) {
        GameSnapshot s {
        }
        ;
        copyText(s.saveName,sizeof s.saveName,n);
        s.turn=turn;
        s.human=makeSnapshot(h);
        s.computer=makeSnapshot(c);
        return s;
    }
    void restorePlayer(Player& p,const PlayerSnapshot& s) {
        p.name=s.name;
        p.board.clear();
        for(int r=0;r<N;++r)for(int c=0;c<N;++c) {
            char x=s.board[r][c];
            if(x!=WATER&&x!=SHIP&&x!=HIT&&x!=MISS)throw std::runtime_error("Invalid board data in save");
            p.board.cells[r][c]=x;
        }
        p.shipsRemaining=s.shipsRemaining;
        int remaining=0;
        for(int i=0;i<FLEET;++i) {
            const auto& x=s.ships[i];
            if(x.length!=p.ships[i].length||x.hits<0||x.hits>x.length||x.sunk!=(x.hits==x.length))throw std::runtime_error("Invalid ship state in save");
            std::strncpy(p.ships[i].name,x.name,MAX_NAME-1);
            p.ships[i].hits=x.hits;
            p.ships[i].sunk=x.sunk;
            for(int j=0;j<x.length;++j) {
                Coordinate c {
                    x.positions[j][0],x.positions[j][1]
                }
                ;
                if(!p.board.inBounds(c))throw std::runtime_error("Invalid ship coordinate in save");
                p.ships[i].setPosition(j,c);
                if(p.board.at(c)!=SHIP&&p.board.at(c)!=HIT)throw std::runtime_error("Ship position conflicts with board");
            }
            if(!x.sunk)++remaining;
            int hits=0;
            for(int j=0;j<x.length;++j)if(p.board.at(p.ships[i].position(j))==HIT)++hits;
            if(hits!=x.hits)throw std::runtime_error("Ship hit count conflicts with board");
            for(int k=0;k<i;++k)for(int a=0;a<x.length;++a)for(int b=0;b<p.ships[k].length;++b)if(p.ships[i].position(a)==p.ships[k].position(b))throw std::runtime_error("Overlapping saved ship positions");
        }
        if(remaining!=p.shipsRemaining)throw std::runtime_error("Ships remaining count conflicts with save");
    }
    struct SaveRepository  {
        std::vector<GameSnapshot> loadAll()const {
            std::ifstream in(SAVE_FILE);
            std::vector<GameSnapshot> v;
            if(!in)return v;
            std::string magic;
            int ver;
            if(!(in>>magic>>ver)||magic!="DBSAVES"||ver!=4)throw std::runtime_error("Invalid save file header");
            std::string marker;
            while(in>>marker) {
                if(marker!="RECORD")throw std::runtime_error("Malformed save file");
                GameSnapshot s {
                }
                ;
                std::string nm;
                if(!(in>>std::quoted(nm)>>s.turn))throw std::runtime_error("Truncated save");
                copyText(s.saveName,sizeof s.saveName,nm);
                readPlayer(in,s.human);
                readPlayer(in,s.computer);
                v.push_back(s);
            }
            return v;
        }
        void save(GameSnapshot state)const {
            auto all=loadAll();
            auto it=std::find_if(all.begin(),all.end(),[&](const GameSnapshot& x){return std::string(x.saveName)==state.saveName;});
            if(it==all.end())all.push_back(state);
            else *it=state;
            std::ofstream out(std::string(SAVE_FILE)+".tmp",std::ios::trunc);
            if(!out)throw std::runtime_error("Cannot write save file");
            out<<"DBSAVES 4\n";
            for(const auto& s:all) {
                out<<"RECORD "<<std::quoted(std::string(s.saveName))<<' '<<s.turn<<'\n';
                writePlayer(out,s.human);
                writePlayer(out,s.computer);
            }
            out.close();
            if(!out)throw std::runtime_error("Save write failed");
            std::remove(SAVE_FILE);
            if(std::rename((std::string(SAVE_FILE)+".tmp").c_str(),SAVE_FILE)!=0)throw std::runtime_error("Could not replace save file");
        }
        bool load(const std::string& n,GameSnapshot& out)const {
            for(const auto& s:loadAll())if(n==s.saveName) {
                out=s;
                return true;
            }
            return false;
        }
        std::vector<std::string> names()const {
            std::vector<std::string> v;
            for(const auto& s:loadAll())v.emplace_back(s.saveName);
            return v;
        }
        private:
        static void writePlayer(std::ostream& o,const PlayerSnapshot& p) {
            o<<"PLAYER "<<std::quoted(std::string(p.name))<<' '<<p.shipsRemaining<<'\n';
            for(auto& row:p.board) {
                for(char c:row)o<<c;
                o<<'\n';
            }
            for(auto& s:p.ships) {
                o<<"SHIP "<<std::quoted(std::string(s.name))<<' '<<s.length<<' '<<s.hits<<' '<<s.sunk;
                for(int j=0;j<s.length;++j)o<<' '<<s.positions[j][0]<<' '<<s.positions[j][1];
                o<<'\n';
            }
        }
        static void readPlayer(std::istream& in,PlayerSnapshot& p) {
            std::string m,n;
            if(!(in>>m>>std::quoted(n)>>p.shipsRemaining)||m!="PLAYER")throw std::runtime_error("Invalid player save");
            copyText(p.name,sizeof p.name,n);
            for(auto& row:p.board) {
                std::string line;
                if(!(in>>line)||line.size()!=N)throw std::runtime_error("Invalid saved board");
                std::copy(line.begin(),line.end(),row);
            }
            for(auto& s:p.ships) {
                int sunk;
                if(!(in>>m>>std::quoted(n)>>s.length>>s.hits>>sunk)||m!="SHIP"||s.length<2||s.length>MAX_POS)throw std::runtime_error("Invalid saved ship");
                copyText(s.name,sizeof s.name,n);
                s.sunk=sunk!=0;
                for(int j=0;j<s.length;++j)if(!(in>>s.positions[j][0]>>s.positions[j][1]))throw std::runtime_error("Missing ship positions");
            }
        }
    }
    ;
    struct Game  {
        HumanPlayer human {
            "Player"
        }
        ;
        ComputerPlayer computer {
            "Computer"
        }
        ;
        int turn=0;
        SaveRepository saves;
        void newGame() {
            human.reset();
            computer.reset();
            human.name=readLine("Enter your name: ");
            if(human.name.empty())human.name="Player";
            Player& h=human;
            Player& c=computer;
            h.placeFleet();
            std::cout<<"Computer is placing its fleet...\n";
            c.placeFleet();
            turn=0;
        }
        void restore(const GameSnapshot& s) {
            turn=s.turn;
            restorePlayer(human,s.human);
            restorePlayer(computer,s.computer);
        }
        void savePrompt() {
            std::string n=readLine("Save name (existing name updates that save): ");
            if(n.empty())n="Quick Save";
            saves.save(makeSnapshot(n,turn,human,computer));
            std::cout<<"Saved '"<<n<<"'.\n";
        }
        void play() {
            while(!human.allSunk()&&!computer.allSunk()) {
                std::cout<<"\n========== TURN "<<turn+1<<" ==========\nYour board:\n";
                human.board.display();
                std::cout<<"Enemy board:\n";
                computer.board.display(true);
                for(int i=0;i<FLEET;++i)std::cout<<human.ships[i]<<'\n';
                Coordinate t;
                do {
                    t=human.chooseAttack();
                    if(computer.board.at(t)==HIT||computer.board.at(t)==MISS)std::cout<<"Already fired there.\n";
                }
                while(computer.board.at(t)==HIT||computer.board.at(t)==MISS);
                std::cout<<"You attack "<<t<<": ";
                computer.receiveAttack(t);
                if(computer.allSunk())break;
                std::cout<<"Press ENTER for computer turn...";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
                std::cin.get();
                do {
                    t=computer.chooseAttack();
                }
                while(human.board.at(t)==HIT||human.board.at(t)==MISS);
                std::cout<<"Computer attacks "<<t<<": ";
                human.receiveAttack(t);
                ++turn;
                char a;
                std::cout<<"Save this game? (y/n): ";
                std::cin>>a;
                if(a=='y'||a=='Y')savePrompt();
            }
            std::cout<<(computer.allSunk()?"\nYou win!\n":"\nYou lost.\n");
        }
    }
    ;
    void selfTest() {
        Ship original("TestShip",3);
        original.setPosition(0,{1,2});
        original.setPosition(1,{1,3});
        original.setPosition(2,{1,4});
        Ship copied=original;
        copied.setPosition(0,{8,8});
        if(original.position(0)!=Coordinate{1,2}||copied.position(0)!=Coordinate{8,8})throw std::runtime_error("Ship deep-copy test failed");
        GameSnapshot a {
        }
        ;
        copyText(a.saveName,sizeof a.saveName,"Test A");
        a.turn=7;
        auto initPlayer=[](PlayerSnapshot& p,const char* name) {
            copyText(p.name,sizeof p.name,name);
            for(auto& row:p.board)std::fill(std::begin(row),std::end(row),WATER);
            p.shipsRemaining=FLEET;
            const char* names[FLEET]= {
                "Carrier","Battleship","Cruiser","Submarine","Destroyer"
            }
            ;
            int lens[FLEET]= {
                5,4,3,3,2
            }
            ;
            for(int i=0;i<FLEET;++i) {
                copyText(p.ships[i].name,MAX_NAME,names[i]);
                p.ships[i].length=lens[i];
                for(int j=0;j<lens[i];++j) {
                    p.ships[i].positions[j][0]=i*2;
                    p.ships[i].positions[j][1]=j;
                    p.board[i*2][j]=SHIP;
                }
            }
        }
        ;
        initPlayer(a.human,"Human");
        initPlayer(a.computer,"Computer");
        a.human.board[0][0]=HIT;
        a.human.ships[0].hits=1;
        SaveRepository repo;
        repo.save(a);
        GameSnapshot b=a;
        copyText(b.saveName,sizeof b.saveName,"Test B");
        b.turn=11;
        repo.save(b);
        GameSnapshot loaded {
        }
        ;
        if(!repo.load("Test A",loaded)||loaded.turn!=7||loaded.human.ships[0].positions[0][0]!=0||loaded.human.ships[0].positions[0][1]!=0)throw std::runtime_error("Multi-save persistence test failed");
        std::remove(SAVE_FILE);
        std::cout<<"4.0 self-test passed: deep-copy ownership and multiple named save records.\n";
    }
}
int main(int argc,char** argv) {
    using namespace battleship;
    if(argc>1&&std::string(argv[1])=="--self-test") {
        try {
            selfTest();
            return 0;
        }
        catch(const std::exception& e) {
            std::cerr<<"Self-test failed: "<<e.what()<<'\n';
            return 1;
        }
    }
    std::cout<<"========================================\n DEFINITELY NOT BATTLESHIP 2.5\n========================================\n";
    std::cout<<"Dagan Vasquez\nCSC-5-17A\nProfessor Mark Lehr\nDecember 19th 2026\n========================================\n";
    try {
        SaveRepository repo;
        int choice=readNumber<int>("1. New Game\n2. Load Saved Game\n3. List Saves\nChoose: ",1,3);
        Game game;
        if(choice==3) {
            auto v=repo.names();
            if(v.empty())std::cout<<"No saved games.\n";
            for(auto& n:v)std::cout<<" - "<<n<<'\n';
            return 0;
        }
        if(choice==2) {
            auto v=repo.names();
            if(v.empty()) {
                std::cout<<"No saves; starting new game.\n";
                game.newGame();
            }
            else {
                for(std::size_t i=0;i<v.size();++i)std::cout<<i+1<<". "<<v[i]<<'\n';
                int i=readNumber<int>("Load which save? ",1,static_cast<int>(v.size()));
                GameSnapshot s {
                }
                ;
                if(!repo.load(v[static_cast<std::size_t>(i-1)],s))throw std::runtime_error("Could not load selected save");
                game.restore(s);
            }
        }
        else game.newGame();
        game.play();
    }
    catch(const std::exception& e) {
        std::cerr<<"Error: "<<e.what()<<'\n';
        return 1;
    }
    return 0;
}
//PATCH NOTES:

//1) In ver 1.0, the game was unable to save ship positions, so ships in a loaded game could not be sunk and
//therefore the game could not be won or lost. To remedy this, version 2.0 introduced proper saving and loading of ship 
//positions, allowing the game to be played to completion with win and loss conditions properly enforced.

//2) In ver 1, structures had some form of functions but did not pass by value, leading to data corruption and unintended game behavior.
//In ver 2, structures are passed by value, ensuring data integrity and unintended side effects are at least minimized.

//3) Ver 1 had a binary file creation feature that could save one game state but could not save or load multiple saves.
//Ver 2 has a save repository that allows saving and loading multiple game states.

//4) The complimentary flow chart packaged in this submission should have not only been updated but also contain the draw.io source
//to improve readability.

//REQUIREMENT CHECKLIST:
//1) Authentic game, full states, playable
//2) Structures only, no classes
//3) Dynamic memory (new/delete)
//4) Dynamic memory inside structures
//5) Structures with functions
//6) Pointers arrays of structures
//7) C-strings and std::string
//8) Binary files, multiple records
//9) Input validation and robustness
//10) Formal write-up (see attached PDF)
//11) Annotated gameplay screenshots
//12) Concept check-off sheet
//13) Flowchart (draw.io)
//14) Pseudocode
//15) Development process
//16) Packaging

//I'll have to think of three hundred more lines of code and I don't know if I have it in me :(