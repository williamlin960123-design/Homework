# 41443119

作業四

## 解題說明

這題要用兩條環狀鏈結串列（Circular Linked List）來實作稀疏矩陣，跟加減乘、轉置這些運算。每個非零元素都是一個節點，裡面有 `rowLink`（`right`）、`colLink`（`down`）、`row`、`col`、`value`。列跟行共用同一個 `headNode`，再多一個 `dimNode` 存矩陣大小跟有幾個非零項。

### 解題策略

1. 寫一個 `MatrixNode`，並用靜態指標 `av` 做 available-space list，透過 `getNode()` 和 `retNode()` 來跟系統省一點一直 `new`/`delete` 的步驟。
2. `headNode` 同時當作 `rowLink`（依 row 再依 col 排）跟 `colLink`（依 col 再依 row 排）的頭跟尾。
3. **加法與減法**：因為 `rowLink` 已經排好了，直接開兩個指標同時往下走，比較位置合併起來就好。
4. **轉置**：直接照著原本的 `colLink` 跑一圈，把 `row` 跟 `col` 對調再塞進新矩陣。
5. **乘法**：先把右邊的矩陣 `b` 轉置成 `bT`，這樣就變成拿左邊的列跟 `bT` 的列做雙指標內積，不用一直重頭找。

## 程式實作

程式碼只有用到 `<iostream>`：

