struct V3 { int x, y, z; V3() {} };
extern const V3 g_1416f2ac8;
struct T { char b[0x10]; };
void sub_1401fe9f0(void* p);
char sub_140658380(void* p);
char* sub_1405db520(void);
void* sub_140608970(void* p);
void* sub_140e05a90(void* a, void* b, int c);
void sub_140654220(V3* out, void* p);
struct C { V3 f(); };
V3 C::f()
{
    char* o = (char*)this;
    V3 r;
    V3* out = &r;
    char tmp[0x10];
    sub_1401fe9f0(tmp);
    if (sub_140658380(o) && *(void**)(*(char**)(o + 8) + 0x150)) {
        sub_140654220(out, sub_140e05a90(sub_140608970(*(void**)(sub_1405db520() + 0x430)), o + 0x428, 0));
        return r;
    }
    out->x = g_1416f2ac8.x;
    out->y = g_1416f2ac8.y;
    out->z = g_1416f2ac8.z;
    return r;
}
