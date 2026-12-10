#include <iostream>
#include <string>
using namespace std;

const int MAX_QUEUE    = 50;
const int MAX_ACTIONS  = 20;

struct Article
{
    int    id;
    string title;
    string author;
    string status;
    int    revision;
};

int readInt(string prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(1000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Invalid input: please enter a number.\n";
    }
}

string readLine(string prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        if (!text.empty())
        {
            return text;
        }
        cout << "  This field cannot be empty.\n";
    }
}

struct ContentNode
{
    Article      data;
    ContentNode* next;
};

class ContentList
{
private:
    ContentNode* head;

public:
    ContentList()
    {
        head = NULL;
    }

    ~ContentList()
    {
        ContentNode* current = head;
        while (current != NULL)
        {
            ContentNode* temp = current;
            current = current->next;
            delete temp;
        }
        head = NULL;
    }

    ContentNode* getHead()
    {
        return head;
    }

    void insertEnd(Article a)
    {
        ContentNode* newNode = new ContentNode;
        newNode->data = a;
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
            return;
        }

        ContentNode* current = head;
        while (current->next != NULL)
        {
            current = current->next;
        }
        current->next = newNode;
    }

    ContentNode* findById(int id)
    {
        ContentNode* current = head;
        while (current != NULL)
        {
            if (current->data.id == id)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    bool removeById(int id)
    {
        if (head == NULL)
        {
            return false;
        }

        if (head->data.id == id)
        {
            ContentNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        ContentNode* current = head;
        while (current->next != NULL && current->next->data.id != id)
        {
            current = current->next;
        }

        if (current->next == NULL)
        {
            return false;
        }

        ContentNode* temp = current->next;
        current->next = temp->next;
        delete temp;
        return true;
    }

    void displayAll()
    {
        if (head == NULL)
        {
            cout << "  (no articles yet)\n";
            return;
        }

        ContentNode* current = head;
        cout << "  ID  | Title                          | Author        | Status   | Rev\n";
        cout << "  ---------------------------------------------------------------------\n";
        while (current != NULL)
        {
            cout << "  " << current->data.id;
            cout << " | " << current->data.title;
            cout << " | " << current->data.author;
            cout << " | " << current->data.status;
            cout << " | " << current->data.revision << "\n";
            current = current->next;
        }
    }
};

struct BSTNode
{
    int          id;
    ContentNode* record;
    BSTNode*     left;
    BSTNode*     right;
};

class ArticleBST
{
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, int id, ContentNode* record)
    {
        if (node == NULL)
        {
            BSTNode* newNode = new BSTNode;
            newNode->id     = id;
            newNode->record = record;
            newNode->left   = NULL;
            newNode->right  = NULL;
            return newNode;
        }

        if (id < node->id)
        {
            node->left = insertRec(node->left, id, record);
        }
        else if (id > node->id)
        {
            node->right = insertRec(node->right, id, record);
        }
        return node;
    }

    BSTNode* searchRec(BSTNode* node, int id)
    {
        if (node == NULL)
        {
            return NULL;
        }
        if (id == node->id)
        {
            return node;
        }
        if (id < node->id)
        {
            return searchRec(node->left, id);
        }
        return searchRec(node->right, id);
    }

    BSTNode* minValueNode(BSTNode* node)
    {
        BSTNode* current = node;
        while (current != NULL && current->left != NULL)
        {
            current = current->left;
        }
        return current;
    }

    BSTNode* deleteRec(BSTNode* node, int id)
    {
        if (node == NULL)
        {
            return NULL;
        }

        if (id < node->id)
        {
            node->left = deleteRec(node->left, id);
        }
        else if (id > node->id)
        {
            node->right = deleteRec(node->right, id);
        }
        else
        {

            if (node->left == NULL)
            {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL)
            {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }

            BSTNode* temp = minValueNode(node->right);
            node->id     = temp->id;
            node->record = temp->record;
            node->right  = deleteRec(node->right, temp->id);
        }
        return node;
    }

    void inorderRec(BSTNode* node)
    {
        if (node == NULL)
        {
            return;
        }
        inorderRec(node->left);
        cout << "  " << node->id << " -> " << node->record->data.title
             << "  (" << node->record->data.status << ")\n";
        inorderRec(node->right);
    }

    void destroyRec(BSTNode* node)
    {
        if (node == NULL)
        {
            return;
        }
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    ArticleBST()
    {
        root = NULL;
    }

    ~ArticleBST()
    {
        destroyRec(root);
        root = NULL;
    }

    void insert(int id, ContentNode* record)
    {
        root = insertRec(root, id, record);
    }

    ContentNode* search(int id)
    {
        BSTNode* result = searchRec(root, id);
        if (result == NULL)
        {
            return NULL;
        }
        return result->record;
    }

    void remove(int id)
    {
        root = deleteRec(root, id);
    }

    void displayInOrder()
    {
        if (root == NULL)
        {
            cout << "  (the index is empty)\n";
            return;
        }
        inorderRec(root);
    }
};

class ApprovalQueue
{
private:
    int ids[MAX_QUEUE];
    int front;
    int rear;
    int count;

public:
    ApprovalQueue()
    {
        front = 0;
        rear  = -1;
        count = 0;
    }

    bool isEmpty()
    {
        return (count == 0);
    }

    bool isFull()
    {
        return (count == MAX_QUEUE);
    }

    int size()
    {
        return count;
    }

    bool enqueue(int id)
    {
        if (isFull())
        {
            return false;
        }
        rear = (rear + 1) % MAX_QUEUE;
        ids[rear] = id;
        count++;
        return true;
    }

    bool dequeue(int& id)
    {
        if (isEmpty())
        {
            return false;
        }
        id = ids[front];
        front = (front + 1) % MAX_QUEUE;
        count--;
        return true;
    }

    bool peek(int& id)
    {
        if (isEmpty())
        {
            return false;
        }
        id = ids[front];
        return true;
    }

    int getAt(int k)
    {
        return ids[(front + k) % MAX_QUEUE];
    }

    bool contains(int id)
    {
        for (int k = 0; k < count; k++)
        {
            if (getAt(k) == id)
            {
                return true;
            }
        }
        return false;
    }

    bool removeId(int id)
    {
        int temp[MAX_QUEUE];
        int n = 0;
        bool found = false;

        while (!isEmpty())
        {
            int value;
            dequeue(value);
            if (value == id && !found)
            {
                found = true;
            }
            else
            {
                temp[n] = value;
                n++;
            }
        }

        for (int i = 0; i < n; i++)
        {
            enqueue(temp[i]);
        }
        return found;
    }
};

struct Action
{
    int     type;
    Article backup;
};

class ActionStack
{
private:
    Action items[MAX_ACTIONS];
    int    top;

public:
    ActionStack()
    {
        top = -1;
    }

    bool isEmpty()
    {
        return (top == -1);
    }

    bool isFull()
    {
        return (top == MAX_ACTIONS - 1);
    }

    bool push(Action a)
    {
        if (isFull())
        {
            return false;
        }
        top++;
        items[top] = a;
        return true;
    }

    bool pop(Action& a)
    {
        if (isEmpty())
        {
            return false;
        }
        a = items[top];
        top--;
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "  (no actions to undo)\n";
            return;
        }
        cout << "  Top of the stack (most recent) first:\n";
        for (int i = top; i >= 0; i--)
        {
            cout << "  " << (i + 1) << ") ";
            if (items[i].type == 1)
            {
                cout << "EDIT of article " << items[i].backup.id
                     << "  (was: \"" << items[i].backup.title << "\")\n";
            }
            else
            {
                cout << "DELETE of article " << items[i].backup.id
                     << "  (\"" << items[i].backup.title << "\")\n";
            }
        }
    }
};

void displaySortedByTitle(ContentList& list)
{
    ContentNode* arr[MAX_QUEUE];
    int n = 0;

    ContentNode* current = list.getHead();
    while (current != NULL && n < MAX_QUEUE)
    {
        arr[n] = current;
        n++;
        current = current->next;
    }

    if (n == 0)
    {
        cout << "  (no articles yet)\n";
        return;
    }

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (arr[j]->data.title > arr[j + 1]->data.title)
            {
                ContentNode* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "  Articles sorted by title (bubble sort):\n";
    for (int i = 0; i < n; i++)
    {
        cout << "  " << i + 1 << ") " << arr[i]->data.title
             << "  (ID " << arr[i]->data.id
             << ", " << arr[i]->data.status << ")\n";
    }
}

void bulkApproveByAuthor(ContentList& list, ApprovalQueue& queue)
{
    string author = readLine("  Author name: ");
    int approved = 0;

    ContentNode* current = list.getHead();
    while (current != NULL)
    {
        if (current->data.author == author && current->data.status == "Pending")
        {
            current->data.status = "Approved";
            queue.removeId(current->data.id);
            approved++;
            cout << "  Approved: " << current->data.title
                 << " (ID " << current->data.id << ")\n";
        }
        current = current->next;
    }

    if (approved == 0)
    {
        cout << "  No pending articles for that author.\n";
    }
    else
    {
        cout << "  Done: " << approved << " article(s) approved.\n";
    }
}

void undoLastAction(ContentList& list, ArticleBST& index,
                    ApprovalQueue& queue, ActionStack& history)
{
    Action a;
    if (!history.pop(a))
    {
        cout << "  Nothing to undo, the history is empty.\n";
        return;
    }

    if (a.type == 1)
    {
        ContentNode* record = index.search(a.backup.id);
        if (record == NULL)
        {
            cout << "  That article no longer exists.\n";
            return;
        }
        record->data.title    = a.backup.title;
        record->data.revision = a.backup.revision;
        record->data.status   = a.backup.status;

        if (a.backup.status == "Pending")
        {
            if (!queue.contains(a.backup.id))
            {
                queue.enqueue(a.backup.id);
            }
        }
        else
        {
            queue.removeId(a.backup.id);
        }

        cout << "  Edit undone. Article " << a.backup.id
             << " is back to \"" << a.backup.title << "\"\n";
    }
    else
    {
        list.insertEnd(a.backup);
        ContentNode* record = list.findById(a.backup.id);
        index.insert(a.backup.id, record);
        if (a.backup.status == "Pending")
        {
            queue.enqueue(a.backup.id);
        }
        cout << "  Delete undone. \"" << a.backup.title
             << "\" (ID " << a.backup.id << ") is back.\n";
    }
}

void printMenu()
{
    cout << "\n============ WEBSITE CONTENT APPROVAL SYSTEM ============\n";
    cout << " 1. Add a new article\n";
    cout << " 2. Edit an article title\n";
    cout << " 3. Approve the next article in the queue\n";
    cout << " 4. Reject the next article in the queue\n";
    cout << " 5. Delete an article\n";
    cout << " 6. Find an article by ID\n";
    cout << " 7. Show all articles\n";
    cout << " 8. Show the approval queue\n";
    cout << " 9. Approve all pending articles of one author  (scenario 1)\n";
    cout << "10. Undo the last action                        (scenario 2)\n";
    cout << "11. Show the undo history (stack)\n";
    cout << "12. Show articles sorted by title (bubble sort)\n";
    cout << "13. Show the ID index (BST in-order)\n";
    cout << " 0. Exit\n";
    cout << "=========================================================\n";
}

int main()
{
    ContentList   list;
    ArticleBST    index;
    ApprovalQueue queue;
    ActionStack   history;

    int choice = -1;

    cout << "CS 212 Project - Website Content Approval System\n";

    while (choice != 0)
    {
        printMenu();
        choice = readInt("Choose: ");

        if (choice == 1)
        {
            Article a;
            a.id       = readInt("  ID (a positive number): ");

            if (a.id <= 0)
            {
                cout << "  The ID must be positive.\n";
            }
            else if (index.search(a.id) != NULL)
            {
                cout << "  That ID is already used by another article.\n";
            }
            else
            {
                a.status   = "Pending";
                a.revision = 0;
                a.title    = readLine("  Title : ");
                a.author   = readLine("  Author: ");

                list.insertEnd(a);
                ContentNode* record = list.findById(a.id);
                index.insert(a.id, record);

                if (!queue.enqueue(a.id))
                {
                    cout << "  Warning: the approval queue is full.\n";
                }
                cout << "  Article added with ID " << a.id
                     << " and placed in the approval queue.\n";
            }
        }
        else if (choice == 2)
        {
            int id = readInt("  Article ID: ");
            ContentNode* record = index.search(id);

            if (record == NULL)
            {
                cout << "  No article with that ID.\n";
            }
            else
            {
                Action a;
                a.type   = 1;
                a.backup = record->data;
                if (!history.push(a))
                {
                    cout << "  The undo history is full, the edit was cancelled.\n";
                }
                else
                {
                    record->data.title = readLine("  New title: ");
                    record->data.revision++;
                    record->data.status = "Pending";
                    queue.removeId(id);
                    queue.enqueue(id);
                    cout << "  Title updated and the article is back in the queue.\n";
                }
            }
        }
        else if (choice == 3 || choice == 4)
        {
            int id;
            if (!queue.dequeue(id))
            {
                cout << "  The approval queue is empty.\n";
            }
            else
            {
                ContentNode* record = index.search(id);
                if (record == NULL)
                {
                    cout << "  That article no longer exists, it was skipped.\n";
                }
                else if (choice == 3)
                {
                    record->data.status = "Approved";
                    cout << "  Approved: " << record->data.title << "\n";
                }
                else
                {
                    record->data.status = "Rejected";
                    cout << "  Rejected: " << record->data.title << "\n";
                }
            }
        }
        else if (choice == 5)
        {
            int id = readInt("  Article ID: ");
            ContentNode* record = index.search(id);

            if (record == NULL)
            {
                cout << "  No article with that ID.\n";
            }
            else
            {
                Action a;
                a.type   = 2;
                a.backup = record->data;
                if (!history.push(a))
                {
                    cout << "  The undo history is full, the delete was cancelled.\n";
                }
                else
                {
                    queue.removeId(id);
                    index.remove(id);
                    list.removeById(id);
                    cout << "  Deleted \"" << a.backup.title
                         << "\". You can undo this.\n";
                }
            }
        }
        else if (choice == 6)
        {
            int id = readInt("  Article ID: ");
            ContentNode* record = index.search(id);

            if (record == NULL)
            {
                cout << "  Not found.\n";
            }
            else
            {
                cout << "  ID      : " << record->data.id << "\n";
                cout << "  Title   : " << record->data.title << "\n";
                cout << "  Author  : " << record->data.author << "\n";
                cout << "  Status  : " << record->data.status << "\n";
                cout << "  Revision: " << record->data.revision << "\n";
            }
        }
        else if (choice == 7)
        {
            list.displayAll();
        }
        else if (choice == 8)
        {
            if (queue.isEmpty())
            {
                cout << "  The approval queue is empty.\n";
            }
            else
            {
                cout << "  Waiting for approval (" << queue.size() << "), front first:\n";
                for (int k = 0; k < queue.size(); k++)
                {
                    int id = queue.getAt(k);
                    ContentNode* record = index.search(id);
                    if (record != NULL)
                    {
                        cout << "  " << k + 1 << ") " << record->data.title
                             << " (ID " << id << ")\n";
                    }
                }
            }
        }
        else if (choice == 9)
        {
            bulkApproveByAuthor(list, queue);
        }
        else if (choice == 10)
        {
            undoLastAction(list, index, queue, history);
        }
        else if (choice == 11)
        {
            history.display();
        }
        else if (choice == 12)
        {
            displaySortedByTitle(list);
        }
        else if (choice == 13)
        {
            index.displayInOrder();
        }
        else if (choice == 0)
        {
            cout << "  Goodbye.\n";
        }
        else
        {
            cout << "  Unknown choice, try again.\n";
        }
    }

    return 0;
}
