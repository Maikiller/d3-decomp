typedef void *(*Handler)(void *);
extern void *sub_140d6d380(void *, const char *);

void *sub_140d88830(char **p)
{
    char *face = *p;
    Handler *handler = *(Handler **)(face + 0x2f8);
    void **library = *(void ***)(face + 0x90);
    void *module = sub_140d6d380(library[1], "pshinter");
    if (module && handler && *handler)
        return (*handler)(module);
    return 0;
}
