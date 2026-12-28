void g(char*, int);
void sub_14050d010(char *p, int v)
{
    if (*(int*)(p + 0xf5c) != v) {
        *(int*)(p + 0xf5c) = v;
        g(p, v);
    }
}
