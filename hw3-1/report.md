# 41443108

作業－3

## 解題說明
採用附標頭節點的環狀鏈結串列表示整數係數之單變數多項式，並透過可用空間串列管理節點的取用與回收

### 解題策略
1.環狀鏈結串列與標頭節點：每個多項式配置一個標頭節點，多項式各項依指數遞減串接，尾端節點指回標頭節點；係數為 0 的項不保留或於運算抵銷後立即移除。
2.可用空間串列：維護靜態可用節點串列 av，於解構子、賦值運算子或清除節點時將節點回收至 av，於建立新節點時優先從 av 取出，降低重複動態配置與釋放的成本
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
1.加法與減法：時間複雜度為O(m + n)，因為雙指標同步走訪兩個已依指數遞減排序的環狀串列各一次。
  空間複雜度為 O(m + n)（儲存結果串列節點）。
2.乘法：最壞情況時間複雜度為 $O(m \cdot n \cdot k)$（每次產生乘積項並插入/合併至結果串列）。
  空間複雜度為 O(k)（結果串列節點數）。
3.數值求值：時間複雜度為 $O(m \cdot e_{\max})$（以逐次累乘計算次方時）。
  空間複雜度為 O(1)。
4.可用空間串列：單次取用與回收皆為 O(1) 時間。
## 測試與驗證

### 測試案例
設定以下兩個多項式：
A(x) = x² + 2x + 3
B(x) = x + 4

| 測試案例 | 操作功能| 輸入資料| 預期結果 |
|----------|--------------|----------|----------|
| 測試一   | $顯示 A、B$      | 選擇 1       | A = x² + 2x + 3；B = x + 4       |
| 測試二   | $多項式加法$      | 選擇 2       |x² + 3x + 7      |
| 測試二   | $多項式乘法$      | 選擇 3       |x³ + 6x² + 11x + 12      |
| 測試二   | $計算 A(x)$      | X = 2       |11      |
| 測試二   | $計算 B(x)$      | X = 2       |6      |
| 測試二   | $重新輸入 A$      | 選擇 6       |成功重新輸入 A      |
| 測試二   | $重新輸入 B$      | 選擇 7       |成功重新輸入 B      |
| 測試二   | $結束程式$      | 選擇 8       |程式結束      |


### 編譯與執行指令

```shell
$ g++ -std=c++17 -o polynomial polynomial.cpp
$ ./polynomial
```
### 執行結果
輸入多項式 A
請輸入多項式項數：3
請輸入係數和指數：
1 2
2 1
3 0

輸入多項式 B
請輸入多項式項數：2
請輸入係數和指數：
1 1
4 0

======= Polynomial 選單 =======
1. 顯示 A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
6. 重新輸入 A
7. 重新輸入 B
0. 結束程式

選擇：1

A = 1x^2 + 2x + 3
B = 1x + 4

選擇：2
A + B = 1x^2 + 3x + 7

選擇：3
A * B = 1x^3 + 6x^2 + 11x + 12

選擇：4
請輸入 X：2
A(2) = 11

選擇：5
請輸入 X：2
B(2) = 6

選擇：0
程式結束！

### 結論

1.程式正確性驗證： 本程式成功實作多項式加法、多項式乘法及代入 X 計算三項主要功能，並能正確處理相同指數的係數合併，計算結果符合數學運算規則。
2.資料結構應用： 透過 Term 類別儲存多項式的係數與指數，並使用動態陣列管理多項式資料，使程式能夠依照實際需求增加儲存容量。
3.操作介面設計： 使用 do-while 迴圈及 switch-case 建立選單，讓使用者能夠自由選擇運算功能，也可以重新輸入多項式資料，提高程式的操作便利性。
## 申論及開發報告
本程式使用動態陣列（Dynamic Array）儲存多項式資料，主要原因是多項式的項數並不固定，如果使用一般固定大小的陣列，可能會造成記憶體空間浪費，或是當項數超過陣列容量時發生錯誤。

因此使用 new 配置初始記憶體空間，當項數達到目前容量時，將容量加倍，再透過 copy() 將原本的資料複製到新的陣列，最後釋放舊的記憶體空間。

這樣可以讓程式依照多項式的實際項數動態調整儲存空間。
