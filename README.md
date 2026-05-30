The Code Complexity Analyzer takes code metrics as input and automatically calculates:
Cyclomatic Complexity (CC) — measures decision path complexity
Maintainability Index (MI) — scores overall code quality (0–100)
Letter Grade (A–F) — instant readability of code health
Built as a final project for the C++ Development Internship at NexGen Skills Hub.
Features:
A. Add Analysis
Input code metrics, auto-calculates CC & MI scores
B. Display All
Table view of all analyzed programs
C. Search
Find records by ID or program name
D. Update
Edit metrics, scores recalculate automatically
E. Delete
Remove records with confirmation
F. Compare
Side-by-side comparison of any two programs
G. Leaderboard
Ranked list from best to worst code quality
H. Summary Stats
Averages, best/worst program, grade distribution
I. Export Report
Save full analysis to a .txt file
J. File Persistence
All data saved and reloaded automatically
Formulas Used:
Code
MI Score
Grade
Meaning:
85 – 100   A  Excellent — Highly Maintainable
70 – 84    B   Good — Maintainable
50 – 69    C   Moderate — Needs Refactoring
25 – 49    D   Poor — Hard to Maintain
0 – 24     F   Critical — Immediate Refactoring Needed
Concepts Used:
Variables, Data Types & Operators
Conditional Statements & Loops
Functions (Modular Design)
Arrays (records[MAX_RECORDS])
File Handling (fstream)
OOP-style Structs
Menu-Driven Interface
