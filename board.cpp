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
    if(dir!=Direction::Left)
        return false;

    bool moved=false;
    for(int r=0;r<4;++r)
    {
        int temp[4]={0,0,0,0};
        int count = 0;
        for(int c=0;c<4;++c)
        {
            if(grid[r][c]!=0)
                temp[count++]=grid[r][c];
        }

        int result[4]={0,0,0,0};
        int out=0;
        int i=0;

        while(i<count)
        {
            if(i+1<count&&temp[i]==temp[i+1])
            {
                result[out++]=temp[i]*2;
                m_score+=temp[i]*2;
                i+=2;
            }
            else
            {
                result[out++]=temp[i];
                i+=1;
            }
        }

        for(int c=0;c<4;++c)
        {
            if(grid[r][c]!=result[c])
            {
                moved=true;
            }
            grid[r][c]=result[c];
        }
    }

    return moved;
}
