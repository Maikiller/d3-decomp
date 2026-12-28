// sub_14056b090 (31 bytes) flags: /O2 /TP /GS- /EHsc
void fr(void*);
struct A { void* p; char g[8]; __int64 cap; char g2[0x10]; char f; };
void sub_14056b090(A* a) noexcept { if (a->f && a->cap >= 0) fr(a->p); }
