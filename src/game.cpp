#include "game.h"

// 结算期间拒绝重开，其他状态下清空历史并重新生成棋盘。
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

// 原生二维数组逐格复制，保留本次操作前的棋盘和累计分。
Game::Snapshot Game::snapshot() const
{
    Snapshot saved{};
    saved.score = score_;
    for (int r = 0; r < rows_; ++r)
        for (int c = 0; c < cols_; ++c)
            saved.board[r][c] = board_[r][c];
    return saved;
}

// 先检查边界，再以曼哈顿距离判断正交相邻，避免非法下标访问。
void Game::trySwap(Cell first, Cell second)
{
    auto inside = [this](Cell c) {
        return c.row >= 0 && c.row < rows_ && c.col >= 0 && c.col < cols_;
    };
    if (state_ != State::Ready || !inside(first) || !inside(second))
        return;
    if (qAbs(first.row - second.row) + qAbs(first.col - second.col) != 1)
        return;
    int &a = board_[first.row][first.col];
    int &b = board_[second.row][second.col];
    if (a < 1 || a > 5 || b < 1 || b > 5 || a == b)
        return;

    state_ = State::Swapping;
    const Snapshot before = snapshot();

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
    // 首轮倍率为 1。第 100 轮仍可正常得分，若还有匹配则整步回滚。
    int round = 0;
    do {
        if (++round > MaxCascadeRounds) {
            restore(before);
            return;
        }
        const int count = removeMatches(marked);
        if (count < 3 || count > rows_ * cols_) {
            restore(before);
            return;
        }
        score_ += qint64(PointsPerGem) * count * round;
        // 同步记录本轮的空位与补齐结果，供窗口在结算后回放。
        if (isVisible()) refreshBoard();
        dropAndFill();
        if (isVisible()) refreshBoard();
    } while (findMatches(marked));

    // 洗牌属于当前回合。等棋盘稳定可玩后才入栈，失败不会挤掉旧记录。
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
