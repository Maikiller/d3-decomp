extern int sub_1402b3450(void *);
extern int *sub_14010e1b0(void *);
extern unsigned char sub_1406e9e30(void *);
extern void sub_1401959b0(void);

void sub_1402b35c0(void *obj, int id)
{
    if (sub_1402b3450(obj)) {
        int *item = sub_14010e1b0(obj);
        if (!sub_1406e9e30(item) && id == 1 && item[78] == id)
            sub_1401959b0();
    }
}
