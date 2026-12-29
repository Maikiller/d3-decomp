extern "C" {
extern void *g_14166f068;
extern char g_14166ee98;
int sub_14019cd20(void *);
void *sub_1401983c0(void *);
void **sub_1401e64d0(void *);
char *sub_14036fb10();
void sub_140297510(void *, void *, void *);
}
struct Position { int x, y, z, w; void sub_1401fe9f0(); Position() { sub_1401fe9f0(); } };
struct Text { char data[0x20]; void sub_14017db00(); void sub_14017db80();
    Text() { sub_14017db00(); }
    ~Text() { sub_14017db80(); } };
struct Event { void *id; Position point; Text text; };

extern "C" void sub_140332f10(void *p) {
    if (g_14166f068 && sub_14019cd20(p)) {
        void *obj = sub_1401983c0(p);
        if (sub_1401e64d0(obj)) {
            void *id = *sub_1401e64d0(obj);
            Event event;
            char *data = *(char **)(*(char **)(sub_14036fb10() + 0x20) + 0x140);
            if (data) {
                event.point.x = *(int *)(data + 0xa0);
                event.point.y = *(int *)(data + 0xa4);
                event.point.z = *(int *)(data + 0xa8);
            }
            event.id = id;
            *(int *)((char *)&event.text + 0x18) = 0;
            sub_140297510(&g_14166ee98, p, &event);
        }
    }
}
