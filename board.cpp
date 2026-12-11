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

static void reverseLine(int line[4])
{
    for(int i=0;i<2;++i)
    {
        int t=line[i];
        line[i]=line[3-i];
        line[3-i]=t;
    }
}

static bool moveLine(int line[4],int &gained)
{
    bool moved=false;
    int temp[4]={0,0,0,0};
    int count = 0;
    for(int c=0;c<4;++c)
    {
        if(line[c]!=0)
            temp[count++]=line[c];
    }

    int result[4]={0,0,0,0};
    int out=0;
    int i=0;

    while(i<count)
    {
        if(i+1<count&&temp[i]==temp[i+1])
        {
            result[out++]=temp[i]*2;
            gained+=temp[i]*2;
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
        if(line[c]!=result[c])
        {
            moved=true;
        }
        line[c]=result[c];
    }

    return moved;
}
bool Board::move(Direction dir)
{
    bool moved=false;
    int gainedTotal=0;

    if(dir==Direction::Left||dir==Direction::Right)
    {
        for(int r=0;r<4;++r)
        {
            int line[4];
            for(int c=0;c<4;++c)
            {
                line[c]=grid[r][c];
            }
            if(dir==Direction::Right)
            {
                reverseLine(line);
            }

            int gained=0;
            bool lineMoved=moveLine(line,gained);
            if(dir==Direction::Right)
            {
                reverseLine(line);
            }

            for(int c=0;c<4;++c)
            {
                grid[r][c]=line[c];
            }

            moved=moved||lineMoved;
            gainedTotal+=gained;
        }
    }
    else
    {
        for (int c = 0; c < 4; ++c)
        {
            int line[4];
            for (int r = 0; r < 4; ++r)
                line[r] = grid[r][c];

            if (dir == Direction::Down)
                reverseLine(line);

            int gained = 0;
            bool lineMoved = moveLine(line, gained);

            if (dir == Direction::Down)
                reverseLine(line);

            for (int r = 0; r < 4; ++r)
                grid[r][c] = line[r];

            moved = moved || lineMoved;
            gainedTotal += gained;
        }
    }

    m_score+=gainedTotal;
    return moved;

}

bool Board::hasWon() const
{
    for(int r=0;r<4;++r)
    {
        for(int c=0;c<4;++c)
        {
            if(grid[r][c]>=2048)
                return true;
        }
    }
    return false;
}

bool Board::canMove() const
{
    for(int r=0;r<4;++r)
    {
        for(int c=0;c<4;++c)
        {
            if(grid[r][c]==0)
                return true;
            if(c<3 && grid[r][c]==grid[r][c+1])
            {
                return true;
            }
            if(r<3 && grid[r][c]==grid[r+1][c])
            {
                return true;
            }
        }
    }
    return false;
}