```cpp
#include <iostream>

using namespace std;

class Matrix;

struct MatrixNode {
    MatrixNode* rowLink;
    MatrixNode* colLink;
    int row;
    int col;
    int value;

    MatrixNode(int r = 0, int c = 0, int v = 0)
        : rowLink(nullptr), colLink(nullptr), row(r), col(c), value(v) {}
};

class Matrix {
private:
    MatrixNode* dimNode;
    MatrixNode* headNode;
    static MatrixNode* av;

    static MatrixNode* getNode(int r, int c, int v) {
        MatrixNode* node;
        if (av != nullptr) {
            node = av;
            av = av->rowLink;
            node->row = r;
            node->col = c;
            node->value = v;
            node->rowLink = nullptr;
            node->colLink = nullptr;
        } else {
            node = new MatrixNode(r, c, v);
        }
        return node;
    }

    static void retNode(MatrixNode* node) {
        node->rowLink = av;
        node->colLink = nullptr;
        av = node;
    }

    void initEmpty(int rows, int cols) {
        dimNode = getNode(rows, cols, 0);
        headNode = getNode(-1, -1, 0);
        headNode->rowLink = headNode;
        headNode->colLink = headNode;
        dimNode->rowLink = headNode;
    }

    void insertTerm(MatrixNode*& lastRow, int r, int c, int v) {
        if (v == 0) return;
        MatrixNode* newNode = getNode(r, c, v);
        newNode->rowLink = headNode;
        lastRow->rowLink = newNode;
        lastRow = newNode;

        MatrixNode* prevCol = headNode;
        MatrixNode* currCol = headNode->colLink;
        while (currCol != headNode && (currCol->col < c || (currCol->col == c && currCol->row < r))) {
            prevCol = currCol;
            currCol = currCol->colLink;
        }
        newNode->colLink = currCol;
        prevCol->colLink = newNode;
        dimNode->value++;
    }

    void clear() {
        if (headNode == nullptr) return;
        MatrixNode* curr = headNode->rowLink;
        while (curr != headNode) {
            MatrixNode* next = curr->rowLink;
            retNode(curr);
            curr = next;
        }
        retNode(headNode);
        retNode(dimNode);
        headNode = nullptr;
        dimNode = nullptr;
    }

public:
    Matrix() {
        initEmpty(0, 0);
    }

    Matrix(int rows, int cols) {
        initEmpty(rows, cols);
    }

    Matrix(const Matrix& a) {
        initEmpty(a.dimNode->row, a.dimNode->col);
        MatrixNode* lastRow = headNode;
        MatrixNode* curr = a.headNode->rowLink;
        while (curr != a.headNode) {
            insertTerm(lastRow, curr->row, curr->col, curr->value);
            curr = curr->rowLink;
        }
    }

    const Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        clear();
        initEmpty(a.dimNode->row, a.dimNode->col);
        MatrixNode* lastRow = headNode;
        MatrixNode* curr = a.headNode->rowLink;
        while (curr != a.headNode) {
            insertTerm(lastRow, curr->row, curr->col, curr->value);
            curr = curr->rowLink;
        }
        return *this;
    }

    ~Matrix() {
        clear();
    }

    friend istream& operator>>(istream& is, Matrix& m) {
        int rows, cols, terms;
        if (!(is >> rows >> cols >> terms)) return is;
        m.clear();
        m.initEmpty(rows, cols);
        MatrixNode* lastRow = m.headNode;
        for (int i = 0; i < terms; i++) {
            int r, c, v;
            is >> r >> c >> v;
            if (v != 0) {
                m.insertTerm(lastRow, r, c, v);
            }
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Matrix& m) {
        os << "Dimensions: " << m.dimNode->row << " x " << m.dimNode->col
           << ", Terms: " << m.dimNode->value << '\n';
        MatrixNode* curr = m.headNode->rowLink;
        while (curr != m.headNode) {
            os << "(" << curr->row << ", " << curr->col << ", " << curr->value << ")\n";
            curr = curr->rowLink;
        }
        return os;
    }

    Matrix operator+(const Matrix& b) const {
        if (dimNode->row != b.dimNode->row || dimNode->col != b.dimNode->col) {
            return Matrix(0, 0);
        }
        Matrix result(dimNode->row, dimNode->col);
        MatrixNode* lastRow = result.headNode;
        MatrixNode* p = headNode->rowLink;
        MatrixNode* q = b.headNode->rowLink;

        while (p != headNode && q != b.headNode) {
            if (p->row < q->row || (p->row == q->row && p->col < q->col)) {
                result.insertTerm(lastRow, p->row, p->col, p->value);
                p = p->rowLink;
            } else if (q->row < p->row || (q->row == p->row && q->col < p->col)) {
                result.insertTerm(lastRow, q->row, q->col, q->value);
                q = q->rowLink;
            } else {
                int sum = p->value + q->value;
                if (sum != 0) {
                    result.insertTerm(lastRow, p->row, p->col, sum);
                }
                p = p->rowLink;
                q = q->rowLink;
            }
        }
        while (p != headNode) {
            result.insertTerm(lastRow, p->row, p->col, p->value);
            p = p->rowLink;
        }
        while (q != b.headNode) {
            result.insertTerm(lastRow, q->row, q->col, q->value);
            q = q->rowLink;
        }
        return result;
    }

    Matrix operator-(const Matrix& b) const {
        if (dimNode->row != b.dimNode->row || dimNode->col != b.dimNode->col) {
            return Matrix(0, 0);
        }
        Matrix result(dimNode->row, dimNode->col);
        MatrixNode* lastRow = result.headNode;
        MatrixNode* p = headNode->rowLink;
        MatrixNode* q = b.headNode->rowLink;

        while (p != headNode && q != b.headNode) {
            if (p->row < q->row || (p->row == q->row && p->col < q->col)) {
                result.insertTerm(lastRow, p->row, p->col, p->value);
                p = p->rowLink;
            } else if (q->row < p->row || (q->row == p->row && q->col < p->col)) {
                result.insertTerm(lastRow, q->row, q->col, -q->value);
                q = q->rowLink;
            } else {
                int diff = p->value - q->value;
                if (diff != 0) {
                    result.insertTerm(lastRow, p->row, p->col, diff);
                }
                p = p->rowLink;
                q = q->rowLink;
            }
        }
        while (p != headNode) {
            result.insertTerm(lastRow, p->row, p->col, p->value);
            p = p->rowLink;
        }
        while (q != b.headNode) {
            result.insertTerm(lastRow, q->row, q->col, -q->value);
            q = q->rowLink;
        }
        return result;
    }

    Matrix Transpose() const {
        Matrix result(dimNode->col, dimNode->row);
        MatrixNode* lastRow = result.headNode;
        MatrixNode* curr = headNode->colLink;
        while (curr != headNode) {
            result.insertTerm(lastRow, curr->col, curr->row, curr->value);
            curr = curr->colLink;
        }
        return result;
    }

    Matrix operator*(const Matrix& b) const {
        if (dimNode->col != b.dimNode->row) {
            return Matrix(0, 0);
        }
        Matrix result(dimNode->row, b.dimNode->col);
        MatrixNode* lastRow = result.headNode;
        Matrix bT = b.Transpose();

        MatrixNode* pRowStart = headNode->rowLink;
        while (pRowStart != headNode) {
            int r = pRowStart->row;
            MatrixNode* qRowStart = bT.headNode->rowLink;
            while (qRowStart != bT.headNode) {
                int c = qRowStart->row;
                int sum = 0;
                MatrixNode* p = pRowStart;
                MatrixNode* q = qRowStart;
                while (p != headNode && p->row == r && q != bT.headNode && q->row == c) {
                    if (p->col < q->col) {
                        p = p->rowLink;
                    } else if (q->col < p->col) {
                        q = q->rowLink;
                    } else {
                        sum += p->value * q->value;
                        p = p->rowLink;
                        q = q->rowLink;
                    }
                }
                if (sum != 0) {
                    result.insertTerm(lastRow, r, c, sum);
                }
                while (qRowStart != bT.headNode && qRowStart->row == c) {
                    qRowStart = qRowStart->rowLink;
                }
            }
            while (pRowStart != headNode && pRowStart->row == r) {
                pRowStart = pRowStart->rowLink;
            }
        }
        return result;
    }
};

MatrixNode* Matrix::av = nullptr;

int main() {
    Matrix A, B;
    cout << "Enter Matrix A (rows cols terms, then row col value):\n";
    cin >> A;
    cout << "Enter Matrix B (rows cols terms, then row col value):\n";
    cin >> B;

    cout << "\nMatrix A:\n" << A;
    cout << "\nMatrix B:\n" << B;
    cout << "\nA + B:\n" << (A + B);
    cout << "\nA - B:\n" << (A - B);
    cout << "\nTranspose(A):\n" << A.Transpose();
    cout << "\nA * B:\n" << (A * B);

    Matrix CopyA(A);
    Matrix AssignB;
    AssignB = B;
    cout << "\nCopy Constructor CopyA:\n" << CopyA;
    cout << "\nAssignment Operator AssignB:\n" << AssignB;

    return 0;
}
```

