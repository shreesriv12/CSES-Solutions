# CSES Problem Set — Solutions

My solutions to the [CSES Problem Set](https://cses.fi/problemset/), written in C++.

Every problem lives in its own folder under `categories/<category>/<problem-slug>/` and contains:
- `solution.cpp` — the working, submitted solution
- `README.md` — intuition, approach, and time/space complexity for that specific problem

The idea is that each problem's README should be readable on its own — someone (including future me)
should be able to open it, understand *why* the solution works, and see the code, without needing
outside context.

## How a problem folder is structured

```
categories/<category>/<problem-slug>/
├── solution.cpp
└── README.md
```

Use `scripts/new_problem.sh` to scaffold a new one (see below).

## Adding a new solution

```bash
./scripts/new_problem.sh sorting-and-searching "Restaurant Customers" 1619
```

This creates `categories/sorting-and-searching/restaurant-customers/` with a `solution.cpp` and a
`README.md` pre-filled from the template in `template/`, and updates the progress table below is
done manually (see checklist in each category README).

## Progress

| Category | Solved | Total |
|---|---|---|
| Introductory Problems | 1 | 19 |
| Sorting and Searching | 0 | 35 |
| Dynamic Programming | 0 | 19 |
| Graph Algorithms | 0 | 36 |
| Range Queries | 0 | 20 |
| Tree Algorithms | 0 | 16 |
| Mathematics | 0 | 31 |
| String Algorithms | 0 | 17 |
| Geometry | 0 | 9 |
| Advanced Techniques | 0 | 21 |

*(Totals as of CSES's current problem count — update as CSES adds problems.)*

## Conventions

- **Language:** C++17/20, using a personal competitive-programming template (fast I/O, common typedefs).
- **Naming:** problem folders are the CSES problem name in kebab-case, e.g. `weird-algorithm`.
- **Complexity:** every problem README states time and space complexity, and *why* — not just the Big-O.
- **Correctness:** all solutions here are accepted (AC) submissions on CSES unless explicitly marked otherwise.

## License

Code is shared for learning purposes — feel free to reference it, but try the problem yourself first!
