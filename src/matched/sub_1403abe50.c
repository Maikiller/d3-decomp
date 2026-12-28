int a(void*, int); void b(void*); void c(void*);
void sub_1403abe50(char *p, int v, int flag) {
    if (!flag) { *(int*)(p + 0x16c) = v; if (a(p, v) >= 0) return; }
    if (v != *(int*)(p + 0x170)) { b(p); *(int*)(p + 0x170) = v; c(p); }
}
