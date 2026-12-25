import std.collection.ArrayList

main(): Int64 {
    let b = ArrayList<Int64>([0])
    let h = readln().split(", ")
    for (x in h) {
        if (x == "y") {
            b.add(1)
        } else {
            b.add(0)
        }
    }
    print("$b[6]*32+b[5]*16+b[4]*8+b[3]*4+b[2]*2+b[1]*1")
    return 0
}
