extern void sub_140bdbc40(char *, char *);
char *sub_140bdc280(char *p, char *src) {
    sub_140bdbc40(p, src);
    void *value = *(void * *)(src + 0x50);
    *(void * *)(src + 0x50) = 0;
    *(void * *)(p + 0x50) = value;
    return p;
}
