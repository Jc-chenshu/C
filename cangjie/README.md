# 仓颉（Cangjie）练习

华为仓颉语言的学习练习，以及与 C 语言的同题对比。

> 详细笔记见 [`cangjie-to-c-common-ground.md`](cangjie-to-c-common-ground.md)：从幻方的 Siamese 构造法讲起，对比 C 与仓颉的实现差异。

## `cangjie-vs-c/` —— 同一道题用 C 和仓颉各写一遍

| 题目 | C 版本 | 仓颉版本 |
|---|---|---|
| 百鸡问题 | `hundred-fowls/baiji.c` | `hundred-fowls/baiji.cj` |
| 幻方 | `magic-square/magic_square.c` | `magic-square/magic_square.cj` |
| 回文数 | `palindrome/huiwenshu.c` | `palindrome/huiwenshu.cj` |

## `learn-cangjie/` —— 仓颉入门小练习

| 文件 | 内容 |
|---|---|
| `hello.cj` | Hello World |
| `main.cj` | 鸡兔同笼：输入头和脚的数量，输出鸡和兔的数量 |
| `cjrab.cj` | 鸡兔同笼的另一种写法 |
| `caishuiz.cj` | 读入 y / n 序列并映射为 0 / 1 的课堂小练习 |
