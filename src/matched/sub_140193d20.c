typedef struct { void *p; int a; unsigned char f; char pad[3]; void *h; unsigned magic; } S;
__declspec(dllimport) void __stdcall imp_free(void *);
extern void sub_1401756f0(void *, void *);
extern void sub_140171830(int, const char *, int, int);
__declspec(noreturn) extern void sub_140176250(int);
extern const char g_140fc6ead[];
void sub_140193d20(S *s)
{
    if (s->magic != 0x600df00d) {
        sub_140171830(0, g_140fc6ead, 0xb5, 1);
        sub_140176250(1);
    }
    if (s->f & 1) {
        void *p = s->p;
        if (s->f & 2) imp_free(p);
        else sub_1401756f0(p, s->h);
    }
    s->magic = 0xfeedface;
    s->p = 0;
    s->a = 0;
    s->f = 0;
}
