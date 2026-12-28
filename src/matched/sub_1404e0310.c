typedef struct __declspec(align(16)) { float x, y, z, w; } Q;
typedef struct { char p[0x40]; void *obj; } S;
extern void *g_141205b88;
char sub_140e3f560(void *, void *);
int sub_140e4e160(void *);
void sub_140e4e7f0(void *, Q, int);
void sub_140e4e560(void *, Q, int);
void sub_1404e0310(S *s, const Q *v)
{
    if (!sub_140e3f560(s->obj, g_141205b88)) {
        switch (sub_140e4e160(s->obj)) {
        case 5: sub_140e4e7f0(s->obj, *v, 0); break;
        case 4: sub_140e4e560(s->obj, *v, 0); break;
        }
    }
}
