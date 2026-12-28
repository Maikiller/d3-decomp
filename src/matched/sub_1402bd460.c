extern "C" void sub_14020b7b0(void *);
struct I { ~I() { sub_14020b7b0(this); } char d[0x20]; };
struct J { I i; ~J() {} };
struct sub_14049e7c0 { J j; sub_14049e7c0(); ~sub_14049e7c0() {} };
extern "C" char g_14103fc60;
extern "C" void sub_140520690(void *, int, sub_14049e7c0 *, int);
extern "C" int sub_14019cd20(void *);
struct W { virtual void v00(); };
extern "C" W *sub_140197c40(void *);
void sub_1402bd460(void *self, int code) {
    if (code) {
        sub_140520690(&g_14103fc60, code, &sub_14049e7c0(), 0);
        if (sub_14019cd20(self)) {
            W *w = sub_140197c40(self);
            (*(void (**)(W *, int))(*(char **)w + 0x128))(w, 1);
        }
    }
}
