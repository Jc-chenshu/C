/*
 * magic_square.cj —— 奇数阶幻方（Siamese 方法）
 * 与同目录 magic_square.c 一一对照的仓颉版本
 *
 * 编译：cjc -o magic_square.exe magic_square.cj
 * 运行：echo 3 | magic_square.exe
 */

import std.convert.*

const N: Int64 = 20

// 把整数右对齐补空格到 width 宽，替代 C 的 printf("%4d", v)
func pad(v: Int64, width: Int64): String {
    var s = "${v}"
    while (s.size < width) {
        s = " " + s
    }
    return s
}

main(): Int64 {
    let n = Int64.parse(readln())

    // C 版这一句没有，加上更安全：偶数阶用 Siamese 方法没有意义
    if (n % 2 == 0) {
        println("n 必须是奇数")
        return 1
    }

    // C 版是 a[N][N] 配 1 基下标（用到 a[1][1] ~ a[n][n]）。
    // 这里开 (N+1)×(N+1)，保留同样的 1 基写法，方便与 C 版逐行对照。
    var a = Array<Array<Int64>>(N + 1, repeat: Array<Int64>(N + 1, repeat: 0))
    var r = 0
    while (r <= N) {
        a[r] = Array<Int64>(N + 1, repeat: 0)   // 每行单独开，别共用同一块内存
        r += 1
    }

    var i = 1
    var j = (n + 1) / 2
    a[i][j] = 1

    var k = 2
    while (k <= n * n) {
        if (k % n == 1) {
            i = i + 1                       // 该往正下方走了
        } else {
            i = i - 1                       // 否则走右上方
            j = j + 1
        }
        if (i == 0) { i = n }               // 上出界 → 回绕到最后一行
        if (j == n + 1) { j = 1 }           // 右出界 → 回绕到第一列
        a[i][j] = k
        k += 1
    }

    i = 1
    while (i <= n) {
        j = 1
        while (j <= n) {
            print(pad(a[i][j], 4))
            j += 1
        }
        println("")
        i += 1
    }
    return 0
}
