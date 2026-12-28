extern void **sub_14166ef20;
extern void sub_1402a92d0(void *, void *);
extern void sub_1402d1040(void);

void sub_1402d0490(void *arg)
{
    if (sub_14166ef20 && *sub_14166ef20) {
        sub_1402a92d0(*sub_14166ef20, arg);
        sub_1402d1040();
    }
}
