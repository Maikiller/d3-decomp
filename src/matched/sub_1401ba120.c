typedef struct B { char pad[8]; unsigned int f; } B;
extern void sub_140113190(void *, B *);
extern void sub_1401ba1a0(B *);
void sub_1401ba120(void *a, B *b)
{
    sub_140113190(a, b);
    unsigned int f = *(volatile unsigned int *)&b->f;
    if (!(f & 0x20))
        sub_1401ba1a0(b);
}
