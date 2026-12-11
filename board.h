#ifndef BOARD_H
#define BOARD_H

enum class Direction
{
    Left,
    Right,
    Up,
    Down
};

class Board
{
public:
    Board();

    void reset();
    void spawnTile();
    bool move(Direction dir);
    int at(int r,int c) const;
    int score() const;
    bool canMove() const;
    bool hasWon() const;

private:

    int grid[4][4];
    int m_score;
};

#endif // BOARD_H
