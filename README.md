# Algorithm Visualizer

A colourful console program that shows how sorting algorithms work, step by step, and compares how fast they are. Written in C++ as the CS-101 (Computing & AI) semester project.

## Features

- **Step-by-step element tracking:** Highlights the two bars being compared or moved in real time as each algorithm runs
- **Color-coded state indicators:** Uses red for the active element, yellow for its partner and green for the finished, sorted array
- **Live operation counters:** Updates the number of comparisons and swaps/moves after every step
- **Four sorting algorithms:** Bubble Sort (with early stop), Selection Sort, Insertion Sort and Merge Sort
- **Adjustable animation speed:** Lets you choose Slow (800 ms), Medium (400 ms) or Fast (100 ms) between steps
- **Flexible array input:** Generates 2 to 20 random numbers or lets you type your own values
- **Validated input:** Checks every number against its allowed range and asks again if it is wrong, so bad input never crashes the program
- **Performance comparison:** Runs the four algorithms silently on the same random array (10 to 5000 elements), times them with `chrono`, counts comparisons and swaps, and highlights the fastest
- **Saved result history:** Writes the comparison table to `results.txt` and lets you view it again from the menu
- **Cross-platform support:** Runs on Windows and Linux using conditional compilation

## Getting Started

### Requirements

- A C++ compiler such as `g++` (C++11 or newer)
- A terminal that supports ANSI colours and UTF-8 (Linux or macOS terminals, Windows Terminal)

### Build and run

```bash
g++ -std=c++11 main.cpp -o visualizer
./visualizer          # on Windows: visualizer.exe
```

Replace `main.cpp` with the name of the source file.

## How to Use

1. Start the program and pick an option from the main menu.
2. For **Visualise**, choose an algorithm, then choose a random array or type your own numbers (2 to 20 elements, values 1 to 50) and watch the bars move.
3. For **Compare**, enter an array size (10 to 5000), read the results table and choose whether to save it.
4. Use **View history** to read all saved tables, and **Change animation speed** to slow down or speed up the animation.

### Menu

| Option | What it does |
| --- | --- |
| 1 | Visualise a sorting algorithm |
| 2 | Compare the algorithms on the same random array and optionally save the table |
| 3 | View the comparison history saved in `results.txt` |
| 4 | Change the animation speed (Slow / Medium / Fast) |
| 5 | Exit |

### Colour legend

| Colour | Meaning |
| --- | --- |
| Red | Active element |
| Yellow | Partner element being compared or moved |
| Green | Sorted |

## Algorithms

| Algorithm | Best case | Average / worst case | Extra memory |
| --- | --- | --- | --- |
| Bubble Sort | O(n) with early stop | O(n^2) | O(1) |
| Selection Sort | O(n^2) | O(n^2) | O(1) |
| Insertion Sort | O(n) | O(n^2) | O(1) |
| Merge Sort | O(n log n) | O(n log n) | O(n) |

## Example Comparison Output

Times vary from run to run and from computer to computer.

```
Algorithm          Time (ms)   Comparisons     Swaps
----------------------------------------------------
Bubble Sort           19.668        498870    248959
Selection Sort        17.073        499500       991
Insertion Sort         8.629        249945    248959
Merge Sort             0.497          8660      9976  <- fastest
```

Saved results are appended to `results.txt`:

```
--- Comparison, array size 1000 ---
Bubble Sort      time(ms): 19.668 comparisons: 498870 swaps: 248959
Selection Sort   time(ms): 17.073 comparisons: 499500 swaps: 991
Insertion Sort   time(ms): 8.629 comparisons: 249945 swaps: 248959
Merge Sort       time(ms): 0.497 comparisons: 8660 swaps: 9976
```

## Project Structure

```
.
├── main.cpp        # the whole program (source file name may differ)
└── results.txt     # created automatically when you save a comparison
```

## Who It Is For

- **Students:** watch how an algorithm works step by step
- **Teachers:** demonstrate algorithms in class at a slow speed
- **Programmers:** compare the time, comparisons and swaps of each algorithm

## Team

CS-101 (Computing & AI) group project by Muhammad Mutaal Bin Furqan, Tehreem Fatima, Samoona Khalid and Saif Ur Rehman Khan.