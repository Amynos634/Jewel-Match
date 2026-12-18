#include "game.h"
// 开始新游戏
void Game::newGame()
{
    if (state_ == State::Swapping || state_ == State::Resolving)
        return;

    score_ = 0;
    selected_ = {-1, -1};
    undoStack_.clear();
    state_ = State::Ready;
    for (int row = 0; row < rows_; ++row)
        for (int col = 0; col < cols_; ++col)
            board_[row][col] = 0;

    generateBoard();
    refreshBoard();
}

// 尝试交换两个格子
void Game::trySwap(Cell first, Cell second)
{
    // TODO: 校验交换、保存快照并推进消除与级联。
    Q_UNUSED(first);
    Q_UNUSED(second);
}


// 撤销上一步操作
void Game::undo()
{
    Snapshot snapshot{};
    if (state_ != State::Ready || !undoStack_.pop(snapshot))
        return;

    for (int row = 0; row < rows_; ++row)
        for (int col = 0; col < cols_; ++col)
            board_[row][col] = snapshot.board[row][col];
    score_ = snapshot.score;
    selected_ = {-1, -1};
    refreshBoard();
}
