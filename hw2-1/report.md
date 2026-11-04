# 41443108

作業－2

## 解題說明
利用動態記憶體配置與結構化資料儲存多項式的各項係數（coef）及指數（exp），並實作多項式加法、多項式乘法及代入 X 計算等功能。

### 解題策略
1.動態陣列： 使用 Term* termArray 儲存多項式各項資料，當陣列容量不足時，透過擴充容量的方式增加儲存空間。
2.選項操作： 使用 do-while 迴圈及 switch-case 建立操作選單，讓使用者可以選擇不同功能，直到輸入 0 才結束程式。
## 程式實作

以下為主要程式碼：

```cpp

#include<iostream>
#include<algorithm>
#include<cmath>
using namespace std;

class Polynomial;

class Term {
    friend class Polynomial;
private:
    float coef;
    int exp;
};

class Polynomial {
private:
    Term* termArray;
    int capacity;
    int terms;

public:
    Polynomial() : capacity(2), terms(0) {
        termArray = new Term[capacity];
    }

    Polynomial(const Polynomial& p) {
        capacity = max(2, p.terms);
        terms = p.terms;
        termArray = new Term[capacity];
        copy(p.termArray, p.termArray + terms, termArray);
    }

    ~Polynomial() {
        delete[] termArray;
    }

    Polynomial& operator=(const Polynomial& p) {
        if (this != &p) {
            delete[] termArray;
            capacity = max(2, p.terms);
            terms = p.terms;
            termArray = new Term[capacity];
            copy(p.termArray, p.termArray + terms, termArray);
        }
        return *this;
    }

    void newTerm(const float theCoef, const int theExp);

    Polynomial Add(const Polynomial& b);

    Polynomial Mult(const Polynomial& b);

    float Eval(float x);

    void Print();
};

// 新增多項式項目
void Polynomial::newTerm(const float theCoef, const int theExp) {
    if (theCoef == 0) return;

    int i = 0;

    while (i < terms && termArray[i].exp > theExp)
        i++;

    if (i < terms && termArray[i].exp == theExp) {
        termArray[i].coef += theCoef;

        if (termArray[i].coef == 0) {
            for (int j = i; j < terms - 1; j++)
                termArray[j] = termArray[j + 1];
            terms--;
        }
        return;
    }

    if (terms == capacity) {
        capacity *= 2;
        Term* temp = new Term[capacity];
        copy(termArray, termArray + terms, temp);
        delete[] termArray;
        termArray = temp;
    }

    for (int j = terms; j > i; j--)
        termArray[j] = termArray[j - 1];

    termArray[i].coef = theCoef;
    termArray[i].exp = theExp;
    terms++;
}

// 多項式加法
Polynomial Polynomial::Add(const Polynomial& b) {
    Polynomial c;

    int aPos = 0, bPos = 0;

    while (aPos < terms && bPos < b.terms) {
        if (termArray[aPos].exp == b.termArray[bPos].exp) {
            float t = termArray[aPos].coef + b.termArray[bPos].coef;

            c.newTerm(t, termArray[aPos].exp);

            aPos++;
            bPos++;
        }
        else if (termArray[aPos].exp < b.termArray[bPos].exp) {
            c.newTerm(b.termArray[bPos].coef,
                b.termArray[bPos].exp);
            bPos++;
        }
        else {
            c.newTerm(termArray[aPos].coef,
                termArray[aPos].exp);
            aPos++;
        }
    }

    for (; aPos < terms; aPos++)
        c.newTerm(termArray[aPos].coef, termArray[aPos].exp);

    for (; bPos < b.terms; bPos++)
        c.newTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);

    return c;
}

// 多項式乘法
Polynomial Polynomial::Mult(const Polynomial& b) {
    Polynomial c;

    for (int i = 0; i < terms; i++) {
        for (int j = 0; j < b.terms; j++) {
            float coef = termArray[i].coef * b.termArray[j].coef;
            int exp = termArray[i].exp + b.termArray[j].exp;

            c.newTerm(coef, exp);
        }
    }

    return c;
}

// 代入 X 計算
float Polynomial::Eval(float x) {
    float result = 0;

    for (int i = 0; i < terms; i++) {
        result += termArray[i].coef *
            pow(x, termArray[i].exp);
    }

    return result;
}

// 顯示多項式
void Polynomial::Print() {
    if (terms == 0) {
        cout << "0";
        return;
    }

    for (int i = 0; i < terms; i++) {
        float coef = termArray[i].coef;

        if (i > 0) {
            if (coef >= 0)
                cout << " + ";
            else
                cout << " - ";
        }
        else if (coef < 0) {
            cout << "-";
        }

        cout << fabs(coef);

        if (termArray[i].exp != 0) {
            cout << "x";

            if (termArray[i].exp != 1)
                cout << "^" << termArray[i].exp;
        }
    }
}

// 輸入多項式
void InputPolynomial(Polynomial& p) {
    int n, exp;
    float coef;

    p = Polynomial();

    cout << "請輸入多項式項數：";
    cin >> n;

    cout << "請輸入係數和指數：\n";

    for (int i = 0; i < n; i++) {
        cin >> coef >> exp;
        p.newTerm(coef, exp);
    }
}

int main() {
    Polynomial A, B;

    cout << "輸入多項式 A\n";
    InputPolynomial(A);

    cout << "輸入多項式 B\n";
    InputPolynomial(B);

    int choice;
    float x;

    do {
        cout << "\n======= Polynomial 選單 =======\n";
        cout << "1. 顯示 A、B\n";
        cout << "2. A + B\n";
        cout << "3. A * B\n";
        cout << "4. 計算 A(x)\n";
        cout << "5. 計算 B(x)\n";
        cout << "6. 重新輸入 A\n";
        cout << "7. 重新輸入 B\n";
        cout << "0. 結束程式\n";
        cout << "\n選擇：";

        cin >> choice;

        switch (choice) {
        case 1:
            cout << "A = ";
            A.Print();

            cout << "\nB = ";
            B.Print();
            cout << endl;
            break;

        case 2: {
            Polynomial C = A.Add(B);

            cout << "A + B = ";
            C.Print();
            cout << endl;
            break;
        }

        case 3: {
            Polynomial C = A.Mult(B);

            cout << "A * B = ";
            C.Print();
            cout << endl;
            break;
        }

        case 4:
            cout << "請輸入 X：";
            cin >> x;

            cout << "A(" << x << ") = "
                << A.Eval(x) << endl;
            break;

        case 5:
            cout << "請輸入 X：";
            cin >> x;

            cout << "B(" << x << ") = "
                << B.Eval(x) << endl;
            break;

        case 6:
            cout << "重新輸入多項式 A\n";
            InputPolynomial(A);
            break;

        case 7:
            cout << "重新輸入多項式 B\n";
            InputPolynomial(B);
            break;

        case 0:
            cout << "程式結束！\n";
            break;

        default:
            cout << "選擇錯誤，請重新輸入！\n";
        }

    } while (choice != 0);

    return 0;
}
```

