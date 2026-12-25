import std.io

main() {
    println("请输入头和脚的数字并用空格隔开：");
    var input = std.io.stdin().readLine().unwrap();
    var parts = input.splitWhitespace();
    var a = parts[0].parseInt().unwrap();
    var b = parts[1].parseInt().unwrap();

    var rab = b - a * 2;
    var c = rab / 2;
    var ch = a - c;

    println("$ch $c");
}
