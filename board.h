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
    bool move(Direction dir);
    int at(int r,int c) const;
    int score() const;

private:
    void spawnTile();

    int grid[4][4];
    int m_score;
};

#endif // BOARD_H
