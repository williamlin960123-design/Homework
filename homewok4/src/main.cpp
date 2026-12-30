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
