typedef long (*GM)(void*, unsigned, void*);
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
const char* err_str(long);
void convert(void*, void*);
extern const char kFmtA[], kFmtB[];
int f(char* self, void* out)
{
    int mode[4];
    void* d = *(void**)(self + 0x4c0);
    long hr = (*(GM*)(*(char**)d + 0x40))(d, *(unsigned*)(self + 0x50), mode);
    if (hr < 0) {
        const char* s = err_str(hr);
        if (s) {
            if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmtA, s, hr);
        } else {
            if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmtB, hr);
        }
        return 0;
    }
    convert(mode, out);
    return 1;
}
