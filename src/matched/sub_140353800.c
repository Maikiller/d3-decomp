// sub_140353800 (32 bytes) flags: /O2 /TP /GS-
extern void *get(char *); extern char name[];
void sub_140353800(void) { void *p = get(name); (*(void (***)(void *, int))p)[9](p, 0); }