## 效能分析

假設矩陣 $A$ 有 $t_A$ 個非零項，矩陣 $B$ 有 $t_B$ 個非零項：

1. 時間複雜度：
   - 輸出 (`operator<<`) 跟解構子 (`~Matrix`)：只要順著 `rowLink` 走一圈，所以是 $O(t_A)$。
   - 輸入 (`operator>>`)、複製建構子跟指派運算子：插節點時要找 `colLink` 對應的位置，最差會走到 $O(t_A^2)$。
   - 加法跟減法：雙指標合併是 $O(t_A + t_B)$，不過加上每次維持 `colLink` 順序的插入，最差也是 $O((t_A + t_B)^2)$。
   - 轉置：照著 `colLink` 跑一次再插進去，最差 $O(t_A^2)$。
   - 乘法：把 $A$ 每一列跟 $B^T$ 每一列抓出來做雙指標內積，最差 $O(t_A \cdot t_B)$。
2. 空間複雜度：只存非零節點跟兩個固定節點（`headNode`、`dimNode`），沒有另外開一堆列跟行的 header array，所以是 $O(t_A)$。

## 測試與驗證

### 測試案例

測資用兩個 $3 \times 3$ 矩陣，$A$ 有 `(0,0,1)`, `(1,1,2)`, `(2,2,3)`，$B$ 有 `(0,0,4)`, `(0,2,5)`, `(2,2,-3)`：

