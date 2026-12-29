extern "C" int sub_14019cd20(void *);
extern "C" void *sub_140197d90(void *);
extern "C" char *sub_1401e64d0(void *);
extern "C" char *sub_14036fb10();
extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);

struct Handle {
    char *item;
    ~Handle() {
        if (item) {
            if (!sub_140120230(item + 0x10)) {
                char *target = item;
                (*(void (**)(void *))(target + 8))(target + 0x18);
                sub_140175470(target);
            }
            item = 0;
        }
    }
};

void sub_14028f730(void *self) {
    if (sub_14019cd20(self)) {
        char *p = sub_1401e64d0(sub_140197d90(self));
        char *ctx = *(char **)(sub_14036fb10() + 0x20);
        char *api = *(char **)(ctx + 0x10);
        typedef void (*Get)(void *, void *, Handle *);
        Get get = *(Get *)(*(char **)api + 0x1e0);
        Handle result = {0};
        get(api, *(void **)(p + 0x168), &result);
    }
}
