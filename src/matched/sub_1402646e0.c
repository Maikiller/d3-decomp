extern void sub_140265b90(void *, char *, int, void *, void *);

void sub_1402646e0(char *self, int index, void *src, void *out)
{
    sub_140265b90(*(void **)self, self + 8, index, src, out);
}
