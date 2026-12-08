# AVL tree insertion assignment

## Flow diagram

```mermaid
flowchart TD
    A([Start]) --> B[Read the next key]
    B --> C{Current node is empty?}
    C -- Yes --> D[Create a node for the key]
    C -- No --> E{Key is smaller or larger?}
    E -- Smaller --> F[Insert recursively into left subtree]
    E -- Larger --> G[Insert recursively into right subtree]
    E -- Equal --> H[Ignore duplicate key]
    D --> I[Update node height]
    F --> I
    G --> I
    H --> M[Return current subtree root]
    I --> J[Calculate balance factor: left height minus right height]
    J --> K{Balance factor outside -1 to 1?}
    K -- No --> M
    K -- Yes --> L{Which insertion case?}
    L -- Left-Left --> N[Right rotation]
    L -- Right-Right --> O[Left rotation]
    L -- Left-Right --> P[Left rotation on left child, then right rotation]
    L -- Right-Left --> Q[Right rotation on right child, then left rotation]
    N --> M
    O --> M
    P --> M
    Q --> M
    M --> R{More keys to insert?}
    R -- Yes --> B
    R -- No --> S([Finish])
```

## Assignment interpretation

The screenshot gives the starting values `40, 30, 50, 20, 60, 35, 45, 46, 41, 70`, then asks to insert `44` and write code implementing that insertion. The C++ program below builds the initial AVL tree, prints it, inserts `44`, and prints the result.

## How insertion works

The code first places each key using the binary search tree rule. As recursion returns, it updates each node's height and computes its balance factor:

`balance factor = height(left subtree) - height(right subtree)`

If the factor is greater than `1` or less than `-1`, the insertion path identifies one of four cases (LL, RR, LR, or RL), and the corresponding rotation restores balance. For this sequence, inserting `44` makes the subtree rooted at `45` a Left-Right case. A left rotation at `41`, followed by a right rotation at `45`, makes `44` the root of that small subtree.

## Result after inserting 44

```text
             40
           /    \
         30      46
        /  \    /  \
      20   35  44   60
                /\  /\
               41 45 50 70
```

The in-order traversal is `20 30 35 40 41 44 45 46 50 60 70`, confirming the binary-search ordering.

## Build and run

With a C++11 or newer compiler:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic avl_tree.cpp -o avl_tree
./avl_tree
```
