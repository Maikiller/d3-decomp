typedef unsigned __int64 u64;
#include <emmintrin.h>
typedef struct N { u64 pc; struct N *l, *r; } N;
typedef struct B { N h; } B;
typedef struct T { N h; u64 size; } T;
#pragma code_seg(push, ".hlp")
static __forceinline void fix(T *t){ if (!t->size) { t->h.r = &t->h; t->h.l = &t->h; } else { u64 *p = (u64 *)t->h.pc; *p = (u64)t | (*(unsigned *)p & 1); } }
#pragma code_seg(pop)
#pragma code_seg(push, ".hlp")
static __forceinline void sw(u64 *a, u64 *b){ u64 t = *a; *a = *b; *b = t; }
#pragma code_seg(pop)
void sub_140ae04b0(T *a, T *b){ N h = a->h; a->h = b->h; b->h = h; sw(&a->size, &b->size); fix(a); fix(b); }
