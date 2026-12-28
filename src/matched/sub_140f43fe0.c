typedef struct { int pos, bit; int p8, pc; char *ptr; int size; } S;
void sub_140f43fe0(S *s, int n)
{
    n += s->bit;
    if (s->pos > s->size - ((n + 7) >> 3)) {
        s->ptr = 0;
        s->pos = s->size;
        s->bit = 1;
    } else {
        s->pos += n / 8;
        s->ptr += n / 8;
        s->bit = n & 7;
    }
}
