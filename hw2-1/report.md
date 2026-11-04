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
1. 時間複雜度：程式的時間複雜度為 $O(m+n)$。
2. 空間複雜度：空間複雜度為 $O(m+n)$。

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
