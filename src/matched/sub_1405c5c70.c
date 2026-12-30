struct sub_14020be40 { char data[0x20]; ~sub_14020be40(); };
sub_14020be40 sub_14049e7c0();
struct Widget {
    virtual void f();
};
typedef void (*Activate)(void *, int);
extern "C" {
extern char g_14106b308[], g_14106b2b0[];
void sub_140520690(char *, int, const sub_14020be40 &, int);
int sub_14019cd20(void *);
void *sub_140197c40(void *);
char *sub_1401e64d0(void *);
void sub_1401ba430(void *, char *, char *);
}
void sub_1405c5c70(void *self, int id)
{
    if (id) {
        sub_140520690(g_14106b308, id, sub_14049e7c0(), 0);
        if (sub_14019cd20(self)) {
            void *w = sub_140197c40(self);
            (*(Activate **)w)[0x128 / 8](w, 1);
            char *p = sub_1401e64d0(w);
            if (p) {
                char child[0x210];
                sub_1401ba430(child, p + 0x8, g_14106b2b0);
                if (sub_14019cd20(child)) {
                    void *c = sub_140197c40(child);
                    (*(Activate **)c)[0x128 / 8](c, 1);
                }
            }
        }
    }
}
