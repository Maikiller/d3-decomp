typedef void (*Callback)(void);
void sub_1408d2ff0(void);
void sub_1408d2fe0(void);
int sub_1408d2770(void *, Callback, Callback, int);
int sub_1408d2810(void *p)
{
    return sub_1408d2770(p, sub_1408d2ff0, sub_1408d2fe0, 0) != 0;
}
