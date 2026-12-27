# 41443108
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
