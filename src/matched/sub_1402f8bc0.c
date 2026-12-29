struct Obj { virtual int active() = 0; };
extern "C" {
char *sub_14036fb10();
void sub_1402d6840(int);
void *sub_1401ba3b0();
void sub_1402a80e0(void *);
void sub_1402f8bc0()
{
    char *obj = *(char **)(sub_14036fb10()+0x20);
    if ((*(Obj **)(obj+0x48))->active()) {
        sub_1402d6840(0);
        sub_1402a80e0(sub_1401ba3b0());
    }
}
}
