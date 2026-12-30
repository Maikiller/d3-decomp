extern void sub_140195d30(void *, int);
extern char *sub_1401ba3b0(void);
extern void sub_1401ba4e0(void *, __int64, void *);
void sub_1403644e0(char *p) {
    char *field = p+0x68;
    sub_140195d30(field, 1);
    char *src = sub_1401ba3b0();
    if (field != src) sub_1401ba4e0(field, *(__int64 *)src, src+8);
}
