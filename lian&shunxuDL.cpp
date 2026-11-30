#include <iostream>
using namespace std;

typedef int DT;
#define MAX 100

struct SqQueue {
    int f, r, m;
    DT* data;
};

void InitSq(SqQueue& Q, int size = MAX) {
    Q.m = size;
    Q.f = 0;
    Q.r = 0;
    Q.data = new DT[Q.m];
}

bool EmptySq(SqQueue& Q) {
    return Q.f == Q.r;
}

bool FullSq(SqQueue& Q) {
    return (Q.r + 1) % Q.m == Q.f;
}

bool EnSq(SqQueue& Q, DT x) {
    if (FullSq(Q)) return false;
    Q.data[Q.r] = x;
    Q.r = (Q.r + 1) % Q.m;
    return true;
}

bool DeSq(SqQueue& Q, DT& x) {
    if (EmptySq(Q)) return false;
    x = Q.data[Q.f];
    Q.f = (Q.f + 1) % Q.m;
    return true;
}

bool GetSq(SqQueue& Q, DT& x) {
    if (EmptySq(Q)) return false;
    x = Q.data[Q.f];
    return true;
}
typedef int DT;

struct N {
    DT d;
    N* n;
};

struct Lq {
    N* f;
    N* r;
};

void InitLq(Lq& Q) {
    N* h = new N;
    h->n = nullptr;
    Q.f = h;
    Q.r = h;
}

bool EmptyLq(Lq& Q) {
    return Q.f == Q.r;
}

void EnLq(Lq& Q, DT x) {
    N* p = new N;
    p->d = x;
    p->n = nullptr;
    Q.r->n = p;
    Q.r = p;
}

bool DeLq(Lq& Q, DT& x) {
    if (EmptyLq(Q)) return false;
    N* p = Q.f->n;
    x = p->d;
    Q.f->n = p->n;
    if (Q.r == p) {
        Q.r = Q.f;
    }
    delete p;
    return true;
}

bool GetLq(Lq& Q, DT& x) {
    if (EmptyLq(Q)) return false;
    x = Q.f->n->d;
    return true;
}
int main() {
    SqQueue S;
    InitSq(S, 5);
    EnSq(S, 10); EnSq(S, 20); EnSq(S, 30);

    DT x;
    GetSq(S, x);
    cout << "Sq头: " << x << endl;
    DeSq(S, x);
    cout << "Sq出: " << x << endl;
    GetSq(S, x);
    cout << "Sq新头: " << x << endl;

    Lq L;
    InitLq(L);
    EnLq(L, 100); EnLq(L, 200); EnLq(L, 300);

    GetLq(L, x);
    cout << "Lq头: " << x << endl;
    DeLq(L, x);
    cout << "Lq出: " << x << endl;
    GetLq(L, x);
    cout << "Lq新头: " << x << endl;

    return 0;
}