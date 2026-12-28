extern char *sub_14073f600(void *);
extern int sub_140740150(char *);
extern char *sub_14073f600(char *);
char *sub_14073f610(void *p)
{
    for (char *node = sub_14073f600(p); node; node = sub_14073f600(node)) {
        if (*(int *)(node + 4) != -1 && sub_140740150(node))
            return node;
    }
    return 0;
}
