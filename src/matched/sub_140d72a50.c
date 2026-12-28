typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { void *a; void *b; int c; int d; } S;
void sub_140d72a50(S *s, void *a, void *b, int c)
{
    s->a = a;
    s->b = b;
    s->c = c;
    s->d = 0;
}
