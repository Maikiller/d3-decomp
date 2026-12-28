typedef struct { int pad[8]; int n; char *p; } B;
extern void sub_140113190(void *a, void *b);

void sub_140888c70(void *a, B *b)
{
    int i;
    sub_140113190(a, b);
    for (i = 0; i < b->n; i++)
        *(__int64 *)((__int64)i * 0x198 + (__int64)b->p + 0x190) = 0;
}
