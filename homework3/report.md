# 41443119

作業三

## 解題說明

本題要求以 C++ 實作一元整數係數多項式類別 `Polynomial`，底層採用附標頭節點（header node）的環狀鏈結串列（circular linked list）儲存各項（`coef`、`exp`、`link`），並搭配可用空間串列（available-space list）回收節點，支援輸入輸出、複製建構子、指派運算子、加減乘運算與代入求值。

### 解題策略

1. 每個多項式配置一個 `header` 節點形成環狀鏈結串列，多項式各項依指數嚴格遞減（$e_1 > e_2 > \dots > e_n$）串接，外部格式為 $n, c_1, e_1, \dots, c_n, e_n$。
2. 透過靜態指標 `av` 維護可用空間串列（`GetNode` 取用或配置、`RetNode` / `Clear` / `~Polynomial` 回收），減少頻繁 `new` / `delete` 的成本[cite: 1, 2]。
3. 加法與減法採雙指標同步掃描兩個已排序串列，依指數大小合併或附加非零項；乘法逐項相乘後累加至結果多項式；`Evaluate(float x)` 逐項計算 $c_i \cdot x^{e_i}$ 並回傳 `float`。

## 程式實作

以下為主要程式碼：

```cpp
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

class Polynomial;

class ChainNode {
    friend class Polynomial;
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);

private:
    int coef;
    int exp;
    ChainNode* link;

public:
    ChainNode(int c = 0, int e = 0, ChainNode* next = nullptr)
        : coef(c), exp(e), link(next) {}
};

class Polynomial {
private:
    ChainNode* header;
    static ChainNode* av;

    static ChainNode* GetNode(int c = 0, int e = 0, ChainNode* next = nullptr) {
        ChainNode* node;
        if (av) {
            node = av;
            av = av->link;
            node->coef = c;
            node->exp = e;
            node->link = next;
        } else {
            node = new ChainNode(c, e, next);
        }
        return node;
    }

    static void RetNode(ChainNode* node) {
        node->link = av;
        av = node;
    }

    void Clear() {
        if (!header) return;
        ChainNode* curr = header->link;
        if (curr != header) {
            ChainNode* last = curr;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = curr;
        }
        header->link = header;
    }

    void Attach(int c, int e, ChainNode*& last) {
        if (c == 0) return;
        ChainNode* newNode = GetNode(c, e, header);
        last->link = newNode;
        last = newNode;
    }

public:
    Polynomial() {
        header = GetNode(0, -1, nullptr);
        header->link = header;
    }

    Polynomial(const Polynomial& a) {
        header = GetNode(0, -1, nullptr);
        header->link = header;
        ChainNode* last = header;
        for (ChainNode* curr = a.header->link; curr != a.header; curr = curr->link) {
            Attach(curr->coef, curr->exp, last);
        }
    }

    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) {
            Clear();
            ChainNode* last = header;
            for (ChainNode* curr = a.header->link; curr != a.header; curr = curr->link) {
                Attach(curr->coef, curr->exp, last);
            }
        }
        return *this;
    }

    ~Polynomial() {
        if (header) {
            ChainNode* last = header;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = header;
            header = nullptr;
        }
    }

    Polynomial operator+(const Polynomial& b) const {
        Polynomial result;
        ChainNode* last = result.header;
        ChainNode* p = header->link;
        ChainNode* q = b.header->link;

        while (p != header && q != b.header) {
            if (p->exp == q->exp) {
                int sum = p->coef + q->coef;
                if (sum != 0) {
                    result.Attach(sum, p->exp, last);
                }
                p = p->link;
                q = q->link;
            } else if (p->exp > q->exp) {
                result.Attach(p->coef, p->exp, last);
                p = p->link;
            } else {
                result.Attach(q->coef, q->exp, last);
                q = q->link;
            }
        }

        while (p != header) {
            result.Attach(p->coef, p->exp, last);
            p = p->link;
        }
        while (q != b.header) {
            result.Attach(q->coef, q->exp, last);
            q = q->link;
        }
        return result;
    }

    Polynomial operator-(const Polynomial& b) const {
        Polynomial result;
        ChainNode* last = result.header;
        ChainNode* p = header->link;
        ChainNode* q = b.header->link;

        while (p != header && q != b.header) {
            if (p->exp == q->exp) {
                int diff = p->coef - q->coef;
                if (diff != 0) {
                    result.Attach(diff, p->exp, last);
                }
                p = p->link;
                q = q->link;
            } else if (p->exp > q->exp) {
                result.Attach(p->coef, p->exp, last);
                p = p->link;
            } else {
                result.Attach(-q->coef, q->exp, last);
                q = q->link;
            }
        }

        while (p != header) {
            result.Attach(p->coef, p->exp, last);
            p = p->link;
        }
        while (q != b.header) {
            result.Attach(-q->coef, q->exp, last);
            q = q->link;
        }
        return result;
    }

    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (ChainNode* p = header->link; p != header; p = p->link) {
            Polynomial temp;
            ChainNode* last = temp.header;
            for (ChainNode* q = b.header->link; q != b.header; q = q->link) {
                temp.Attach(p->coef * q->coef, p->exp + q->exp, last);
            }
            result = result + temp;
        }
        return result;
    }

    float Evaluate(float x) const {
        float sum = 0.0f;
        for (ChainNode* curr = header->link; curr != header; curr = curr->link) {
            sum += static_cast<float>(curr->coef) * pow(x, static_cast<float>(curr->exp));
        }
        return sum;
    }

    friend istream& operator>>(istream& is, Polynomial& x) {
        int n;
        if (!(is >> n)) return is;
        x.Clear();
        ChainNode* last = x.header;
        for (int i = 0; i < n; ++i) {
            int c, e;
            is >> c >> e;
            x.Attach(c, e, last);
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Polynomial& x) {
        int count = 0;
        for (ChainNode* curr = x.header->link; curr != x.header; curr = curr->link) {
            ++count;
        }
        os << count;
        for (ChainNode* curr = x.header->link; curr != x.header; curr = curr->link) {
            os << " " << curr->coef << " " << curr->exp;
        }
        return os;
    }
};

ChainNode* Polynomial::av = nullptr;

int main() {
    Polynomial p1, p2;
    cout << "請輸入第一個多項式 (n c1 e1 c2 e2 ...): ";
    if (!(cin >> p1)) {
        istringstream demoInput("3 3 4 2 2 5 0\n3 -2 4 4 3 -5 0\n");
        demoInput >> p1 >> p2;
    } else {
        cout << "請輸入第二個多項式 (n c1 e1 c2 e2 ...): ";
        cin >> p2;
    }

    cout << "\nP1(x) = " << p1 << '\n';
    cout << "P2(x) = " << p2 << '\n';

    Polynomial sum = p1 + p2;
    Polynomial diff = p1 - p2;
    Polynomial prod = p1 * p2;

    cout << "P1 + P2 = " << sum << '\n';
    cout << "P1 - P2 = " << diff << '\n';
    cout << "P1 * P2 = " << prod << '\n';

    Polynomial pCopy(p1);
    Polynomial pAssign;
    pAssign = p2;
    cout << "Copy Constructor (P1) = " << pCopy << '\n';
    cout << "Assignment Operator (P2) = " << pAssign << '\n';

    float x = 2.0f;
    cout << "P1(" << x << ") = " << p1.Evaluate(x) << '\n';
    cout << "P2(" << x << ") = " << p2.Evaluate(x) << '\n';

    return 0;
}