| 測試案例 | 運算項目 | 預期輸出非零項 | 實際輸出非零項 |
|----------|----------|----------------|----------------|
| 測試一   | $A + B$  | `(0,0,5)`, `(0,2,5)`, `(1,1,2)` | `(0,0,5)`, `(0,2,5)`, `(1,1,2)` |
| 測試二   | $A - B$  | `(0,0,-3)`, `(0,2,-5)`, `(1,1,2)`, `(2,2,6)` | `(0,0,-3)`, `(0,2,-5)`, `(1,1,2)`, `(2,2,6)` |
| 測試三   | $A^T$    | `(0,0,1)`, `(1,1,2)`, `(2,2,3)` | `(0,0,1)`, `(1,1,2)`, `(2,2,3)` |
| 測試四   | $A \times B$ | `(0,0,4)`, `(0,2,5)`, `(2,2,-9)` | `(0,0,4)`, `(0,2,5)`, `(2,2,-9)` |
| 測試五   | 複製與指派 | 跟原本的 $A, B$ 一樣 | 跟原本的 $A, B$ 一樣 |

### 編譯與執行指令

```shell
Enter Matrix A (rows cols terms, then row col value):
3 3 3
0 0 1
1 1 2
2 2 3
Enter Matrix B (rows cols terms, then row col value):
3 3 3
0 0 4
0 2 5
2 2 -3

Matrix A:
Dimensions: 3 x 3, Terms: 3
(0, 0, 1)
(1, 1, 2)
(2, 2, 3)

Matrix B:
Dimensions: 3 x 3, Terms: 3
(0, 0, 4)
(0, 2, 5)
(2, 2, -3)

A + B:
Dimensions: 3 x 3, Terms: 3
(0, 0, 5)
(0, 2, 5)
(1, 1, 2)

A - B:
Dimensions: 3 x 3, Terms: 4
(0, 0, -3)
(0, 2, -5)
(1, 1, 2)
(2, 2, 6)

Transpose(A):
Dimensions: 3 x 3, Terms: 3
(0, 0, 1)
(1, 1, 2)
(2, 2, 3)

A * B:
Dimensions: 3 x 3, Terms: 3
(0, 0, 4)
(0, 2, 5)
(2, 2, -9)

Copy Constructor CopyA:
Dimensions: 3 x 3, Terms: 3
(0, 0, 1)
(1, 1, 2)
(2, 2, 3)

Assignment Operator AssignB:
Dimensions: 3 x 3, Terms: 3
(0, 0, 4)
(0, 2, 5)
(2, 2, -3)
```

### 結論

1. 輸出入、複製建構、指派運算子跟解構回收都可以正常運作。
2. 像 `A + B` 的 `(2,2)` 加完變 0，程式有擋掉不會存進去，有符合稀疏矩陣的定義。
3. 乘法先轉置再跑雙指標內積，算出來的結果也是對的。

## 申論及開發報告

### 為什麼用共用表頭雙環狀串列跟 av list

寫這份作業時選擇這種寫法主要考慮這幾點：

1. **比較省空間**  
   如果照傳統十字鏈結串列每一列、每一行都開一個 header node，矩陣很大但東西很少的時候會很浪費空間。現在只用一個 `headNode` 跟 `dimNode`，非零項有多少就開多少。

2. **不用一直跟系統要記憶體**  
   加減乘跟轉置會生出很多暫時的矩陣，用完就丟。多寫一個 `av` 串列把不用的節點收起來，下次要開新節點直接拿回來用，寫起來比較符合課本教的記憶體回收做法。

3. **運算比較好寫**  
   因為 `rowLink` 跟 `colLink` 本來就是排好順序的，加減法只要雙指標同步走就好，轉置也是沿著 `colLink` 掃一次就行，乘法搭配轉置之後也比較不會繞暈。
