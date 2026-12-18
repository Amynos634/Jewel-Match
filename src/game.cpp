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
    auto inside = [this](Cell c) {
        return c.row >= 0 && c.row < rows_ && c.col >= 0 && c.col < cols_;
    };
    if (state_ != State::Ready || !inside(first) || !inside(second))
        return;
    if (qAbs(first.row-second.row) + qAbs(first.col-second.col) != 1)
        return;
    int &a = board_[first.row][first.col];
    int &b = board_[second.row][second.col];
    if (!a || !b || a == b)
        return;

    state_ = State::Swapping;
    Snapshot before{};
    before.score = score_;
    for (int r = 0; r < rows_; ++r)
        for (int c = 0; c < cols_; ++c)
            before.board[r][c] = board_[r][c];

    qSwap(a, b);
    bool marked[MaxSize][MaxSize]{};
    // 新形成的匹配必须经过至少一个交换点。
    if (!findMatches(marked) ||
        !(marked[first.row][first.col] || marked[second.row][second.col])) {
        qSwap(a, b);
        state_ = State::Ready;
        return;
    }

    state_ = State::Resolving;
    constexpr int maxRounds = 100;
    int round = 0;
    do {
        // 异常级联回滚整个回合，避免挤掉最早的有效历史。
        int count = ++round <= maxRounds ? removeMatches(marked) : 0;
        if (count <= 0 || count > rows_ * cols_) {
            restore(before);
            return;
        }
        score_ += 10LL * count * round;
        dropAndFill();
    } while (findMatches(marked));

    if (!hasValidMove() && !shuffleBoard()) {
        restore(before);
        return;
    }
    undoStack_.pushRecent(before);
    selected_ = {-1, -1};
    state_ = State::Ready;
}

// 每次只弹出一份完整回合快照。
void Game::undo()
{
    Snapshot snapshot{};
    if (state_ == State::Ready && undoStack_.pop(snapshot))
        restore(snapshot);
}

// 逐格复原，同时解除结算锁。
void Game::restore(const Snapshot &snapshot)
{
    state_ = State::Ready;
    for (int row = 0; row < rows_; ++row)
        for (int col = 0; col < cols_; ++col)
            board_[row][col] = snapshot.board[row][col];
    score_ = snapshot.score;
    selected_ = {-1, -1};
    refreshBoard();
}
