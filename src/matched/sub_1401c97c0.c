typedef struct { void *a, *b; } T;
void sub_1401c9790(T *); void sub_1401e2560(T *, void *);
void sub_1401c97c0(void *p) { T t; sub_1401c9790(&t); sub_1401e2560(&t, p); }
