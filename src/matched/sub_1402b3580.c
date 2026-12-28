extern int sub_1402b3450(void *);
extern int sub_1402b3380(int);
extern void sub_1401959b0(void);

void sub_1402b3580(char *obj)
{
    if (sub_1402b3450(obj) && sub_1402b3380(*(int *)(obj + 0x138)))
        sub_1401959b0();
}
