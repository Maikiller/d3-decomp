typedef void *(*F)(void *);
void *sub_140387c20(void *a, char *b) { void **o = *(void ***)(b + 0x10); return ((F *)*o)[0x60 / 8](o); }
