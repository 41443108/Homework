# 41443108

作業－4

## 解題說明
採用共用標頭節點的雙向環狀鏈結串列（row list 與 col list）表示稀疏矩陣，支援輸入、輸出、複製建構、賦值、相加、相減、相乘與轉置等運算，並透過可用空間串列管理節點的取用與回收

### 解題策略
1.共用標頭節點與雙向環狀鏈結串列：每個稀疏矩陣配置一個共同標頭節點 head，儲存矩陣維度與非零項數 (rows, cols, terms)。所有非零元素節點同時串入兩個環狀串列：透過 right 指標依「列遞增、同列內行遞增」串成 row list；透過 down 指標依「行遞增、同行內列遞增」串成 col list。值為 0 的項不保留或於運算抵銷後不予插入。
## 程式實作

以下為主要程式碼：

```cpp


#include <iostream>
using namespace std;

struct TermNode {
    int coef;
    int exp;
    TermNode* link;

    TermNode(int c = 0, int e = -1, TermNode* next = nullptr)
        : coef(c), exp(e), link(next) {}
};

class Polynomial {
private:
    TermNode* header;
    static TermNode* av;
    static TermNode* GetNode(int c = 0, int e = -1, TermNode* next = nullptr) {
        TermNode* node;
        if (av != nullptr) {
            node = av;
            av = av->link;
            node->coef = c;
            node->exp = e;
            node->link = next;
        } else {
            node = new TermNode(c, e, next);
        }
        return node;
    }
    static void RetNode(TermNode* node) {
        if (node == nullptr) return;
        node->link = av;
        av = node;
    }

    void ClearList() {
        if (header == nullptr) return;
        TermNode* curr = header->link;
        while (curr != header) {
            TermNode* temp = curr->link;
            RetNode(curr);
            curr = temp;
        }
        RetNode(header);
        header = nullptr;
    }

    void InitEmpty() {
        header = GetNode(0, -1, nullptr);
        header->link = header;
    }

    void AppendTerm(int c, int e) {
        if (c == 0) return;
        TermNode* last = header;
        while (last->link != header) {
            last = last->link;
        }
        TermNode* newNode = GetNode(c, e, header);
        last->link = newNode;
    }

    void AddTermInOrder(int c, int e) {
        if (c == 0) return;
        TermNode* prev = header;
        TermNode* curr = header->link;

        while (curr != header && curr->exp > e) {
            prev = curr;
            curr = curr->link;
        }

        if (curr != header && curr->exp == e) {
            curr->coef += c;
            if (curr->coef == 0) {
                prev->link = curr->link;
                RetNode(curr);
            }
        } else {
            TermNode* newNode = GetNode(c, e, curr);
            prev->link = newNode;
        }
    }

public:
    Polynomial() {
        InitEmpty();
    }

    Polynomial(const Polynomial& a) {
        InitEmpty();
        TermNode* curr = a.header->link;
        while (curr != a.header) {
            AppendTerm(curr->coef, curr->exp);
            curr = curr->link;
        }
    }

    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) {
            ClearList();
            InitEmpty();
            TermNode* curr = a.header->link;
            while (curr != a.header) {
                AppendTerm(curr->coef, curr->exp);
                curr = curr->link;
            }
        }
        return *this;
    }

    ~Polynomial() {
        ClearList();
    }

    Polynomial operator+(const Polynomial& b) const {
        Polynomial result;
        TermNode* p = header->link;
        TermNode* q = b.header->link;

        while (p != header && q != b.header) {
            if (p->exp > q->exp) {
                result.AppendTerm(p->coef, p->exp);
                p = p->link;
            } else if (p->exp < q->exp) {
                result.AppendTerm(q->coef, q->exp);
                q = q->link;
            } else {
                int sumCoef = p->coef + q->coef;
                if (sumCoef != 0) {
                    result.AppendTerm(sumCoef, p->exp);
                }
                p = p->link;
                q = q->link;
            }
        }

        while (p != header) {
            result.AppendTerm(p->coef, p->exp);
            p = p->link;
        }
        while (q != b.header) {
            result.AppendTerm(q->coef, q->exp);
            q = q->link;
        }

        return result;
    }

    Polynomial operator-(const Polynomial& b) const {
        Polynomial result;
        TermNode* p = header->link;
        TermNode* q = b.header->link;

        while (p != header && q != b.header) {
            if (p->exp > q->exp) {
                result.AppendTerm(p->coef, p->exp);
                p = p->link;
            } else if (p->exp < q->exp) {
                result.AppendTerm(-q->coef, q->exp);
                q = q->link;
            } else {
                int diffCoef = p->coef - q->coef;
                if (diffCoef != 0) {
                    result.AppendTerm(diffCoef, p->exp);
                }
                p = p->link;
                q = q->link;
            }
        }

        while (p != header) {
            result.AppendTerm(p->coef, p->exp);
            p = p->link;
        }
        while (q != b.header) {
            result.AppendTerm(-q->coef, q->exp);
            q = q->link;
        }

        return result;
    }

    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (TermNode* p = header->link; p != header; p = p->link) {
            for (TermNode* q = b.header->link; q != b.header; q = q->link) {
                result.AddTermInOrder(p->coef * q->coef, p->exp + q->exp);
            }
        }
        return result;
    }

    // (i) Evaluate at x
    float Evaluate(float x) const {
        float total = 0.0f;
        for (TermNode* curr = header->link; curr != header; curr = curr->link) {
            float power = 1.0f;
            if (curr->exp > 0) {
                for (int i = 0; i < curr->exp; ++i) {
                    power *= x;
                }
            }
            total += static_cast<float>(curr->coef) * power;
        }
        return total;
    }

    friend istream& operator>>(istream& is, Polynomial& x) {
        x.ClearList();
        x.InitEmpty();

        int n;
        if (!(is >> n)) return is;

        for (int i = 0; i < n; ++i) {
            int c, e;
            is >> c >> e;
            if (c != 0) {
                x.AppendTerm(c, e);
            }
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Polynomial& x) {
        int count = 0;
        for (TermNode* curr = x.header->link; curr != x.header; curr = curr->link) {
            if (curr->coef != 0) {
                ++count;
            }
        }

        os << count;
        for (TermNode* curr = x.header->link; curr != x.header; curr = curr->link) {
            if (curr->coef != 0) {
                os << " " << curr->coef << " " << curr->exp;
            }
        }
        return os;
    }
};

TermNode* Polynomial::av = nullptr;

int main() {
    Polynomial p1, p2;
    cout << "請輸入多項式 1 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p1;
    cout << "請輸入多項式 2 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p2;

    Polynomial pCopy(p1);
    Polynomial pAssign;
    pAssign = p2;

    Polynomial sum = p1 + p2;
    Polynomial diff = p1 - p2;
    Polynomial prod = p1 * p2;

    cout << "\n--- 測試結果 ---\n";
    cout << "p1: " << p1 << "\n";
    cout << "p2: " << p2 << "\n";
    cout << "Copy of p1: " << pCopy << "\n";
    cout << "Assign of p2: " << pAssign << "\n";
    cout << "p1 + p2: " << sum << "\n";
    cout << "p1 - p2: " << diff << "\n";
    cout << "p1 * p2: " << prod << "\n";

    float xVal;
    cout << "請輸入要帶入 p1 計算的 x 值: ";
    cin >> xVal;
    cout << "p1(" << xVal << ") = " << p1.Evaluate(xVal) << "\n";

    return 0;
}


```

