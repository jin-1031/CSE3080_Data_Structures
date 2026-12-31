from pathlib import Path
from random import Random
from subprocess import run
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
rng = Random(3080)


def execute(name, data="", valid=True, cwd=None):
    p = run([work / name], input=data, text=True, capture_output=True,
            cwd=cwd or work, timeout=10)
    if p.returncode != (0 if valid else 1):
        raise AssertionError((name, data, p.stderr))
    return p.stdout.strip()


def test_hanoi():
    for n in range(1, 65):
        assert execute("hanoi", str(n)) == str(2**n - 1)
    for value in ["", "0", "-2", "65", "2.5", "abc", "2x"]:
        execute("hanoi", value, False)


def test_cards():
    cases = ["", "([)]", "(]", ")(", "()"*10, "["*20, "("*10 + ")"*10]
    for _ in range(500):
        cases.append("".join(rng.choices("()[]", k=rng.randrange(21))))
    for cards in cases:
        s = cards
        for left, right in ["(", ")"], ["[", "]"]:
            part = "".join(c for c in s if c in (left, right))
            while left+right in part:
                part = part.replace(left+right, "")
            if part:
                break
        assert execute("cards", cards+"\n") == str(int(not part)), cards
    for bad in ["("*21, "x", "(a)", "()"*11]:
        execute("cards", bad, False)


def test_matrix():
    execute("matrix_test")
    example = root / "Project3"
    result = execute("madd", cwd=example).splitlines()
    a, b = [[int(x) for x in (example / name).read_text().split()[2:]]
            for name in ("A.txt", "B.txt")]
    assert [int(x) for row in result[15:21] for x in row.split()] == [
        x+y for x, y in zip(a, b)]
    execute("madd", valid=False)
    (work / "A.txt").write_text("1 1 1")
    for data in ["0 1", "51 1", "1 1", "1 1 x", "1 2 0 0",
                 "1 1 2147483647", "1 1 2147483648"]:
        (work / "B.txt").write_text(data)
        execute("madd", valid=False)


if __name__ == "__main__":
    with TemporaryDirectory() as tmp:
        work = Path(tmp)
        for name, src in [("hanoi", "Project1/hanoi.c"), ("cards", "Project2/card_pair.c"),
                          ("madd", "Project3/madd.c"), ("matrix_test", "tests/matrix_test.c")]:
            run(["gcc", "-std=c17", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic",
                 root / src, "-o", work / name], check=True)
        for test in test_hanoi, test_cards, test_matrix:
            test()
            print(test.__name__, "PASS")
