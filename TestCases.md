# CS 212 Project - Test Cases

**Project:** Website Content Approval System
**Course:** CS 212 - Data Structures

All tests below were executed on the final version of the program.
"Expected" is the behaviour required by the project specification, "Actual" is the
output produced by the program.

| ID | Function tested | Test input | Expected result | Actual result | Status |
| --- | --- | --- | --- | --- | --- |
| TC-01 | Add a valid article | Menu `1`, ID `50`, title `Machine Learning`, author `Abdallah` | The article is stored, indexed and queued | `Article added with ID 50 and placed in the approval queue.` | Pass |
| TC-02 | Add with a duplicated ID | Add ID `50` twice | The second article is refused | `That ID is already used by another article.` | Pass |
| TC-03 | Add with a non-positive ID | Menu `1`, ID `0` | The ID is refused | `The ID must be positive.` | Pass |
| TC-04 | Add with an empty title | Menu `1`, ID `60`, empty title, then a real title | The program asks for the title again | `This field cannot be empty.` then `Article added with ID 60 ...` | Pass |
| TC-05 | Non-numeric menu choice (edge case) | Menu choice `abc` | The program rejects it and shows the menu again | `Invalid input: please enter a number.` | Pass |
| TC-06 | Find an existing article | Menu `6`, ID `50` | The article details are shown | `Title : Machine Learning`, `Status : Pending` | Pass |
| TC-07 | Find a missing article | Menu `6`, ID `999` | A "not found" message | `Not found.` | Pass |
| TC-08 | Approve in FIFO order | Add ID `50` "First" then ID `60` "Second", menu `8`, then menu `3` | The queue shows 50 then 60, and 50 is approved first | `1) First (ID 50)`, `2) Second (ID 60)`, `Approved: First` | Pass |
| TC-09 | Approve with an empty queue (edge case) | Menu `3` on an empty queue | A clear message, no crash | `The approval queue is empty.` | Pass |
| TC-10 | Edit a title | Menu `2`, ID `50`, new title `New` | The title changes, the revision counter increases, the article returns to the queue | `Title updated and the article is back in the queue.`, `Revision: 1` | Pass |
| TC-11 | Undo an edit | After TC-10, menu `10` | The old title and the old revision are restored | `Edit undone. Article 50 is back to "Old"`, `Revision: 0` | Pass |
| TC-12 | Delete an article | Menu `5`, ID `50` | The article disappears from the list and the tree | `Deleted "A". You can undo this.`, only ID 60 remains | Pass |
| TC-13 | Undo a delete | After TC-12, menu `10` | The article is restored to the list, the tree and the queue | `Delete undone. "A" (ID 50) is back.`, `50, A, X, Pending` | Pass |
| TC-14 | Scenario 1: approve all pending articles of one author | Three articles, two of them by `Same`, menu `9` with author `Same` | Both articles of that author are approved, the third is untouched | `Approved: A1`, `Approved: A2`, `Done: 2 article(s) approved.` | Pass |
| TC-15 | Scenario 1 with an unknown author (edge case) | Menu `9` with author `Nobody` | A clear message | `No pending articles for that author.` | Pass |
| TC-16 | Sort by title (bubble sort) | Articles `Zebra` and `Apple`, menu `12` | `Apple` comes before `Zebra` | `1) Apple`, `2) Zebra` | Pass |
| TC-17 | BST in-order traversal | IDs `50`, `30`, `70` added in that order, menu `13` | The IDs are printed in ascending order | `30 -> Low`, `50 -> Mid`, `70 -> High` | Pass |
| TC-18 | BST delete with two children | IDs `50`, `30`, `70`, delete ID `50` (the root), menu `13` | The tree stays valid and the remaining IDs are in order | `Deleted "Mid"`, `30 -> Low`, `70 -> High` | Pass |

## Complexity of the tested operations

| Operation | Structure | Time complexity |
| --- | --- | --- |
| Add an article | Linked list (insert at end) | O(N) |
| Find by ID | Binary search tree | O(log N) average, O(N) worst case |
| Find by author | Linked list (linear search) | O(N) |
| Approve / reject next article | Queue (dequeue) | O(1) |
| Undo the last action | Stack (pop) | O(1) |
| Delete an article | BST delete + list delete | O(log N) + O(N) |
| Sort by title | Bubble sort | O(N^2) |

N is the number of articles.
