extern char sub_1415a3280;
extern int sub_14019cd20(void *);
extern int **sub_14036fb10(void);
extern void sub_1402f8b30(void *);

void sub_1402b7aa0(void)
{
    if (sub_14019cd20(&sub_1415a3280)) {
        int *obj = sub_14036fb10()[6];
        obj[143] = 1;
        sub_1402f8b30(obj);
    }
}
