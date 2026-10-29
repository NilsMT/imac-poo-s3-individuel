# Part 1

## Question h)

```
v1 = (0.57735, 0.57735, 0.57735)
v2 = (0.42265, -0.57735, -0.57735)

q(f1,v1): 0.57735
q(f2,v1): 0.57735
q(f3,v1): 0.57735
q(f1,v2): 0.627963
q(f2,v2): 0.459701
q(f3,v2): 0.627963

qn(f1,v1): 0.096225
qn(f2,v1): 0.144338
qn(f3,v1): 0.057735
qn(f1,v2): 0.104661
qn(f2,v2): 0.114925
qn(f3,v2): 0.0627963
```

The best frames for the two vectors are F1 and F3, by the way they both got the same values as F3 has F1's vectors.
As for the normalized quality, f2 does a better job because it is smaller in size, f2 is less affected by the normalization compared to the other two.

# Part 2

## Question f)

```
q(f1,v1): 0.333333
q(f2,v1): 1
q(f3,v1): 1
q(f1,v2): 0.333333
q(f2,v2): 1
q(f3,v2): 1

qn(mf1,v1): 0.0555556
qn(mf2,v1): 0.25
qn(mf3,v1): 0.142857
qn(mf1,v2): 0.0555556
qn(mf2,v2): 0.25
qn(mf3,v2): 0.142857
```

We can indeed see the Minimal F3 is performing a little better dues to his size being reduced because it had 3 duplicates. From what I experienced the type (`float` or `double`) of the Frame doesn't influence the result.

## Question g)

```
q(f4,v3): 0.5
q(f5,v3): 0.333333
qn(mf4,v3): 0.125
qn(mf5,v3): 0.166667
```

F4 is a better Frame, however when normalized it is F5 that is better due to its smaller size

# Part 3

> TODO entirely
