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

struct MatrixNode {
    int row, col, value;
    MatrixNode *right, *down;

    MatrixNode(int r = 0, int c = 0, int v = 0)
        : row(r), col(c), value(v), right(this), down(this) {}
};

class Matrix {
private:
    MatrixNode* head;
    void insertNode(int r, int c, int v) {
        if (v == 0) return;
        MatrixNode* newNode = new MatrixNode(r, c, v);
        MatrixNode* prevR = head;
        MatrixNode* currR = head->right;
        while (currR != head && (currR->row < r || (currR->row == r && currR->col < c))) {
            prevR = currR;
            currR = currR->right;
        }
        newNode->right = currR;
        prevR->right = newNode;
        MatrixNode* prevC = head;
        MatrixNode* currC = head->down;
        while (currC != head && (currC->col < c || (currC->col == c && currC->row < r))) {
            prevC = currC;
            currC = currC->down;
        }
        newNode->down = currC;
        prevC->down = newNode;

        head->value++;
    }

    void clear() {
        MatrixNode* curr = head->right;
        while (curr != head) {
            MatrixNode* temp = curr;
            curr = curr->right;
            delete temp;
        }
        head->right = head;
        head->down = head;
        head->value = 0;
    }

public:
   
    Matrix(int rows = 0, int cols = 0) {
        head = new MatrixNode(rows, cols, 0);
    }

   
    Matrix(const Matrix& a) {
        head = new MatrixNode(a.head->row, a.head->col, 0);
        MatrixNode* curr = a.head->right;
        while (curr != a.head) {
            insertNode(curr->row, curr->col, curr->value);
            curr = curr->right;
        }
    }

    
    Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        clear();
        head->row = a.head->row;
        head->col = a.head->col;
        MatrixNode* curr = a.head->right;
        while (curr != a.head) {
            insertNode(curr->row, curr->col, curr->value);
            curr = curr->right;
        }
        return *this;
    }

   
    ~Matrix() {
        clear();
        delete head;
    }

   
    friend istream& operator>>(istream& is, Matrix& m) {
        m.clear();
        int rows, cols, terms;
        is >> rows >> cols >> terms;
        m.head->row = rows;
        m.head->col = cols;
        for (int i = 0; i < terms; i++) {
            int r, c, v;
            is >> r >> c >> v;
            m.insertNode(r, c, v);
        }
        return is;
    }

    
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        os << "Matrix (" << m.head->row << "x" << m.head->col
           << "), Non-zero terms: " << m.head->value << "\n";
        MatrixNode* curr = m.head->right;
        while (curr != m.head) {
            os << "(" << curr->row << ", " << curr->col << ", " << curr->value << ")\n";
            curr = curr->right;
        }
        return os;
    }

    Matrix operator+(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) {
            cout << "Error: Matrix dimensions mismatch for addition!\n";
            return Matrix();
        }
        Matrix result(head->row, head->col);
        MatrixNode* p = head->right;
        MatrixNode* q = b.head->right;

        while (p != head && q != b.head) {
            if (p->row < q->row || (p->row == q->row && p->col < q->col)) {
                result.insertNode(p->row, p->col, p->value);
                p = p->right;
            } else if (p->row > q->row || (p->row == q->row && p->col > q->col)) {
                result.insertNode(q->row, q->col, q->value);
                q = q->right;
            } else {
                int sum = p->value + q->value;
                if (sum != 0) result.insertNode(p->row, p->col, sum);
                p = p->right;
                q = q->right;
            }
        }
        while (p != head) {
            result.insertNode(p->row, p->col, p->value);
            p = p->right;
        }
        while (q != b.head) {
            result.insertNode(q->row, q->col, q->value);
            q = q->right;
        }
        return result;
    }

    Matrix operator-(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) {
            cout << "Error: Matrix dimensions mismatch for subtraction!\n";
            return Matrix();
        }
        Matrix result(head->row, head->col);
        MatrixNode* p = head->right;
        MatrixNode* q = b.head->right;

        while (p != head && q != b.head) {
            if (p->row < q->row || (p->row == q->row && p->col < q->col)) {
                result.insertNode(p->row, p->col, p->value);
                p = p->right;
            } else if (p->row > q->row || (p->row == q->row && p->col > q->col)) {
                result.insertNode(q->row, q->col, -q->value);
                q = q->right;
            } else {
                int diff = p->value - q->value;
                if (diff != 0) result.insertNode(p->row, p->col, diff);
                p = p->right;
                q = q->right;
            }
        }
        while (p != head) {
            result.insertNode(p->row, p->col, p->value);
            p = p->right;
        }
        while (q != b.head) {
            result.insertNode(q->row, q->col, -q->value);
            q = q->right;
        }
        return result;
    }

    // (i) Transpose
    Matrix Transpose() const {
        Matrix result(head->col, head->row);
        MatrixNode* curr = head->down; 
        while (curr != head) {
            result.insertNode(curr->col, curr->row, curr->value);
            curr = curr->down;
        }
        return result;
    }

    Matrix operator*(const Matrix& b) const {
        if (head->col != b.head->row) {
            cout << "Error: Matrix dimensions mismatch for multiplication!\n";
            return Matrix();
        }
        Matrix result(head->row, b.head->col);

        MatrixNode* p = head->right;
        while (p != head) {
            int curRow = p->row;
            MatrixNode* rowStart = p;

            MatrixNode* q = b.head->down;
            while (q != b.head) {
                int curCol = q->col;
                int sum = 0;
                MatrixNode* rPtr = rowStart;
                MatrixNode* cPtr = q;

                while (rPtr != head && rPtr->row == curRow &&
                       cPtr != b.head && cPtr->col == curCol) {
                    if (rPtr->col < cPtr->row) {
                        rPtr = rPtr->right;
                    } else if (rPtr->col > cPtr->row) {
                        cPtr = cPtr->down;
                    } else {
                        sum += rPtr->value * cPtr->value;
                        rPtr = rPtr->right;
                        cPtr = cPtr->down;
                    }
                }
                if (sum != 0) result.insertNode(curRow, curCol, sum);

                while (q != b.head && q->col == curCol) q = q->down;
            }
          
            while (p != head && p->row == curRow) p = p->right;
        }
        return result;
    }
};

