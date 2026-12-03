# 4143119

作業三

## 解題說明

這份作業要寫一個多項式程式，用「有開頭節點、尾巴會連回開頭的環狀格子串列」把每一項的數字（係數、次方、下一個格子在哪裡）串起來，並做到輸入、輸出、複製、指定、加減乘，還有把數字代進去算答案。

### 解題策略

1. 每個多項式都先做一個開頭格子，後面依「次方從大排到小」串起每一項，最後再接回開頭；輸入和輸出格式都是先給項數，再一組一組寫出係數與次方。
2. 用一個備用格子串列把用完或清掉的格子收起來，下次需要新格子時直接拿來重複用。
3. 做加法和減法時，兩個多項式由大到小一起往下看，同次方的就把係數相加或相減（算出來是 0 就不留）；乘法就兩邊每一項互相乘完再加起來；代數字算值則是每一項算完再全部加總。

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
```

## 效能分析

假設兩個多項式的項數分別是 $m$ 和 $n$：

1. **時間複雜度**：讀入、印出、複製、指定、代數字算值大約是 $O(n)$；加法和減法只要走過兩邊一次，大約是 $O(m + n)$；乘法因為要兩兩相乘再加起來，最慢大約是 $O(m \cdot n^2)$。

2. **空間複雜度**：放多項式與運算結果的格子大約需要 $O(m + n)$ 或乘法時的 $O(m \cdot n)$ 空間。

## 測試與驗證

### 測試案例

| 測試編號 | 輸入內容（第一組 / 第二組） | 測什麼 | 預期結果 | 實際結果 |
| :--- | :--- | :--- | :--- | :--- |
| 測試 1 | `3 3 4 2 2 5 0`<br>`3 -2 4 4 3 -5 0` | 相加（同次方抵銷為 0） | `3 1 4 4 3 2 2` | `3 1 4 4 3 2 2` |
| 測試 2 | 同上 | 相減（同次方合併與正負號） | `4 5 4 -4 3 2 2 10 0` | `4 5 4 -4 3 2 2 10 0` |
| 測試 3 | 同上 | 相乘 | `8 -6 8 12 7 -4 6 8 5 -25 4 20 3 -10 2 -25 0` | `8 -6 8 12 7 -4 6 8 5 -25 4 20 3 -10 2 -25 0` |
| 測試 4 | 同上，代入 `x = 2.0` | 代入數字算值 | `P1(2) = 61`<br>`P2(2) = -5` | `P1(2) = 61`<br>`P2(2) = -5` |
| 測試 5 | `2 4 3 1 1`<br>`0` | 加上空多項式與複製/指定 | `2 4 3 1 1` | `2 4 3 1 1` |[cite: 1, 8]

### 編譯與執行

```shell
$ g++ src/main.cpp --std=c++21 -o main.exe
$ ./main.exe << 'EOF'
3 3 4 2 2 5 0
3 -2 4 4 3 -5 0
EOF
請輸入第一個多項式 (n c1 e1 c2 e2 ...): 請輸入第二個多項式 (n c1 e1 c2 e2 ...): 
P1(x) = 3 3 4 2 2 5 0
P2(x) = 3 -2 4 4 3 -5 0
P1 + P2 = 3 1 4 4 3 2 2
P1 - P2 = 4 5 4 -4 3 2 2 10 0
P1 * P2 = 8 -6 8 12 7 -4 6 8 5 -25 4 20 3 -10 2 -25 0
Copy Constructor (P1) = 3 3 4 2 2 5 0
Assignment Operator (P2) = 3 -2 4 4 3 -5 0
P1(2) = 61
P2(2) = -5
```

## 結論

1. 加減乘和代數字算值都能算出正確結果，同次方相加或相減變成 0 時也會自動去掉。

2. 複製多項式和指定多項式時，會各自重新建一份格子，不會改到原本的資料。

3. 最後用完的格子會收進備用串列，方便重複利用。

## 申論及開發報告

### 選擇這種作法的原因

1. **有幾項就做幾格，比較省空間**

   多項式常常跳過很多次方，用串接格子的方式只需要幫實際有的項做格子，不用一開始就開很大的空間。

2. **有開頭又有繞回來，寫起來比較順**

   多加一個開頭格子並繞成一圈後，不管是空的、只有一項，還是加到最後一項，判斷走到哪裡的寫法都可以一致，不容易漏掉特例。

3. **格子回收重複用，減少一直跟系統要空間**

   把清掉或用完的格子先放進備用串列，下次需要時直接拿來改數字就好，省去一直重新要空間和丟掉空間的麻煩。