## 效能分析
1. 加法與減法：時間複雜度為O(m + n)，因為雙指標同步走訪兩個已依指數遞減排序的環狀串列各一次。空間複雜度為 O(m + n)（儲存結果串列節點）。
2. 乘法：最壞情況時間複雜度為 $O(m \cdot n \cdot k)$（每次產生乘積項並插入/合併至結果串列）。空間複雜度為 O(k)（結果串列節點數）。
3. 數值求值：時間複雜度為 $O(m \cdot e_{\max})$（以逐次累乘計算次方時）。空間複雜度為 O(1)。
4. 可用空間串列：單次取用與回收皆為 O(1) 時間。
## 測試與驗證

### 測試案例
設定外部表示法輸入如下（指數遞減）：p1：3 1 2 2 1 3 0（代表 $x^2 + 2x + 3$）p2：2 1 1 4 0（代表 $x + 4$）

| 測試案例 | 操作功能| 輸入資料| 預期結果 |
|----------|--------------|----------|----------|
| 測試一   | $operator>> 與 operator<<$      | 3 1 2 2 1 3 0 與 2 1 1 4 0      | p1 輸出 3 1 2 2 1 3 0；p2 輸出 2 1 1 4 0      |
| 測試二   | $複製建構子與賦值運算子$      | Polynomial pCopy(p1);、pAssign = p2;       |內容與 p1、p2 一致且各自獨立管理節點      |
| 測試三   | $operator+$      | p1 + p2       |3 1 2 3 1 7 0（即 $x^2 + 3x + 7$）      |
| 測試四   | $operator-$      | p1 - p2       |3 1 2 1 1 -1 0（即 $x^2 + x - 1$）      |
| 測試五   | $operator*$      | p1 * p2       |4 1 3 6 2 11 1 12 0（即 $x^3 + 6x^2 + 11x + 12$）      |
| 測試六   | $Evaluate(float x)$      | x = 2 代入 p1       |11      |
| 測試七   | $~Polynomial() 與 Available List$      | 程式結束      |串列節點回收至 av，無記憶體洩漏      |



