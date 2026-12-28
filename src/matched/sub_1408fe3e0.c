unsigned char sub_1408fe3e0(char *p, void **out){ if (p) { unsigned char b = (*(unsigned*)(p+0x10) >> 1) & 1; if (b) { *out = *(void**)(p+0x18); return 1; } } return 0; }
