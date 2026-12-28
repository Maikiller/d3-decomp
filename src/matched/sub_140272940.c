// sub_140272940 (32 bytes) flags: /O2 /TP /GS-
extern void *get(char *); extern char name[];
void sub_140272940(void) { void *p = get(name); (*(void (***)(void *, int))p)[9](p, 0); }
