extern void sub_14017d3f0(char *, char *, char *);

char * sub_14026d980(char *self, char *src)
{
    if (self != src) {
        *(int *)self = *(int *)src;
        sub_14017d3f0(src + 4, src + 16, self + 4);
    }
    return self;
}
