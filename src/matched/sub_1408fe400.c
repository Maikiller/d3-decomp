unsigned char sub_1408fe400(char *p, void **out){ if (p && *(int*)(p+0x20) == 2) { *out = *(void**)(p+0x18); return 1; } return 0; }
