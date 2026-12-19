# CS-300-DSA-Portfolio

SNHU CS 300 Data Structures and Algorithms portfolio: a course advising program in C++.

## What's in this repository

| File | What it is |
|---|---|
| `Pineset_CS300_Project_One_Runtime_Analysis.docx` | Project One: pseudocode and a run-time and memory analysis of a vector, a hash table, and a binary search tree |
| `ProjectTwo.cpp` | Project Two: working C++ program that loads the course file into a binary search tree and prints the Computer Science courses in alphanumeric order |

## Reflection

**What was the problem I was solving?**
ABCU's academic advisors needed a program that reads a file of courses and does two things: prints every Computer Science course in alphanumeric order, and looks up one course to show its title and prerequisites. Project One was about picking the right data structure for that job. Project Two was building it.

**How did I approach it, and why do data structures matter?**
I wrote pseudocode for three structures (a vector, a hash table, and a binary search tree) and compared what each one costs to load, search, and print in sorted order. The vector is simple but has to be sorted every time you print. The hash table is the fastest for single lookups, but it keeps no order, so printing a sorted list means copying and sorting everything. The binary search tree keeps courses in order as they're inserted, so an in-order traversal prints the sorted list in O(n), and a search is O(log n) on average. Since sorted printing was the main requirement, I recommended the tree and built Project Two around it. That's why data structures matter: the "best" structure depends on what the program needs to do most often, and the wrong choice shows up as wasted time or memory as the data grows.

**How did I get past roadblocks?**
The biggest one was validation. My instructor's feedback on the milestones pointed out that a course could list a prerequisite that doesn't exist in the file. I changed the loader to read the file in two passes: the first pass collects every course number, and the second checks each prerequisite against that list before anything is inserted. I also had to handle the tree's worst case. If the file is already sorted, a plain BST turns into one long chain and searches drop to O(n), so the program shuffles the courses before inserting them. Another roadblock was time. I work full time, and Project Two came down to the wire, so I used an AI tool to help turn my pseudocode into working code and test it (credited in the file header and below). I'm going back through the code line by line so I can explain every part of it myself.

**How did this project change how I design software?**
I plan before I code now. Writing pseudocode and doing the Big O analysis first meant the build was mostly translating decisions I'd already made, not guessing. I also think about the worst case, not just the average case, and about bad input from the start instead of after something breaks.

**How has it changed the way I write maintainable, readable, adaptable code?**
The program is split into small functions that each do one job: loading, validating, inserting, searching, and printing. Course numbers are compared case-insensitively so "csci400" still finds CSCI400. If the file fails to load, the program keeps the last good catalog instead of losing it. Clear names and comments mean someone else, or me six months from now, can change one part without breaking the rest.

## AI usage

I used Claude (Anthropic) to help write and test the Project Two code and to draft this README from my notes. Anthropic. (2026). *Claude* [Large language model]. https://claude.ai
