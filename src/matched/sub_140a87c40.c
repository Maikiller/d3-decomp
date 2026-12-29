struct Obj { char d[0x20]; Obj(const Obj &); ~Obj() noexcept(false); };
extern char g_14140eed0[];
extern Obj sub_140a87c80(void *, void *);
Obj sub_140a87c40(void *a)
{
    return sub_140a87c80(a, g_14140eed0);
}
