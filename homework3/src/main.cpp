#include <iostream>
#include <cmath>
#include <sstream>
#include <string>

using namespace std;

// 前置宣告
template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;

// 多項式項次結構
struct Term {
    int coef;
    int exp;
    Term(int c = 0, int e = 0) : coef(c), exp(e) {}
    bool operator==(const Term& other) const {
        return coef == other.coef && exp == other.exp;
    }
    bool operator!=(const Term& other) const {
        return !(*this == other);
    }
};

// 1. 鏈結節點模板類別
template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class Polynomial<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(const T& element = T(), ChainNode<T>* next = nullptr)
        : data(element), link(next) {}
};

// 3. 鏈結串列走訪器模板類別
template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr) : current(startNode) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &current->data; }

    ChainIterator<T>& operator++() {
        current = current->link;
        return *this;
    }

    ChainIterator<T> operator++(int) {
        ChainIterator<T> old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator<T>& right) const {
        return current != right.current;
    }

    bool operator==(const ChainIterator<T>& right) const {
        return current == right.current;
    }
};

// 2. 附標頭節點之環狀鏈結串列模板類別（含 Available-Space List）
template <class T>
class Chain {
    friend class Polynomial<T>;
public:
    typedef ChainIterator<T> iterator;

private:
    ChainNode<T>* header;
    static ChainNode<T>* av; // 可用空間串列 (Available-space list)

    // 向可用空間串列取得新節點
    static ChainNode<T>* GetNode(const T& element = T(), ChainNode<T>* next = nullptr) {
        ChainNode<T>* node;
        if (av) {
            node = av;
            av = av->link;
            node->data = element;
            node->link = next;
        } else {
            node = new ChainNode<T>(element, next);
        }
        return node;
    }

    // 將單一節點歸還至可用空間串列
    static void RetNode(ChainNode<T>*& x) {
        if (x) {
            x->link = av;
            av = x;
            x = nullptr;
        }
    }

public:
    Chain() {
        header = GetNode();
        header->link = header;
    }

    ~Chain() {
        Clear();
        RetNode(header);
    }

    // 將所有資料節點在 O(1) 時間內整條歸還至 av
    void Clear() {
        if (header && header->link != header) {
            ChainNode<T>* first = header->link;
            ChainNode<T>* last = first;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = first;
            header->link = header;
        }
    }

    bool IsEmpty() const {
        return header->link == header;
    }

    iterator Begin() const {
        return iterator(header->link);
    }

    iterator End() const {
        return iterator(header);
    }

    // 在串列尾端插入節點（維持順序用）
    void InsertBack(const T& element) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        ChainNode<T>* newNode = GetNode(element, header);
        last->link = newNode;
    }
};

template <class T>
ChainNode<T>* Chain<T>::av = nullptr;

// 4. 多項式類別
template <class T = Term>
class Polynomial {
private:
    Chain<Term> poly;

    // 內部輔助函式：取得尾端指標以 O(1) 插入新項
    ChainNode<Term>* AppendTerm(ChainNode<Term>* last, int coef, int exp) {
        if (coef == 0) return last;
        ChainNode<Term>* newNode = Chain<Term>::GetNode(Term(coef, exp), poly.header);
        last->link = newNode;
        return newNode;
    }

public:
    // 預設建構子
    Polynomial() {
        poly.header->data = Term(0, -1); // 標頭節點指數設為 -1 作為哨兵
    }

