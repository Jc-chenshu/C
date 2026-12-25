import std.convert

main(): Int64 {
    let text = readln()
    let array = text.splitWhitespace() // 自动按空格/多空格分割，不会有空元素
    println(array)

    let heads = Int64.parse(array[0])
    let legs = Int64.parse(array[1])

    let rabbits = (legs - heads * 2) / 2
    let chickens = heads - rabbits
    println("兔子数量：${rabbits}")
    println("鸡数量：${chickens}")
    return 0
}
