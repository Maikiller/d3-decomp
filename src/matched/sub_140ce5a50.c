struct Source { virtual void a()=0; virtual void b()=0; virtual int read(unsigned *)=0; };
int sub_140ce5a50(char * p, __int64 *out, char * context) {
    unsigned value;
    if (!(*(Source **)(context + 0x190))->read(&value)) {
        *out = value;
        return 0;
    }
    return 1;
}
