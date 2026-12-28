extern int sub_14019cd20(void *);
extern void *sub_140197d90(void *);
extern void *sub_1401e64d0(void *);
extern int sub_1402db2a0(void *);
extern void sub_14020c670(int, int);

void sub_14020c620(void *p)
{
    if (!sub_14019cd20(p)) return;
    void *item = sub_1401e64d0(sub_140197d90(p));
    if (!item) return;
    int id = sub_1402db2a0(item);
    if (id != -1) sub_14020c670(id, 1);
}
