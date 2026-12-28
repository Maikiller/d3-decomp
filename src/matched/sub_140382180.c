typedef long (*T)(void*);
extern long g_last;
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
const char* err_str(long);
extern const char kFmt[];
void f(char* self, int* a, int* b, int* c)
{
    void* dev = *(void**)(self + 0x4c8);
    if (dev) {
        long hr = (*(T*)(*(char**)dev + 0x18))(dev);
        if (g_last != hr) {
            g_last = hr;
            if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, err_str(hr));
        }
        if (hr == 0) { *a = 1; *b = 0; *c = 1; return; }
        if (hr == (long)0x88760869) { *a = 1; *b = 1; *c = 1; return; }
    }
    *a = 0; *b = 0; *c = 0;
}
