# 创建仓库并和远程仓库关联

1.初始化 Git 仓库
在当前目录下初始化 Git，这会创建一个隐藏的 .git 文件夹：

`git init`

2.新建一个文件
创建一个简单的文件（例如 README.md），作为仓库的第一个文件：

`echo "# My Project" >> README.md`

3.将文件添加到暂存区
告诉 Git 你想把这个文件纳入版本控制：

`git add README.md`

4.如果要添加文件夹下的所有文件，可以使用 git add .
提交文件到本地仓库
提交暂存区的文件，并添加一条提交信息：

`git commit -m "Initial commit"`

5.重命名默认分支（推荐）
目前 GitHub 默认的主分支名称是 main，而本地初始化时可能是 master。为了保持一致，建议将本地分支重命名为 main：

`git branch -M main`

