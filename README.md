# Algorithm Design

Two Algorithm Design assignments: a Minimum Spanning Tree solution in C and a Randomized QuickSelect solution in Python, each with its report.

## 1. MST-Kruskal — "Efficient Network Routing"
- `mst_kruskal.c` implements **Kruskal's algorithm with Disjoint Set Union (Union–Find)** on an edge list.
- Reads `input.txt` (first line `n m`, then `m` lines `u v w`) and writes `output.txt` (minimum cost and the connections).
- Extra test cases: `input_case2.txt` / `output_case2_expected.txt`, `input_case3.txt` / `output_case3_expected.txt`.
- `MST_Assignment_PreetkumarKayasth.pdf` is the written report (algorithm choice, pseudocode, graph representation).

```bash
cd MST-Kruskal
gcc -o mst_kruskal mst_kruskal.c
./mst_kruskal          # reads input.txt, writes output.txt
```
With the supplied `input.txt` (10 vertices, 12 edges) the program prints a minimum cost of **34**.

`variants/output_from-zip-submission.txt` is a second copy of `output.txt` found inside the original submission zip. It lists the same MST edges in sorted order rather than in the order Kruskal selects them.

## 2. Randomized-QuickSelect
- `randomized_quickselect.py` finds the k-th smallest element using a randomized pivot (expected linear time).
- Input format: `n k` followed by `n` integers (1-indexed k). Example `input.txt`: `6 3 7 10 4 3 20 15` → *The 3rd smallest element is: 7* (`output.txt`).
- `report_final.pdf` contains the design, pseudocode and analysis.

```bash
cd Randomized-QuickSelect
python3 randomized_quickselect.py
```

Both parts are labelled "assignment 2" in their own files (the PDF says "Algorithms Design — Assignment 2"; the quickselect script says "Staff Graded Assignment 2"), so they are kept as two sub-projects here.

## Contents
```text
02_Algorithm-Design/
├── MST-Kruskal/
│   ├── variants/
│   │   └── output_from-zip-submission.txt
│   ├── input.txt
│   ├── input_case2.txt
│   ├── input_case3.txt
│   ├── MST_Assignment_PreetkumarKayasth.pdf
│   ├── mst_kruskal.c
│   ├── output.txt
│   ├── output_case2_expected.txt
│   └── output_case3_expected.txt
└── Randomized-QuickSelect/
    ├── input.txt
    ├── output.txt
    ├── randomized_quickselect.py
    └── report_final.pdf
```

---
*Author: Preetkumar Kayasth · BSc Computer Science coursework*