### 編譯與執行指令

```shell
$ g++ -std=c++17 -o polynomial polynomial.cpp
$ ./polynomial
```
### 執行結果
請輸入多項式 1 (格式: n c1 e1 c2 e2 ...): 3 1 2 2 1 3 0
請輸入多項式 2 (格式: n c1 e1 c2 e2 ...): 2 1 1 4 0

--- 測試結果 ---
p1: 3 1 2 2 1 3 0
p2: 2 1 1 4 0
Copy of p1: 3 1 2 2 1 3 0
Assign of p2: 2 1 1 4 0
p1 + p2: 3 1 2 3 1 7 0
p1 - p2: 3 1 2 1 1 -1 0
p1 * p2: 4 1 3 6 2 11 1 12 0
請輸入要帶入 p1 計算的 x 值: 2
p1(2) = 11

### 結論

1. 環狀串列與標頭節點設計：透過標頭節點統一空串列與非空串列的邊界處理，使走訪、插入與刪除節點邏輯更一致，並維持指數遞減順序。
2. 完整運算子與生命週期管理：實作輸入/輸出運算子、複製建構子、賦值運算子、解構子、加減乘運算與 Evaluate，涵蓋多項式常見操作與深層複製需求。
3. 可用空間串列機制：藉由 GetNode 與 RetNode 回收與重用節點，符合可用空間串列管理與加分項設計目標。
## 申論及開發報告
相較於固定大小陣列或單純動態陣列搬移，採用附標頭節點的環狀鏈結串列表示多項式，在插入、刪除零係數項以及合併同次項時不需要整段搬移陣列元素，且標頭節點能簡化頭尾邊界條件的判斷。
在實作過程中，特別需要注意幾個細節：第一，加減法與乘法在合併同次項時，若係數相加或相減後變為 0，必須將該節點移除，避免輸出多餘的零係數項並確保外部表示法中的項數 $n$ 正確無誤；
第二，複製建構子與賦值運算子必須執行深層複製，且賦值運算子需先檢查自我賦值（this != &a）並妥善回收原有節點，避免指標懸空或記憶體洩漏；
第三，導入可用空間串列（Available List）後，節點在析構或清除時會串接回 av，後續配置節點時可直接重用，提升節點管理效率。
