typedef struct { void *a,*b; } S;
extern void sub_140e43940(void*,S*);
void sub_140e43b90(void *a, void *b){ S s; s.a=a; s.b=b; sub_140e43940(a,&s); }
