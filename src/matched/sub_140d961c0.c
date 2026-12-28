typedef void *(*Handler)(void *);
extern void *sub_140d6d380(void *, const char *);

void *sub_140d961c0(char **p)
{
    char *face = *p;
    Handler *handler = *(Handler **)(face + 0x1d8);
    void **library = *(void ***)(face + 0x90);
    void *module = sub_140d6d380(library[1], "pshinter");
    if (module && handler && *handler)
        return (*handler)(module);
    return 0;
}
