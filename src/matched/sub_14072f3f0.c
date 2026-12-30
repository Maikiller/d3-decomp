extern char *sub_14072f840(void *);
extern int sub_14072e230(int);
extern int sub_140745090(char *, int);
int sub_14072f3f0(void *p) {
    char *v = sub_14072f840(p);
    char *s = **(char ***)(v + 0x8);
    if (!*s) return -1;
    return sub_140745090(s, sub_14072e230(*(int *)(v + 0x4)));
}
