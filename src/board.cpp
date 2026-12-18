#include "game.h"
// TODO 初始化稳定可玩棋盘。
void Game::generateBoard() {}
// TODO 枚举相邻交换后恢复。
bool Game::hasValidMove() { return false; }
// TODO 重排至稳定可玩。
bool Game::shuffleBoard() { return false; }
bool Game::findMatches(bool (&marked)[MaxSize][MaxSize]) const
{
    // TODO: 扫描横纵三连，标记匹配格并返回是否找到匹配。
    for (auto &row : marked)
        for (bool &cell : row)
            cell = false;
    return false;
}

int Game::removeMatches(const bool (&marked)[MaxSize][MaxSize])
{
    //TODO: 移除标记的匹配格，返回消除的格子数。
    Q_UNUSED(marked);
    return 0;
}

void Game::dropAndFill()
{
    // TODO: 下落并填充新格子。
}
