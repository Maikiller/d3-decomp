extern int sub_1402d5d30(void);
extern void *sub_1402d5d50(void);
extern void *sub_1401ba3b0(void);
extern void sub_1402d5ea0(void *);

void sub_1402d6cd0(void **obj)
{
    if (sub_1402d5d30() == 2 && sub_1402d5d50() == *obj)
        sub_1402d5ea0(sub_1401ba3b0());
}
