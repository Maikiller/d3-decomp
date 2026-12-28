typedef struct { char pad[0x18]; int on; char pad2[0x44]; int bit; } S;
void sub_140187bd0(void *self, const S *s, int *d)
{
    if (s->on)
        *d |= 1 << s->bit;
    else
        *d &= ~(1 << s->bit);
}
