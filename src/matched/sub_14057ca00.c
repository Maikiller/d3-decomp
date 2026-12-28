extern char g1[], g2[], g3[];
void *A(void*);
void B(void*);
int C(void*);
void **E(void);
void H(void*, void*);
void f(void) { B(A(g1)); if (C(g2)) H(*E(), g3); }
