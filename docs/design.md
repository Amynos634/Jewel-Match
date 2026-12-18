# Game 接口
坐标从零开始。generateBoard 初始化稳定可玩盘。findMatches 每次重置 marked，逐行逐列标记非零连续段并返回是否匹配。removeMatches 将标记坐标各入循环队列一次，出队清零并返回数量。dropAndFill 按列压实补满。hasValidMove 试交换后恢复，shuffleBoard 成功须稳定可玩。棋盘函数不碰分数和历史。
onCellClicked 交给 trySwap 同步处理，refreshBoard 读取最终状态。异步动画需另行协调。测试组用固定盘和补充序列验证真实棋盘算法。
