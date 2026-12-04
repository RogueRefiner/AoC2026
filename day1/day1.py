from collections import defaultdict


def read_file(filename: str) -> list[tuple(int, int)]:
    counter = defaultdict(int)

    with open(filename, "r") as lines:
        for line in lines:
            counter[int(line)] += 1

    return sorted(counter.items(), key=lambda x: x[1], reverse=True)


def product_of_first_or_last_N(
    srted: list[tuple(int, int)], reverse: bool = False, n: int = 3
) -> int:
    ret = 1
    if reverse:
        srted.reverse()

    for i in range(n):
        ret *= srted[i][0]

    return ret


def task1(filename: str) -> int:
    srted = read_file(filename)
    return product_of_first_or_last_N(srted)


def task2(filename: str) -> int:
    srted = read_file(filename)
    return product_of_first_or_last_N(srted, True)


if __name__ == "__main__":
    FILES = ["testinput", "input"]

    print(f"Task1: {task1(FILES[1])}")
    print(f"Task2: {task2(FILES[1])}")
