char *sub_14036fb10(void);
void sub_14051ecf0(void *);

void sub_140435890(int id)
{
    if (!id || id == 0x493f0) {
        char *p = *(char **)(sub_14036fb10() + 0x20);
        sub_14051ecf0(*(void **)(p + 0x8));
    }
}
