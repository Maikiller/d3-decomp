typedef struct { float x, y; } Point;
typedef struct { float a, b, x, y; } Rect;
typedef void (*GetPoint)(void *, Point *);
extern void *sub_1403a1270(void);
extern void sub_140eac200(void *, const Rect *, void *);

void sub_1401e2500(void *p, void *arg) {
    void *context = sub_1403a1270();
    void *obj = *(void * *)((char *)context + 0x20);
    Point pt;
    (*(GetPoint *)(*(char **)obj + 0x20))(obj, &pt);
    Rect rect = {0, 0, pt.x, pt.y};
    sub_140eac200(p, &rect, arg);
}
