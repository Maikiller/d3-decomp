typedef struct { int type; void *value; } Result;
extern void sub_140aed2e0(void *,Result *,void *,void *);
void *sub_140aed830(char *p, void *arg) {
    Result result;
    sub_140aed2e0(*(void **)(p + 0x20), &result, p, arg);
    return result.type == 1 ? result.value : 0;
}
