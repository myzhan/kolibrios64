import random
import re

random.seed(5489)
assert(abs(random.random() - 0.8147236863931789) < 0.00000001)
state = random.getstate()
bad = state[:]
bad[0] = 9
bad[624] = -1
caught = 0
try:
    random.setstate(bad)
except:
    caught += 1
assert(random.getstate() == state)
try:
    random.setstate([0])
except:
    caught += 1
try:
    random.jumpahead(-2)
except:
    caught += 1
try:
    random.choice([])
except:
    caught += 1
try:
    random.randrange(2, 7, 0)
except:
    caught += 1
try:
    random.gammavariate(0, 1)
except:
    caught += 1
try:
    random.uniform(2, 1)
except:
    caught += 1
assert(caught == 7)
print("random boundaries OK")

rx = re.compile("([a-z]+)([0-9]+)", re.AWK_SYNTAX)
first = rx.search("!sample123")
second = rx.match("next45")
assert(first.group(1) == "sample")
assert(first.group(2, 1) == ["123", "sample"])
assert(first.span(1) == [1, 7])
assert(second.group() == "next45")
assert(rx.match("!miss") == None)
assert(re.findall("x*", "abxx") == ["xx"])
assert(re.split("x*", "abxxcd") == ["ab","cd"])
assert(re.findall("a", "a" + chr(0) + "a") == ["a","a"])
assert(re.findall("a", "") == [])
caught = 0
try:
    rx.search("abc", -1)
except:
    caught += 1
try:
    rx.match("abc", 4)
except:
    caught += 1
try:
    first.group(100)
except:
    caught += 1
try:
    second.span(-1)
except:
    caught += 1
try:
    re.compile("[")
except:
    caught += 1
try:
    rx.split("abc", -2)
except:
    caught += 1
assert(caught == 6)
print("regex boundaries OK")

import rng
rng.main()
print("random suite OK")
import regex
regex.main()
assert(first.group(2) == "123")
print("retained match OK")
