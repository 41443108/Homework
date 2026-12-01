#41443108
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
