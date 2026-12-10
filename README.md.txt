# Website Content Approval System

**Course:** CS 212 - Data Structures (Fall 2026-2027)
**Language:** C++
**Type:** Console (menu-driven) application

A console application for a website editorial team. Articles are stored, indexed,
sent through an approval queue, and every edit or deletion can be undone.

---

## 1. Features

- Add a new article (ID, title, author). The article is stored in the content list,
  indexed in the search tree, and placed in the approval queue.
- Edit an article title. The old version is saved so it can be undone.
- Approve or reject the next article in the approval queue (FIFO order).
- Delete an article. The deleted record is saved so it can be restored.
- Find an article by ID.
- Show all articles.
- Show the approval queue.
- **Scenario 1:** approve every pending article of one author in a single step.
- **Scenario 2:** undo the last action, whether it was an edit or a deletion.
- Show the undo history.
- Show all articles sorted by title.
- Show the ID index in order.

Input validation is applied everywhere: a non-numeric menu choice, a non-positive
ID, a duplicated ID, or an empty title or author is rejected and the program
continues instead of crashing.

---

## 2. Data structures used (all implemented manually)

| Structure | Where it is used | Lecture |
| --- | --- | --- |
| Stack | Undo history of edits and deletions (push / pop / peek / isEmpty / isFull) | Lecture 2 |
| Queue | Articles waiting for approval, served FIFO (enqueue / dequeue / peek / isEmpty / isFull) | Lecture 3 |
| Pointers | Every node is allocated with `new`, linked with pointers, and released with `delete` | Lecture 4 |
| Linked List | The content records (`ContentNode`: data + next) | Lecture 5 |
| Binary Search Tree | Index of the articles by ID, with insert, search and delete (three cases) | Lecture 6 |
| Bubble Sort | Articles sorted by title | Lecture 7 |
| Linear Search | Finding an article by author inside the linked list | Lecture 5 |

No ready-made container (such as `std::stack`, `std::queue`, `std::list`,
`std::vector` or `std::map`) and no library sorting function is used.

**Why these structures fit the project**

- A **queue** is the natural model for articles waiting for approval: the first
  article submitted is the first one reviewed.
- A **stack** is the natural model for undo: the last change is the first one
  reversed.
- A **linked list** keeps the content records in insertion order and allows a
  record to be removed without shifting the other records.
- A **binary search tree** gives a fast lookup by article ID; with N articles a
  search costs O(log N) on a balanced tree instead of O(N) in a list.

---

## 3. Project files

```
CS212_WebsiteContentApprovalSystem.cpp   the whole program (single file)
README.md                                this file
Documentation.pdf                        project documentation
TestCases.md                             test cases with expected and actual results
```

---

## 4. How to compile and run

### Visual Studio (Windows)

1. Open Visual Studio and choose **Create a new project**.
2. Choose **Console App** (C++), name the project, and create it.
3. Delete the code inside the generated `.cpp` file.
4. Copy the whole content of `CS212_WebsiteContentApprovalSystem.cpp` and paste it there.
5. Press **Ctrl + F5** (Start Without Debugging) so the console window stays open.

### g++ (command line)

```
g++ -std=c++11 -Wall -o app CS212_WebsiteContentApprovalSystem.cpp
./app
```

---

## 5. How to use it

When the program starts it prints a menu. Type the number of the operation and
press Enter.

```
 1. Add a new article
 2. Edit an article title
 3. Approve the next article in the queue
 4. Reject the next article in the queue
 5. Delete an article
 6. Find an article by ID
 7. Show all articles
 8. Show the approval queue
 9. Approve all pending articles of one author  (scenario 1)
10. Undo the last action                        (scenario 2)
11. Show the undo history (stack)
12. Show articles sorted by title (bubble sort)
13. Show the ID index (BST in-order)
 0. Exit
```

### Quick walkthrough

1. Choose `1` three times and add three articles (for example IDs 50, 30 and 70).
2. Choose `13` to see the IDs in order: the BST prints them sorted.
3. Choose `8` to see the approval queue in FIFO order.
4. Choose `3` to approve the first article in the queue.
5. Choose `2`, edit the title of an article, then choose `10` to undo the edit.
6. Choose `5` to delete an article, then choose `10` to bring it back.
7. Choose `9` and type an author name to approve all of that author's pending articles at once.
8. Choose `12` to see every article sorted by title.

---

## 6. Limitations

- The approval queue holds up to 50 articles and the undo history up to 20 actions.
- Data is kept in memory only; nothing is written to a file, so the program starts
  empty every time it runs.
- An article is identified by its ID, so two articles cannot share the same ID.
