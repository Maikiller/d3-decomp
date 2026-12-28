struct S { void *p; int n; unsigned char flags; void *x; int magic; };
__declspec(dllimport) void __stdcall imp_172f30(void *);
extern void sub_1401756f0(void *, void *);
extern void sub_140171830(int, const char *, int, int);
extern __declspec(noreturn) void sub_140176250(int);
extern const char s_172f30[];
void sub_140172f30(struct S *s)
{
    if (s->magic != 0x600df00d) {
        sub_140171830(0, s_172f30, 0xb5, 1);
        sub_140176250(1);
    }
    if (s->flags & 1) {
        if (s->flags & 2) imp_172f30(s->p);
        else { sub_1401756f0(s->p, s->x); s->p = 0; }
    }
    s->p = 0;
    s->n = 0;
    s->flags = 0;
    s->magic = 0xfeedface;
    s->x = 0;
    s->p = 0;
}
