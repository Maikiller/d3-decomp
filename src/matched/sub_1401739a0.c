struct Obj { char d[0x20]; Obj(const Obj &); ~Obj() noexcept(false); };
extern Obj sub_1401739e0(void *, void *, int, int);
Obj sub_1401739a0(void *a, void *b, int n)
{
    return sub_1401739e0(a, b, 0, n);
}
