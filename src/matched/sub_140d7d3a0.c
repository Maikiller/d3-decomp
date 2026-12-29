extern int sub_140d7a570(char *);
extern int sub_140d6ca70(int, int);
void sub_140d7d3a0(char *p, unsigned index, int id) {
    int *slot = (int *)*(void * *)(p + 0x228) + index;
    *slot += sub_140d6ca70(id, sub_140d7a570(p));
}
