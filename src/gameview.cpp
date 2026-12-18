/*主体逻辑*/

#include "game.h"
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

Game::Game(QWidget *parent)
    : Game(DefaultSize, DefaultSize, parent) {}

Game::Game(int rows, int cols, QWidget *parent)
    : QWidget(parent),
      rows_(qBound(3, rows, MaxSize)),
      cols_(qBound(3, cols, MaxSize))
{
    auto *layout = new QVBoxLayout(this);
    scoreLabel_ = new QLabel(this);
    layout->addWidget(scoreLabel_);

    // 创建棋盘格子按钮
    auto *grid = new QGridLayout;
    layout->addLayout(grid);
    for (int row = 0; row < rows_; ++row) {
        for (int col = 0; col < cols_; ++col) {
            auto *button = new QPushButton(this);
            button->setMinimumSize(36, 36);
            button->setCheckable(true);
            buttons_[row][col] = button;
            grid->addWidget(button, row, col);
            connect(button, &QPushButton::clicked, this, [this, row, col] {
                onCellClicked({row, col});
            });
        }
    }

    // 创建控制按钮
    auto *restart = new QPushButton(tr("Restart"), this);
    undoButton_ = new QPushButton(tr("Undo"), this);
    layout->addWidget(restart);
    layout->addWidget(undoButton_);
    connect(restart, &QPushButton::clicked, this, &Game::newGame);
    connect(undoButton_, &QPushButton::clicked, this, &Game::undo);
    newGame();
}

// 处理格子点击事件
void Game::onCellClicked(Cell cell)
{
    if (state_ != State::Ready)
        return;

    const int rowDistance = qAbs(selected_.row - cell.row);
    const int colDistance = qAbs(selected_.col - cell.col);
    if (selected_.row >= 0 && rowDistance + colDistance == 1) {
        const Cell first = selected_;
        selected_ = {-1, -1};
        trySwap(first, cell);
    } else if (rowDistance == 0 && colDistance == 0) {
        selected_ = {-1, -1};
    } else {
        selected_ = cell;
    }
    refreshBoard();
}

// 刷新棋盘显示
void Game::refreshBoard()
{
    scoreLabel_->setText(tr("Score: %1").arg(score_));
    undoButton_->setEnabled(state_ == State::Ready && !undoStack_.empty());
    for (int row = 0; row < rows_; ++row) {
        for (int col = 0; col < cols_; ++col) {
            auto *button = buttons_[row][col];
            const int gem = board_[row][col];
            button->setText(gem == 0 ? QStringLiteral("·") : QString::number(gem));
            button->setChecked(row == selected_.row && col == selected_.col);
            button->setEnabled(state_ == State::Ready);
        }
    }
}
