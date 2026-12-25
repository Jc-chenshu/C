/*
 * baiji.cj —— 百钱买百鸡（与同目录 baiji.c 对照）
 * 编译：cjc -o baiji_cj.exe baiji.cj
 */

// 右对齐补空格到 2 位，对应 C 的 printf("%2d", v)
func pad2(v: Int64): String {
    var s = "${v}"
    while (s.size < 2) {
        s = " " + s
    }
    return s
}

main(): Int64 {
    var cock = 0
    while (cock <= 20) {                        // 公鸡最多 20 只（100 / 5）
        var hen = 0
        while (hen <= 33) {                     // 母鸡最多 33 只（100 / 3）
            let chick = 100 - cock - hen        // 剩下的小鸡
            if (chick % 3 == 0 && cock * 5 + hen * 3 + chick / 3 == 100) {
                println("公鸡 ${pad2(cock)} 只, 母鸡 ${pad2(hen)} 只, 小鸡 ${pad2(chick)} 只")
            }
            hen += 1
        }
        cock += 1
    }
    return 0
}