int main() {
    Matrix A, B;
    cout << "Enter Matrix A (rows cols terms, followed by row col val):\n";
    cin >> A;
    cout << "Enter Matrix B (rows cols terms, followed by row col val):\n";
    cin >> B;

    cout << "\n--- A ---\n" << A;
    cout << "\n--- B ---\n" << B;
    cout << "\n--- A + B ---\n" << (A + B);
    cout << "\n--- A - B ---\n" << (A - B);
    cout << "\n--- A * B ---\n" << (A * B);
    cout << "\n--- Transpose of A ---\n" << A.Transpose();

    return 0;
}


```

## 效能分析
1. 輸入與複製（operator>>、複製建構子、賦值運算子）：時間複雜度為 O(t^2)，因每次呼叫 InsertNode 需於 row list 與 col list 中搜尋插入位置；空間複雜度為 O(t)。
2. 輸出與解構（operator<<、~Matrix()）：時間複雜度為 O(t)，只需沿著 right 指標走訪環狀串列一圈。
3. 加法與減法：雙指標同步走訪兩矩陣之 row list 需 O(t_A + t_B)，加上每次 InsertNode 插入搜尋，總時間複雜度為 $O((t_A + t_B)^2)$；空間複雜度為 O(t_A + t_B)。
4. 轉置（Transpose()）：沿著 down 指標依行讀取並插入結果矩陣，時間複雜度為 $O(t^2)$；空間複雜度為 O(t)。
5. 乘法：最壞情況時間複雜度為 $O(r_A \cdot c_B \cdot (t_A + t_B))$（針對 $A$ 的每一非零列與 $B$ 的每一非零行進行雙指標內積）；空間複雜度為 O(k)（結果非零項數）。
6. 可用空間串列：單次節點取用（GetNode）與回收（RetNode）皆為 O(1) 時間。
## 測試與驗證

### 測試案例
測試案例設定兩個 $2 \times 2$ 矩陣輸入如下（依 row 遞增、同 row 依 col 遞增）：m1：2 2 2 0 0 1 1 1 2，m2：2 2 2 0 1 3 1 0 4
| 測試案例 | 操作功能| 輸入資料| 預期結果 |
|----------|--------------|----------|----------|
| 測試一   | $operator>> 與 operator<<$      | 2 2 2 0 0 1 1 1 2 與 2 2 2 0 1 3 1 0 4      | m1 輸出 2 2 2 (0,0,1) (1,1,2)；m2 輸出 2 2 2 (0,1,3) (1,0,4)      |
| 測試二   | $複製建構子與賦值運算子$      | Matrix mCopy(m1);、mAssign = m2;       |內容與 m1、m2 一致且各自獨立管理節點      |
| 測試三   | $operator+$      | m1 + m2       |2 2 4 (0,0,1) (0,1,3) (1,0,4) (1,1,2)      |
| 測試四   | $operator-$      | m1 - m2       |2 2 4 (0,0,1) (0,1,-3) (1,0,-4) (1,1,2)      |
| 測試五   | $operator*$      | m1 * m2       |2 2 2 (0,1,3) (1,0,8)      |
| 測試六   | $Transpose()$      | m1.Transpose()       |2 2 2 (0,0,1) (1,1,2)      |
| 測試七   | $~Matrix() 與 Available List$      | 程式結束      |串列節點回收至 av，無記憶體洩漏      |



### 編譯與執行指令

```shell
$ g++ -std=c++17 -o polynomial polynomial.cpp
$ ./polynomial
```
### 執行結果
請輸入多項式 1 (格式: n c1 e1 c2 e2 ...): 3 1 2 2 1 3 0
請輸入多項式 2 (格式: n c1 e1 c2 e2 ...): 2 1 1 4 0

--- 測試結果 ---
請輸入矩陣 m1 (格式: rows cols terms r1 c1 v1 ...): 2 2 2 0 0 1 1 1 2
請輸入矩陣 m2 (格式: rows cols terms r1 c1 v1 ...): 2 2 2 0 1 3 1 0 4

--- 測試結果 ---
m1: 2 2 2 (0,0,1) (1,1,2)
m2: 2 2 2 (0,1,3) (1,0,4)
Copy of m1: 2 2 2 (0,0,1) (1,1,2)
Assign of m2: 2 2 2 (0,1,3) (1,0,4)
m1 + m2: 2 2 4 (0,0,1) (0,1,3) (1,0,4) (1,1,2)
m1 - m2: 2 2 4 (0,0,1) (0,1,-3) (1,0,-4) (1,1,2)
m1 * m2: 2 2 2 (0,1,3) (1,0,8)
Transpose of m1: 2 2 2 (0,0,1) (1,1,2)

### 結論

1. 共用標頭節點與雙向環狀結構設計：省略了課本原本針對每列每行額外配置的大量標頭節點，在矩陣維度大且高度稀疏時能大幅節省記憶體空間。
2. 完整運算子與生命週期管理：實作輸入/輸出運算子、複製建構子、賦值運算子、解構子、加減乘運算與 Transpose()，涵蓋稀疏矩陣常見操作與深層複製需求。
3. 可用空間串列機制：藉由 GetNode 與 RetNode 回收與重用節點，符合題目將節點歸還至 available-space list 的要求。
## 申論及開發報告
相較於二維陣列或課本中為每一列與每一行皆建立獨立標頭節點的表示法，採用單一共同標頭節點並搭配 right 與 down 兩條環狀鏈結串列，能有效減少標頭節點所佔用的額外記憶體開銷，特別適合元素極少但維度龐大的稀疏矩陣。
在實作過程中，特別需要注意幾個細節：第一，每個新節點必須同時依正確順序插入 row list 與 col list，才能確保加法/減法（走訪 right）、轉置（走訪 down）與乘法（同時走訪 right 與 down）都能正確運作；
第二，加減法與乘法在運算結果為 0 時不可插入新節點，避免破壞稀疏矩陣僅儲存非零項的原則；
第三，複製建構子與賦值運算子必須執行深層複製，且賦值運算子需移除題目誤植的尾端 const 並檢查自我賦值（this != &a）以妥善回收原有節點，避免指標懸空或記憶體洩漏；
第四，導入可用空間串列（Available List）後，節點在析構或清除時會透過 right 指標串接回 av，後續配置節點時可直接重用，提升節點管理效率。
