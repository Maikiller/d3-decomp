int sub_1408e30e0(int id, char *p){ char *n; for (n = *(char**)(p+0x18); n; ) { char *c = *(char**)(n+0x118); n = *(char**)(n+0x170);
 while (c) { if (*(int*)c == id) return 1; c = *(char**)(c+0x10); } } return 0; }
