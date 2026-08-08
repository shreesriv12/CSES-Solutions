# Weird Algorithm

**CSES link:** https://cses.fi/problemset/task/1068
**Category:** introductory-problems
**Tags:** simulation, collatz-sequence

## Problem summary

Given an integer n, repeatedly apply: if n is even, n = n/2; if n is odd, n = 3n+1. Print every
value of n (including the starting value) until n reaches 1.

## Intuition

This is a direct simulation problem — there's no algorithmic trick, the problem statement *is* the
algorithm. The only real decisions are: what type to use for `n` (it can exceed the range of a
32-bit int partway through the sequence even though the input fits in one), and how to print
efficiently since the sequence can be long.

## Approach

1. Read n as a 64-bit integer (not `int`) — intermediate values like `3n+1` can overflow 32 bits
   even though the starting n fits.
2. Print n, then loop: apply the even/odd rule, print the new value, stop when n == 1.
3. Use fast I/O (`sync_with_stdio(false)`) since the sequence can have thousands of terms.

## Complexity

- **Time:** the number of steps for a given n is the "Collatz sequence length," which has no known
  tight upper bound (the Collatz conjecture — whether the sequence always reaches 1 — is unproven
  in general). In practice, for n within CSES's constraints, sequence lengths stay small enough
  that the simulation runs comfortably within the time limit. Each step itself is O(1).
- **Space:** O(1) — only the current value of n is kept; nothing is stored.

## Code

See [`solution.cpp`](./solution.cpp).

```cpp
ll n;
cin >> n;
cout << n;
while (n != 1) {
    if (n % 2 == 0) n /= 2;
    else n = 3 * n + 1;
    cout << ' ' << n;
}
cout << '\n';
```

## Edge cases considered

- n = 1: loop doesn't execute, only "1" is printed — handled correctly since the initial print
  happens before the loop check.
- Overflow: used `long long` throughout instead of `int`.

## Notes / gotchas

- It's tempting to store the whole sequence in a vector and print it at the end — unnecessary and
  slightly slower; printing as you go avoids the extra memory and is just as fast with `'\n'` used
  only once at the end.
