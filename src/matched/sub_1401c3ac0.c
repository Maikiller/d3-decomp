extern char *state;
#define scene (*(char **)(state + 0xb28))
void sub_1401923b0(void *);
void sub_1401c3ac0(void)
{
    char *p = scene + 0x140;
    for (size_t n = 128;
    n;
    --n) { sub_1401923b0(p);
    p += 0x140;
    }
}
