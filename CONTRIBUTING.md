# 协作
结构 PR 合并后克隆项目，已有克隆先保存工作，切换 main 后执行 git pull --ff-only。用 git switch -c 加 README 中自己的分支名。
公共头文件先协调，新增源文件登记 CMake，重要算法写中文注释。构建并运行 --smoke-test，提交自己的文件，推送个人分支后向 main 提 PR，附任务和实测结果。交叉审查后合并，禁止强推。
