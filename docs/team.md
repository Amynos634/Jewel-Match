# 协作草案（尚未发布）

结构 PR 合并到 main 后，三人分别执行以下公共步骤，已有仓库只需在干净工作区切回 main 后 git pull --ff-only。

    git clone https://github.com/MengPaul07/Jewel-Match.git
    cd Jewel-Match

刘腾俊执行 git switch -c feature/board，先完成生成和扫描。严子宁执行 git switch -c feature/ui，先用数字盘调选中反馈。崔津硕执行 git switch -c test/gameplay，先写固定盘及预期，等规则与回合合并后运行。接口见 design.md。提交后用 git push -u origin HEAD 并向 main 提 PR。

## Issue 草案
|任务|负责人|关联文件|依赖|验收|
|---|---|---|---|---|
|1 拆分 Game|赵晨阳|src、CMakeLists.txt|Game|原窗口启动自检通过|
|2 生成初盘|刘腾俊|board.cpp|findMatches、hasValidMove|无三连且可走|
|3 扫描并入队消除|刘腾俊|board.cpp、queue.h|marked、Queue|十字只出队五次|
|4 按列下落补齐|刘腾俊|board.cpp|removeMatches|无零且原顺序不变|
|5 校验交换并回退|赵晨阳|game.cpp|findMatches|无效盘分栈均不变|
|6 调度级联计分|赵晨阳|game.cpp|dropAndFill|3、4 格累计 110|
|7 整步撤销|赵晨阳|stack.h、game.cpp|Snapshot|33 步淘汰最早一步|
|8 宝石与选中反馈|严子宁|gameview.cpp|refreshBoard|五类可区分、取消选中正确|
|9 检测合法步|刘腾俊|board.cpp|findMatches|死盘返回假且不改盘|
|10 固定盘验收|崔津硕|tests/、docs/testing.md|trySwap|四项最低测试附实测记录|
|11 提示与洗牌|刘腾俊、严子宁|board.cpp、gameview.cpp|hasValidMove、shuffleBoard，提示坐标接口待定|提示可走且洗牌后稳定|
|12 动画反馈|严子宁|gameview.cpp|State，需协调异步回调|播放期间禁止重复操作|
|13 集成回归|赵晨阳、崔津硕|src、tests/|各模块 PR|缺陷有复现步骤和复测结果|
|14 答辩整理|赵晨阳统筹，全员核对|docs/|提交历史和测试记录|可复演且贡献与提交一致|

## PR 描述草案
1. 拆分 Game 并明确接口。refactor/project-structure → main。移动窗口与棋盘函数，补齐构建清单和分工文档。原版与拆分版启动自检通过。棋盘仍为占位。请审查共享头文件和模块职责。
2. 实现回合结算与整步撤销。结构合并后 feature/turn → main。交换点校验、级联倍率、异常回滚、32 步历史和隔离测试。启动自检和 turn 测试通过。请复核满栈顺序，并在真实棋盘接入后重跑最低测试集。