    // (c) Copy Constructor：深層複製多項式 a
    Polynomial(const Polynomial<T>& a) {
        poly.header->data = Term(0, -1);
        ChainNode<Term>* last = poly.header;
        for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            last = AppendTerm(last, it->coef, it->exp);
        }
    }

    // (d) Assignment Operator：指派多項式 a 給 *this
    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            poly.Clear();
            poly.header->data = Term(0, -1);
            ChainNode<Term>* last = poly.header;
            for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
                last = AppendTerm(last, it->coef, it->exp);
            }
        }
        return *this;
    }

    // (e) Destructor：歸還所有節點至 available-space list
    ~Polynomial() {
        // Chain<Term> 的解構子會自動呼叫 Clear() 並歸還 header 至 av
    }

    // (a) 輸入運算子：格式 n, c1, e1, c2, e2, ..., cn, en
    friend istream& operator>>(istream& is, Polynomial<T>& x) {
        x.poly.Clear();
        int n;
        if (!(is >> n)) return is;
        ChainNode<Term>* last = x.poly.header;
        for (int i = 0; i < n; ++i) {
            int c, e;
            if (is >> c >> e) {
                if (c != 0) {
                    last = x.AppendTerm(last, c, e);
                }
            }
        }
        return is;
    }

    // (b) 輸出運算子：轉回外部整數序列格式輸出
    friend ostream& operator<<(ostream& os, const Polynomial<T>& x) {
        int count = 0;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            count++;
        }
        os << count;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
        return os;
    }

    // (f) 多項式加法：*this + b
    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> c;
        ChainNode<Term>* lastC = c.poly.header;
        Chain<Term>::iterator itA = poly.Begin();
        Chain<Term>::iterator itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                int sum = itA->coef + itB->coef;
                if (sum != 0) {
                    lastC = c.AppendTerm(lastC, sum, itA->exp);
                }
                ++itA;
                ++itB;
            } else if (itA->exp > itB->exp) {
                lastC = c.AppendTerm(lastC, itA->coef, itA->exp);
                ++itA;
            } else {
                lastC = c.AppendTerm(lastC, itB->coef, itB->exp);
                ++itB;
            }
        }

        while (itA != poly.End()) {
            lastC = c.AppendTerm(lastC, itA->coef, itA->exp);
            ++itA;
        }
        while (itB != b.poly.End()) {
            lastC = c.AppendTerm(lastC, itB->coef, itB->exp);
            ++itB;
        }
        return c;
    }

    // (g) 多項式減法：*this - b
    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> c;
        ChainNode<Term>* lastC = c.poly.header;
        Chain<Term>::iterator itA = poly.Begin();
        Chain<Term>::iterator itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                int diff = itA->coef - itB->coef;
                if (diff != 0) {
                    lastC = c.AppendTerm(lastC, diff, itA->exp);
                }
                ++itA;
                ++itB;
            } else if (itA->exp > itB->exp) {
                lastC = c.AppendTerm(lastC, itA->coef, itA->exp);
                ++itA;
            } else {
                lastC = c.AppendTerm(lastC, -itB->coef, itB->exp);
                ++itB;
            }
        }

        while (itA != poly.End()) {
            lastC = c.AppendTerm(lastC, itA->coef, itA->exp);
            ++itA;
        }
        while (itB != b.poly.End()) {
            lastC = c.AppendTerm(lastC, -itB->coef, itB->exp);
            ++itB;
        }
        return c;
    }

    // (h) 多項式乘法：*this * b
    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> result;
        if (poly.IsEmpty() || b.poly.IsEmpty()) {
            return result;
        }

        for (Chain<Term>::iterator itA = poly.Begin(); itA != poly.End(); ++itA) {
            Polynomial<T> temp;
            ChainNode<Term>* lastTemp = temp.poly.header;
            for (Chain<Term>::iterator itB = b.poly.Begin(); itB != b.poly.End(); ++itB) {
                int prodCoef = itA->coef * itB->coef;
                int prodExp = itA->exp + itB->exp;
                if (prodCoef != 0) {
                    lastTemp = temp.AppendTerm(lastTemp, prodCoef, prodExp);
                }
            }
            result = result + temp;
        }
        return result;
    }

    // (i) 多項式求值：代入 float x 計算並回傳結果
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            sum += static_cast<float>(it->coef) * pow(x, static_cast<float>(it->exp));
        }
        return sum;
    }
};

int main() {
    Polynomial<Term> p1, p2;

    cout << "請輸入第一個多項式 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p1;
    cout << "請輸入第二個多項式 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p2;

    cout << "\n--- 測試結果 ---\n";
    cout << "P1(x) 外部表示法: " << p1 << "\n";
    cout << "P2(x) 外部表示法: " << p2 << "\n";

    // 測試 Copy Constructor 與 Assignment Operator
    Polynomial<Term> pCopy(p1);
    Polynomial<Term> pAssign;
    pAssign = p2;
    cout << "Copy P1: " << pCopy << "\n";
    cout << "Assign P2: " << pAssign << "\n";

    // 測試 加、減、乘
    Polynomial<Term> pAdd = p1 + p2;
    Polynomial<Term> pSub = p1 - p2;
    Polynomial<Term> pMul = p1 * p2;

    cout << "P1 + P2 = " << pAdd << "\n";
    cout << "P1 - P2 = " << pSub << "\n";
    cout << "P1 * P2 = " << pMul << "\n";

    // 測試 Evaluate
    float xVal = 2.0f;
    cout << "輸入代入求值的 x: ";
    if (cin >> xVal) {
        cout << "P1(" << xVal << ") = " << p1.Evaluate(xVal) << "\n";
        cout << "P2(" << xVal << ") = " << p2.Evaluate(xVal) << "\n";
    }

    return 0;
}
