typedef struct { void *a,*b; } S;
extern void sub_140e43da0(void*,S*);
void sub_140e442f0(void *a, void *b){ S s; s.a=a; s.b=b; sub_140e43da0(a,&s); }
