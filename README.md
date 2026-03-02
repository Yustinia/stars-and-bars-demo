# Stars and Bars Calculator

A simple REPL-based calculator written in C++ as a practice mini project using the Stars and Bars combinatorics.

## Overview

It supports 3 variations of Stars and Bars:

1. No Bound:

```plain
n + k - 1
k - 1
```

2. Equal Lower Bound:

```plain
n - k(m) + k - 1
k - 1
```

3. Varies Lower Bound:

```plain
(n - lk) + k - 1
k - 1
```

## Usage

You must use the keyword `solve` before providing your variables.

```bash
./StarAndBar
Star and Bar Calculator. Enter 'quit' to exit.
>>> solve n=13 k=4
560
>>> solve n=13 k=4 m=3
4
>>> solve n=13 k=4 l=[4,4,2,1]
10
>>> quit
```

## Compile

To compile Stars and Bars, simply use just.

```bash
just            # to list recipes
just run        # to build and run
just build      # to only build
```
