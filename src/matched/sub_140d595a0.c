extern void sub_140c98b40(void *,int,int,int);
int sub_140d595a0(char *p, char *q) {
    *(char **)(p + 0x218) = q;
    char *v = *(char **)(q + 0x28);
    *(char **)(p + 0x220) = v;
    sub_140c98b40(p, 0, *(int *)(v + 0x68), 0);
    return 0;
}
