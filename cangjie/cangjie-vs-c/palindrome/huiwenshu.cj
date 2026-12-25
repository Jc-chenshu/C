/*
 * huiwenshu.cj —— 判断回文数（与同目录 huiwenshu.c 对照）
 * 编译：cjc -o huiwenshu_cj.exe huiwenshu.cj
 */

import std.convert.*

// 判断 n 是否为回文数（正读倒读一样，如 121、12321）
// 思路：把各位数字倒过来得到 rev，rev 与 n 相等就是回文数
func isPalindrome(n: Int64): Bool {
    if (n < 0) {
        return false            // 负数带负号，倒过来不一样，不算回文数
    }

    var m = n
    var rev: Int64 = 0
    while (m > 0) {
        rev = rev * 10 + m % 10     // 取出末位，接到 rev 的末尾
        m /= 10                     // 去掉末位
    }

    return rev == n
}

main(): Int64 {
    print("请输入一个整数: ")
    let n = Int64.parse(readln())

    if (isPalindrome(n)) {
        println("${n} 是回文数")
    } else {
        println("${n} 不是回文数")
    }
    return 0
}
