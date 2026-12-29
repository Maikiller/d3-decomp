extern "C" char g_1415c0ef0, g_1415c1100;
extern "C" int sub_14019cd20(void *);
extern "C" void **sub_140197c40(void *);
struct sub_14020b7b0 { char d[0x20]; ~sub_14020b7b0(); };
struct Mid { sub_14020b7b0 m; };
struct sub_14049e7c0 { Mid x; sub_14049e7c0(); ~sub_14049e7c0() {} };
extern "C" void sub_140520690(const char *, int, const sub_14049e7c0 &, int);
typedef void (*F)(void *, int);
extern "C" void sub_1402bee60(int code) {
    if (sub_14019cd20(&g_1415c0ef0)) {
        void **obj = sub_140197c40(&g_1415c0ef0);
        F fn = *(F *)((char *)*obj + 0x128);
        fn(obj, 1);
    }
    if (sub_14019cd20(&g_1415c1100)) {
        void **obj = sub_140197c40(&g_1415c1100);
        F fn = *(F *)((char *)*obj + 0x128);
        fn(obj, 1);
    }
    if (code) sub_140520690("Error_Clan_Disband", code, sub_14049e7c0(), 0);
}
