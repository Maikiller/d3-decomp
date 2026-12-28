typedef struct { void *a[6]; void *s; char b[8]; } P;
void F1(char *buf, void *s, void *b);
void F2(char *buf, int n);
void sub_1401923b0(P **o)
{
    char buf[0x210];
    if (*o) {
        F1(buf, (*o)->s, (*o)->b);
        F2(buf, 1);
        *o = 0;
    }
}
