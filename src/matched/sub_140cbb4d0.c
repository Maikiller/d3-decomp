struct S{char p0[0x40]; void* h;};
extern int sub_140cbadd0(void*, void*, unsigned int, unsigned char);
int sub_140cbb4d0(struct S* s, void* b, unsigned char c){ if(!b) return 0x1f; if(!s->h) return 2; return sub_140cbadd0(s->h, b, 0xffffffff, c); }
