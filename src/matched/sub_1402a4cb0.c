extern int sub_14019cd20(void *);
extern void *sub_140197cc0(void *);
extern int sub_1402689f0(void *);
extern int sub_140268a00(void *);

int sub_1402a4cb0(void *obj)
{
    if (sub_14019cd20(obj)) {
        void *item = sub_140197cc0(obj);
        if (sub_1402689f0(item) != -1)
            return sub_140268a00(item);
    }
    return 1;
}
