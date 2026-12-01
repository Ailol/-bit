# s'bytez

Manual symbol register. Same ordinal mapping as managerz.c. No semantic definitions, angle assignments or licensing designation.

```text
a = 00000    [10.10:10.10]
b = 00001    [10.10:10.10]
c = 00010    [10.10:10.10]
d = 00011    [10.10:10.10]
e = 00100    [10.10:10.10]
f = 00101    [10.10:10.10]
g = 00110    [10.10:10.10]
h = 00111    [10.10:10.10]
i = 01000    [10.10:10.10]
j = 01001    [10.10:10.10]
k = 01010    [10.10:10.10]
l = 01011    [10.10:10.10]
m = 01100    [10.10:10.10]
n = 01101    [10.10:10.10]
o = 01110    [10.10:10.10]
p = 01111    [10.10:10.10]
q = 10000    [10.10:10.10]
r = 10001    [10.10:10.10]
s = 10010    [10.10:10.10]
t = 10011    [10.10:10.10]
u = 10100    [10.10:10.10]
v = 10101    [10.10:10.10]
w = 10110    [10.10:10.10]
x = 10111    [10.10:10.10]
y = 11000    [10.10:10.10]
z = 11001    [10.10:10.10]
```

Codes `11010` through `11111` are reserved, not letters. C01 contains A and B; C02 contains OP and MGR. Each field is five logical bits, packed A at bits 0–4, B at 5–9, OP at 10–14 and MGR at 15–19.

```text
10.10 : 10.10
 A B  : OP MGR
        00001 00000  // XOR, managerz zero
```

OP=00001 selects XOR; other operator values remain unassigned. The raw XOR result is not necessarily a letter. This mapping is explicit, not inferred from identical givenz. See [s'or.qck](s%27or.qck) for the unchanged formation and [managerz.c](managerz.c) for the executable reference.
