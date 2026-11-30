#include <iostream>
#include <limits>
#include <cassert>
#include "Random.h"

namespace Settings
{
    constexpr int g_consoleLines{ 25 };
}

class Tile{
private:
    // Zero represents the empty space on the board.
    int m_num { 0 };

public:
    Tile() = default;
    explicit Tile(int number)
        :m_num(number)
    {
    }

    bool isEmpty() const
    {
        return m_num == 0;
    }

    int getNum() const { return m_num; }
};

class Direction{
    public: 

        // Directions describe how the numbered tile moves, not how the empty space moves.
        enum Type{
            up,
            down,
            left,
            right,
            maxDirections
        };
    
        Direction(Type type) : m_type(type) {};

        // The tile next to the empty space moves in the opposite direction.
        Direction operator-() const {
            switch (m_type){
                case up: return Direction(down);
                case down: return Direction(up);
                case left: return Direction(right);
                case right: return Direction(left);
                default: break;
            }

            assert(0 && "Unsuported direction was passed!");
            
        }

        static Direction getRandomDirection()
        {
            Type random{ static_cast<Type>(Random::get(0, Type::maxDirections - 1)) };
            return Direction{ random };
        }

        Type getType() const
        {
            return m_type;
        }

    private:
        Type m_type{};
    
};

std::ostream& operator<<(std::ostream& stream, Tile tile)
{
    if (tile.getNum() > 9) // if two digit number
        stream << " " << tile.getNum() << " ";
    else if (tile.getNum() > 0) // if one digit number
        stream << "  " << tile.getNum() << " ";
    else if (tile.getNum() == 0) // if empty spot
        stream << "    ";
    return stream;
}

struct Point{

    // x is the column and y is the row; board storage is indexed [row][column].
    int x{};
    int y{};

    friend bool operator==(Point p1, Point p2){
        return p1.x==p2.x && p1.y == p2.y;
    }

    friend bool operator!=(Point p1, Point p2){
        return !(p1==p2);
    }

    Point getAdjacentPoint(Direction dir) const {
        switch (dir.getType())
        {
        case Direction::up: return Point{x, y-1};
        case Direction::down: return Point{x, y+1};
        case Direction::left: return Point{x-1, y};
        case Direction::right: return Point{x+1, y};
        default: break;
        }

        assert(0 && "Unsupported direction was passed!");
    return *this;
    }
};

class Board{
    private: 
        static constexpr int m_size{4};
        // The board starts in its solved state; randomize() shuffles it before play.
        Tile m_tiles[m_size][m_size]{
            Tile{ 1 }, Tile { 2 }, Tile { 3 } , Tile { 4 },
            Tile { 5 } , Tile { 6 }, Tile { 7 }, Tile { 8 },
            Tile { 9 }, Tile { 10 }, Tile { 11 }, Tile { 12 },
            Tile { 13 }, Tile { 14 }, Tile { 15 }, Tile { 0 } 
        };

    public:
        Board()=default;

        friend std::ostream& operator<<(std::ostream& stream, const Board& board){
            for (int i{0}; i<Settings::g_consoleLines; i++){
                std::cout << "\n";
            }

            for (int li{0}; li<m_size; li++){
                for (int ci{}; ci<m_size; ci++){
                    stream << board.m_tiles[li][ci];
                }
                stream << "\n";
            }
        
        return stream;
        }

        Point getEmptyTilePos() const{
            for(int y{}; y<m_size; ++y){
                for(int x{}; x<m_size; ++x){
                    if (m_tiles[y][x].isEmpty()){
                        return {x, y};
                    }
                }
            }

            assert(0 && "There is no empty tile in the board!!!");
        return { -1,-1 };
        }


        static bool isValidTilePos(Point pt)
        {
        return (pt.x>=0&&pt.x<m_size)&&(pt.y>=0&&pt.y<m_size);
        }

        void swapTiles(Point pt1, Point pt2)
        {
            std::swap(m_tiles[pt1.y][pt1.x], m_tiles[pt2.y][pt2.x]);
        }

        bool moveTile(Direction dir){
            Point emptyTile{getEmptyTilePos()};
            // Find the neighboring tile that can move in the requested direction.
            Point adj(emptyTile.getAdjacentPoint(-dir));

            if(!isValidTilePos(adj)){
                return false;
            }

            swapTiles(emptyTile, adj);
            return true;
        }

        friend bool operator==(const Board& f1, const Board& f2)
        {
            for (int y{};y<m_size;++y)
                for (int x{};x<m_size;++x)
                    if (f1.m_tiles[y][x].getNum() != f2.m_tiles[y][x].getNum())
                        return false;

        return true;
        }

        bool playerWon() const
        {
            // A solved board is the same arrangement as the board's initial state.
            static Board s_solved{};  
            return s_solved == *this;
        }

        void randomize(){
            // Make 1000 legal moves so the puzzle remains solvable.
            for (int i{0};i<1000;){
                if(moveTile(Direction::getRandomDirection())){
                    ++i;
                }
            }
        }

};

namespace UserInput{
    
    // WASD move tiles; q is handled separately as the quit command.
    bool IsValidCommand(char ch){
        return ch == 'w'
            || ch == 'a'
            || ch == 's'
            || ch == 'd'
            || ch == 'q';
    }

    void IgnoreLine(){
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char GetCharacter(){
        char operation{};
        std::cin >> operation;
        // Ignore any remaining characters on this input line.
        IgnoreLine();
        return operation;
    }

    char GetCommandFromUser(){
        char ch{};
        while(!IsValidCommand(ch)){
            ch = GetCharacter();
        }

    return ch;
    }

    Direction charToDirection(char ch){
        switch (ch)
        {
        case 'w': return Direction(Direction::up);
        case 's': return Direction(Direction::down);
        case 'd': return Direction(Direction::right);
        case 'a': return Direction(Direction::left);
        }

        assert(0 && "Unsupported direction was passed!");
    return Direction{ Direction::up };
    }
}

std::ostream& operator<<(std::ostream& stream, Direction dir){
    switch (dir.getType())
    {
    case Direction::up: return (stream<<"up");
    case Direction::down: return (stream<<"down");
    case Direction::left: return (stream<<"left");
    case Direction::right: return (stream<< "right");
    default:
        break;
    }

    assert(0 && "Unsupported direction was passed!");
    return (stream << "unknown direction");
}

int main(){
    Board board{};
    board.randomize();
    std::cout << board;

    // Continue until the board is solved or the player quits.
    while (!board.playerWon())
    {
        char ch{ UserInput::GetCommandFromUser() };

        // Handle non-direction commands
        if (ch == 'q')
        {
            std::cout << "\n\nBye!\n\n";
            return 0;
        }

        // Handle direction commands
        Direction dir{ UserInput::charToDirection(ch) };

        bool userMoved{ board.moveTile(dir) };
        if (userMoved)
            std::cout << board;
    }

    std::cout << "\n\nYou won!\n\n";
    return 0;
}