/* flags: /O2 /GS- */
typedef struct { __int64 a; } R; extern void g(R*, void*, void*, void*);
void sub_140a9d120(char *p, void *x){ R r; g(&r, p+8, p+520, x); }
