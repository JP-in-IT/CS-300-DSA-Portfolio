# CS-300-DSA-Portfolio

My SNHU CS 300 (Data Structures and Algorithms) portfolio: a course advising program written in C++.

## What's in this repo

| File | What it is |
|---|---|
| `Pineset_CS300_Project_One_Runtime_Analysis.docx` | Project One: pseudocode plus a run-time and memory comparison of a vector, a hash table, and a binary search tree |
| `ProjectTwo.cpp` | Project Two: the working program. It loads the course file into a binary search tree and prints the CS courses in alphanumeric order |

## Reflection

**What problem was I solving?**
ABCU's advisors needed a program that reads a course file and does two things: print every CS course in order, and look up one course to show its title and prerequisites. Project One was about picking the right data structure. Project Two was building it.

**How did I approach it, and why do data structures matter?**
I wrote pseudocode for a vector, a hash table, and a binary search tree, then compared what each one costs to load, search, and print in order. The vector is simple, but you have to sort it every time you print. The hash table is the fastest for looking up one course, but it keeps nothing in order. The BST keeps everything sorted as it goes in, so printing the list is just an in-order walk through the tree, and searching is O(log n) on average. Printing in order was the main job, so I went with the tree. That's the big lesson: the right structure depends on what the program does most, and a bad pick costs you more and more as the data grows.

**How did I get past roadblocks?**
The biggest one was bad input. My instructor's milestone feedback pointed out that a course could list a prerequisite that isn't in the file. So the loader reads the file in two passes. The first pass collects every course number, and the second checks each prerequisite against that list before anything gets added. The other issue was the tree's worst case. If the file is already sorted, a plain BST turns into one long chain and searches slow down to O(n), so the program shuffles the courses before inserting them. Time was a roadblock too. I work full time, and Project Two came down to the wire, so I used AI to help turn my pseudocode into working code and test it. That's credited in the file header and below. My next step is walking through the code line by line until I can explain every part of it myself.

**How did this change the way I design software?**
I plan before I code now. Doing the pseudocode and Big O analysis first meant the build was mostly following decisions I'd already made. I also think about the worst case and bad input from the start, not after something breaks.

**How has it changed the way I write maintainable, readable, adaptable code?**
The program is broken into small functions that each do one job: load, validate, insert, search, and print. Course lookups aren't case-sensitive, so "csci400" still finds CSCI400. If a file fails to load, the program keeps the last good catalog instead of wiping it. Clear names and comments mean someone else, or me six months from now, can change one part without breaking the rest.

## AI usage

I used Claude (Anthropic) to help write and test the Project Two code and to draft this README from my notes. Anthropic. (2026). *Claude* [Large language model]. https://claude.ai
