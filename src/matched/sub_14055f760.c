int sub_14019cd20(void *);
void *sub_140197f00(void *);
void sub_14055f7f0(void);
void sub_14050af80(void *, void (*)(void), int, int, void *, void *);
void sub_14055f760(void *p)
{
    if (sub_14019cd20(p)) {
        void *obj = sub_140197f00(p);
        void *nil = 0;
        sub_14050af80(obj, sub_14055f7f0, 0, 0, nil, nil);
    }
}
