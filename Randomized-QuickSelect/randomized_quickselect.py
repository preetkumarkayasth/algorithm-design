#Algorithm Design Staff Graded Assignment 2


"""
Randomized QuickSelect implementation with CLI that reads input.txt and writes output.txt.

Input format (robust to either one or two lines):
- First two integers: n k  (1-indexed k)
- Followed by n integers (transaction amounts)

Example content of input.txt (single line example accepted):
6 3 7 10 4 3 20 15

This will output:
The 3rd smallest element is: 7
"""

import sys
import random

def partition(arr, left, right, pivot_index):
    pivot_value = arr[pivot_index]
    # Move pivot to end
    arr[pivot_index], arr[right] = arr[right], arr[pivot_index]
    store_index = left
    for i in range(left, right):
        if arr[i] < pivot_value:
            arr[store_index], arr[i] = arr[i], arr[store_index]
            store_index += 1
    # Move pivot to its final place
    arr[right], arr[store_index] = arr[store_index], arr[right]
    return store_index

def randomized_quickselect(arr, k):
    """
    Returns the k-th smallest element (1-indexed) from arr using Randomized QuickSelect.
    This function mutates arr in-place.
    """
    if not (1 <= k <= len(arr)):
        raise ValueError("k out of bounds")
    left, right = 0, len(arr) - 1
    target = k - 1  # convert to 0-index rank
    while True:
        if left == right:
            return arr[left]
        pivot_index = random.randint(left, right)
        pivot_index = partition(arr, left, right, pivot_index)
        if target == pivot_index:
            return arr[pivot_index]
        elif target < pivot_index:
            right = pivot_index - 1
        else:
            left = pivot_index + 1

def ordinal(k: int) -> str:
    if 10 <= (k % 100) <= 20:
        return f"{k}th"
    last = k % 10
    if last == 1: return f"{k}st"
    if last == 2: return f"{k}nd"
    if last == 3: return f"{k}rd"
    return f"{k}th"

def main(infile="input.txt", outfile="output.txt"):
    # Read all integers regardless of line breaks
    with open(infile, "r", encoding="utf-8") as f:
        tokens = []
        for line in f:
            tokens.extend(line.strip().split())
    nums = list(map(int, tokens))
    if len(nums) < 2:
        raise SystemExit("Input must contain at least n and k.")
    n, k = nums[0], nums[1]
    arr = nums[2:2+n]
    if len(arr) != n:
        raise SystemExit(f"Expected {n} numbers, got {len(arr)}.")
    # Make a working copy because algorithm is in-place
    working = arr[:]
    val = randomized_quickselect(working, k)
    with open(outfile, "w", encoding="utf-8") as f:
        f.write(f"The {ordinal(k)} smallest element is: {val}")
    return val

if __name__ == "__main__":
    main()
