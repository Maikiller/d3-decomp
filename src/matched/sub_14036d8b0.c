// sub_14036d8b0 (32 bytes) flags: /O2 /TP /GS-
extern void *get(char *); extern char name[];
void sub_14036d8b0(void) { void *p = get(name); (*(void (***)(void *, int))p)[9](p, 0); }
