#include "game.h"
#include <QApplication>
#include <cstdlib>
#include <cstdio>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"failed line %d\n",__LINE__); std::abort(); } } while(false)

// 仅在测试目标中链接，模拟指定轮数，不实现棋盘算法。
static int remaining;
static bool dead, rescue;
void Game::generateBoard() { board_[0][0]=1; board_[0][1]=2; }
bool Game::findMatches(bool (&m)[MaxSize][MaxSize]) const
{
    m[0][0] = remaining > 0;
    return m[0][0];
}
int Game::removeMatches(const bool (&)[MaxSize][MaxSize])
{
    CHECK(state_ == State::Resolving);
    undo();
    newGame();
    CHECK(state_ == State::Resolving);
    return remaining-- == 2 ? 3 : 4;
}
void Game::dropAndFill() { board_[2][2]=5; }
bool Game::hasValidMove() { return !dead; }
bool Game::shuffleBoard() { return rescue; }

struct TurnTest {
    // 固定交换位置，验证整个回合的提交和回滚。
    static void run()
    {
        Game g(3,3);
        auto play = [&](int n) {
            remaining=n;
            g.trySwap({0,0},{0,1});
            CHECK(g.state_ == Game::State::Ready);
        };
        remaining=2;
        g.trySwap({-1,0},{0,0});
        g.trySwap({0,0},{3,0});
        g.trySwap({0,0},{0,2});
        play(0);
        CHECK(g.board_[0][0]==1 && g.board_[0][1]==2 && g.undoStack_.empty());
        play(2);
        CHECK(g.score_==110 && g.undoStack_.size()==1 && g.board_[0][0]==2);
        g.undo();
        CHECK(!g.score_ && !g.board_[2][2] && g.board_[0][0]==1);
        play(101);
        CHECK(!g.score_ && g.undoStack_.empty());
        dead=true;
        play(1);
        CHECK(!g.score_ && g.undoStack_.empty());
        rescue=true;
        for(int i=0;i<33;++i) play(1);
        CHECK(g.undoStack_.size()==32 && g.score_==1320);
        for(int i=0;i<33;++i) g.undo();
        CHECK(g.score_==40 && g.board_[0][0]==2);
        play(1);
        g.newGame();
        CHECK(!g.score_ && g.undoStack_.empty());
    }
};

int main(int argc,char **argv)
{
    QApplication app(argc,argv);
    TurnTest::run();
}
