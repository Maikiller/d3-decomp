typedef __int64 i64; struct S { char p[0xc98]; i64 h; char q[0x12b0 - 0xca0]; int f; };
int sub_1401ea3f0(struct S *, i64 *);
int sub_140229670(struct S *s, i64 *p) { if (s->f == 0 && *p == s->h) return 1; return sub_1401ea3f0(s, p); }
