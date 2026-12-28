char sub_1406e81e0(void* a, void* b);
void* sub_140612930(unsigned int i);
struct E { char pad[0xc]; int n; };
struct Vec { E* p; unsigned __int64 n; __forceinline E& operator[](unsigned __int64 i) { return p[i]; } };
extern "C" int sub_140618a20(char* o, void* b, void** out)
{
    Vec* v = (Vec*)(o + 0x8a8);
    for (unsigned int i = 0; i < v->n; i++) {
        E* e = v->p; e += i;
        if (e->n && sub_1406e81e0(e, b)) {
            if (out) *out = sub_140612930(i);
            return 1;
        }
    }
    return 0;
}
