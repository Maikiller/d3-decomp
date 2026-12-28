typedef struct O O;
typedef struct { char p[0x78]; unsigned (*now)(O*); } VT;
struct O { VT* vt; char p0[0x1d0]; int id; char p1[0x1e8 - 0x1dc]; unsigned next; };
typedef struct { __int64 a; int b; } Msg;
extern char* g_1416f5250;
extern int g_1413efe10, g_1413efe14;
void* sub_1401ba830(void*, int);
void sub_1404aeb90(int, Msg*, int);
void sub_1404e0ef0(O* t)
{
    int id = t->id;
    if (id != -1) {
        void* m = *(void**)(g_1416f5250 + 0xa20);
        if (m) {
            if (id == g_1413efe10) id = g_1413efe14;
            if (sub_1401ba830(m, id)) {
                unsigned n = t->vt->now(t);
                if (n >= t->next) {
                    Msg msg;
                    msg.a = 0x19;
                    msg.b = 0;
                    sub_1404aeb90(t->id, &msg, 0);
                    t->next = n + 5;
                }
            }
        }
    }
}
