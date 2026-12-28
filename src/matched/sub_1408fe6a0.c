unsigned char sub_1408fe6a0(char *p, void **out){ if (p && *(int*)(p+0x20) == 6) { *out = *(void**)(p+0x18); return 1; } return 0; }
