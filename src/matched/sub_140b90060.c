struct Owner { virtual void reset(); virtual void release(); };
extern "C" void *sub_140b79000(char *, Owner *);
extern "C" void sub_140b77ce0(char *);
extern "C" void sub_140b90a50(Owner *, char *, unsigned char);
extern "C" void sub_140b79180(void *, Owner *);
extern "C" bool sub_140b77d70(char *);
struct Guard {
    Owner *owner;
    void *token;
    __forceinline Guard(Owner *p, void *t) : owner(p), token(t) { if (p) sub_140b77ce0((char *)p + 0x8); }
    Guard(const Guard &); Guard(Guard &&);
    __forceinline ~Guard() {
        sub_140b79180(token, owner);
        if (owner && sub_140b77d70((char *)owner + 0x8)) owner->release();
    }
};
__forceinline Guard Acquire(Owner *p) { Guard g(p, sub_140b79000((char *)p + 0x38, p)); return g; }
__forceinline Guard Lock(Owner *p) { Guard g = Acquire(p); return g; }
__forceinline Guard Lock2(Owner *p) { Guard g = Lock(p); return g; }
void sub_140b90060(char *p, unsigned char flag) {
    Guard guard = Lock2(*(Owner **)(p + 0x10));
    sub_140b90a50(guard.owner, p, flag);
}