## 效能分析
遞迴版本
1. 時間複雜度：程式的時間複雜度為 $O(2^n)$。
2. 空間複雜度：空間複雜度為 $O(A(n))$。

## 測試與驗證

### 測試案例

| 測試案例 | 輸入集合 $S$ | 預期子集個數 $(2^n)$ | 實際輸出個數 |
|----------|--------------|----------|----------|
| 測試一   | $abc$      | 8       | 2       |
| 測試二   | $a$      | 8       |2      |


### 編譯與執行指令

```shell
$ g++ -std=c++17 -o problem2 problem2.cpp
$ ./problem2
Powerset(S) 結果為:
{ }
{ c }
{ b }
{ b c }
{ a }
{ a c }
{ a b }
{ a b c }
```

### 結論

1.程式正確性驗證：程式能準確列舉出包含空集合 $\{ \}$ 在內的所有 $2^n$ 個可能子集，結果完全符合數學上冪集的定義與題目要求。
2. 時間與空間效能：由於大小為 $n$ 的集合其子集總數恆為 $2^n$ 個，時間複雜度受限於問題本身的輸出規模為 $O(2^n)$。在實作上透過遞迴回溯將空間複雜度控制在 $O(n)$，達成了空間利用的最佳化。
## 申論及開發報告
選擇遞迴實作的原因與設計思考在本程式中，使用遞迴回溯法（Recursive Backtracking）來求解集合 $S$ 的冪集（Powerset），主要考量與開發細節如下：

二元樹決策模型（Binary Decision Tree）求解冪集的本質是針對集合中的每一個元素做出「二元選擇」——包含或不包含。
遞迴寫法能非常自然地繪製出二元決策樹：
左分支：不選擇當前元素 $S[index]$，直接進入下一層遞迴。
右分支：選擇當前元素 $S[index]$，加入當前組合後進入下一層遞迴。
當遞迴深度達到集合大小 $n$ 時（到達葉子節點），即代表完成一個子集的建立並進行輸出。

記憶體與字串操作的優化在限制標頭檔使用環境下，程式採用 std::string 傳遞與維護當前狀態。
藉由 C++ 的值傳遞或字串連接技巧，能在遞迴呼叫的過程中自動完成狀態的建立與回溯，
不需要額外寫手動的狀態復原邏輯，使程式碼極度簡潔且不容易出錯。

演算法空間開銷控制相較於非遞迴法在元素過多時可能需要考慮型態位元數限制，遞迴回溯法只受限於系統呼叫堆疊深度。
其呼叫堆疊深度最大僅為 $n$，空間複雜度保持為極佳的 $O(n)$。
