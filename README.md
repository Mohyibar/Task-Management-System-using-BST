# Task Management System — BST

A console-based Task Management System written in **C** that organizes tasks using a **Binary Search Tree (BST)**. The BST can be structured by any of four task attributes and supports full CRUD operations, task completion tracking, and live tree restructuring.

---

## Features

- **Load tasks** from a formatted text file into a BST
- **Add / Delete** tasks with full duplicate checking across all attributes
- **Search** for tasks by name
- **Perform (complete)** a task and track its status
- **View tasks** filtered by performed / unperformed status
- **Restructure the BST** on the fly — switch the ordering key between ID, Name, Date, or Duration
- **View BST statistics** — size, leaf count, internal node count, and height

---

## Data Structure

Each task node stores:

| Field        | Type     | Description                        |
|--------------|----------|------------------------------------|
| `id`         | `int`    | Unique integer identifier          |
| `name`       | `char*`  | Task name                          |
| `date`       | `char*`  | Due date in `DD/MM/YYYY` format    |
| `duration`   | `double` | Estimated duration in hours        |
| `isPerformed`| `int`    | `0` = Unperformed, `1` = Performed |

The BST can be ordered (restructured) by any of the four attributes above using the **Restructure** menu option.

---

## Input File Format

Tasks are loaded from a plain-text file. Each line represents one task with fields separated by `#`:

```
<id>#<name>#<date>#<duration>
```

**Example `tasks.txt`:**
```
1#Design UI#12/5/2024#3.5
2#Write Tests#20/6/2024#2.0
3#Deploy Server#1/7/2024#5.0
```

> The file path is hard-coded in `main()`. Update the `fileName` variable to match your local path before compiling.

---

## Menu Options

```
1)  Load Tasks File
2)  Add a New Task
3)  Delete a Task
4)  Search for a Task
5)  Perform a Task
6)  View Unperformed Tasks
7)  View Performed Tasks
8)  Restructure the Tasks BST
9)  View the Tasks BST Info
10) Exit
```

> Options 2–9 require the file to be loaded first (option 1).

---

## How It Works

### BST Ordering
The BST defaults to ordering by **ID**. Use option 8 to restructure it by `id`, `name`, `date`, or `duration`. The current ordering key is shown in the menu header.

### Adding a Task
All four fields (ID, name, date, duration) must be unique across existing tasks. If any field matches an existing task, the insertion is rejected.

### Deleting a Task
Deletion uses the current BST root type as the search key. The standard BST deletion algorithm (replace with in-order successor for two-child nodes) is used.

### Performing a Task
Marks a task's `isPerformed` flag as `1`. Attempting to perform an already-completed task produces a warning.

### Viewing Tasks
- **Unperformed tasks** are printed in alphabetical order by **Name** (the BST is temporarily restructured by name if needed).
- **Performed tasks** are printed in ascending order by **ID** (the BST is temporarily restructured by ID if needed).
- After printing, the BST is restored to the original root type.

### Date Comparison
Dates in `DD/MM/YYYY` format are parsed and compared chronologically (year → month → day) when the BST is ordered by date.

---

## Compilation & Usage

### Requirements
- GCC (or any C99-compatible compiler)

### Compile
```bash
gcc -o task_manager main.c
```

### Run
```bash
./task_manager
```

> **Windows users:** The file path in `main()` uses a Windows-style absolute path. Update it to your actual file location before compiling.

---

## Project Structure

```
.
├── main.c        # Full source code
└── tasks.txt     # Input file (user-provided, not included)
```

---

## Generic Design

The core BST operations are **fully generic** — they work across all four task attribute types (ID, Name, Date, Duration) without duplicating logic.

### `cmp(n1, n2, type)`
A single comparison function handles all types. It takes two nodes and a `type` constant (`ID`, `NAME`, `DATE`, or `DURATION`) and returns a negative, zero, or positive value — following the same contract as `strcmp`. Every BST operation (`Insert`, `Delete`, `Search`, `SearchAll`, `RestructureBST`) delegates ordering decisions to `cmp`, so switching the BST's key requires no changes to any of those functions.

Date comparison is handled as a special case inside `cmp`: the `DD/MM/YYYY` string is parsed and compared chronologically (year → month → day).

### `asking(p, type)`
A single input function collects the right field from the user based on the `type` argument. Rather than having separate prompts scattered across the codebase, any function that needs user input for a specific attribute calls `asking(&n, TYPE)`. This keeps input handling consistent and makes it trivial to extend the system with new attributes in the future.

---

## Known Limitations

- The file path is hard-coded — update `fileName` in `main()` before running.
- `gets()` is used for string input (deprecated; consider replacing with `fgets()` for safety).
- No persistence — changes made at runtime (add/delete/perform) are not written back to the file.
- Duplicate `duration` values are rejected when adding tasks, since the BST treats equal keys as existing entries.
