struct IU { virtual long QI(const void*, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
typedef long (*F18)(void*, int, void**);
typedef long (*SC)(void*, unsigned, unsigned, void*);
void blit(void*, void*, int);
void f(char* self, void* tex, int* hot, int level)
{
    if (*(void**)(self + 0x1228) == tex && *(int*)(self + 0x1230) == level && !*(int*)(self + 0x1244)) return;
    *(void**)(self + 0x1228) = tex;
    *(int*)(self + 0x1230) = level;
    *(int*)(self + 0x1244) = 0;
    IU* s;
    if ((*(F18*)(*(char**)tex + 0x90))(tex, 0, (void**)&s)) return;
    blit(*(void**)(self + 0x4f8), s, level);
    *(__int64*)(self + 0x1234) = *(__int64*)hot;
    void* d = *(void**)(self + 0x4c8);
    if ((*(SC*)(*(char**)d + 0x50))(d, hot[0], hot[1], *(void**)(self + 0x4f8)) >= 0) {
        if (s) s->Release();
    }
}
