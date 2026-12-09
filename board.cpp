#include "board.h"
#include<QRandomGenerator>

Board::Board() {
    reset();
}

void Board::reset()
{
    for(int r=0;r<4;++r)
    {
        for(int c=0;c<4;++c)
        {
            grid[r][c]=0;
        }
    }
    m_score=0;

    spawnTile();
    spawnTile();
}

int Board::at(int r,int c) const
{
    return grid[r][c];
}

int Board::score() const
{
    return m_score;
}

void Board::spawnTile()
{
    int emptyCount=0;
    for(int r=0;r<4;++r)
    {
        for(int c=0;c<4;++c)
        {
            if(grid[r][c]==0)
            {
                ++emptyCount;
            }
        }
    }

    if(emptyCount==0) return;

    auto *rng=QRandomGenerator::global();
    const int target=int(rng->bounded(emptyCount));
    const int value=(rng->bounded(10)==0)?4:2;

    int seen=0;
    for(int r=0;r<4;++r)
    {
        for(int c=0;c<4;++c)
        {
            if(grid[r][c]!=0)
            {
                continue;
            }
            if(seen==target)
            {
                grid[r][c]=value;
                return;
            }
            ++seen;
        }
    }
}

bool Board::move(Direction dir)
{
    Q_UNUSED(dir);
    return false;
}
