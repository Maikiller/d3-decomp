char *G(void *s);
void H(void *a, void *b, void *c);
void sub_14019c840(char *self)
{
    char *p = G(self) + 0x420;
    if (p != self)
        H(p, *(void **)self, self + 8);
}
