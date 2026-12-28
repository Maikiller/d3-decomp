unsigned char sub_1408fe680(char *p, void **out){ if (p) { unsigned char b = (*(unsigned*)(p+0x10) >> 7) & 1; if (b) { *out = *(void**)(p+0x48); return 1; } } return 0; }
