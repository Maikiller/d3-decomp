typedef unsigned __int64 u64;
struct Alloc;
extern "C" void sub_140c158d0(void *);
extern "C" void sub_140c15900(void *);
extern "C" void sub_140175be0(void *);
extern "C" void *sub_140b2fcd0(Alloc *, void *, u64, u64);
struct Lock {
    void *m;
    Lock(void *p) : m(p) { sub_140c158d0(p); }
    ~Lock() noexcept(false) { sub_140c15900(m); }
};
struct Data {
    union { struct { unsigned length; unsigned hash; } s; __int64 i64; u64 raw[1]; } n;
    union { u64 ptr; struct { unsigned short a, b, c, flags; } f; } d;
};
#define GETP(T, p) ((T *)((u64)(p) & 0x0000ffffffffffff))
#define SETP(p, x) ((p) = ((p) & 0xffff000000000000) | (u64)(x))
struct Value;
struct Member;
struct ObjectData { unsigned size; unsigned capacity; u64 members; void *Members() const { return GETP(void, members); } };
struct Value {
    Data data;
    Value() {}
    ~Value() { if (data.d.f.flags == 0xc05) sub_140175be0((void *)(data.d.ptr & 0x0000ffffffffffff)); }
    Value(const char *s, unsigned len) : data() {
        data.d.f.flags = 0x405;
        SETP(data.d.ptr, s);
        data.n.s.length = len;
    }
    explicit Value(int i) : data() {
        data.n.i64 = i;
        data.d.f.flags = 0x1f6;
    }
    void RawAssign(Value &rhs) {
        data = rhs.data;
        rhs.data.d.f.flags = 0;
    }
    __forceinline Value &AddMember(Value &name, Value &value, Alloc &allocator);
    __forceinline Value &AddMember(Value &name, int value, Alloc &allocator) {
        Value v(value);
        return AddMember(name, v, allocator);
    }
    template <unsigned N> __forceinline Value &AddMember(const char (&name)[N], int value, Alloc &allocator) {
        Value n(name, N - 1);
        return AddMember(n, value, allocator);
    }
};
struct Member { Value name, value; };
__forceinline Value &Value::AddMember(Value &name, Value &value, Alloc &allocator) {
    ObjectData &o = *(ObjectData *)this;
    if (o.size >= o.capacity) {
        unsigned n = o.capacity == 0 ? 0x10 : o.capacity + ((o.capacity + 1) >> 1);
        if (n > o.capacity) {
            u64 old = (u64)o.capacity << 5;
            void *q = o.Members();
            void *p = sub_140b2fcd0(&allocator, q, old, (u64)n << 5);
            SETP(o.members, p);
            o.capacity = n;
        }
    }
    Member *members = GETP(Member, o.members);
    members[o.size].name.RawAssign(name);
    members[o.size].value.RawAssign(value);
    ++o.size;
    return *this;
}
struct Result { char data[0x20]; Result(const Result &); ~Result(); };
struct Source { Result get(); };
struct sub_140b511e0 {
    Result f();
};
Result sub_140b511e0::f()
{
    Lock lock((char *)this + 0x660);
    Source &src = *(Source *)((char *)this + 0x628);
    Value name("type", 4);
    Value *obj = *(Value **)((char *)this + 0x650);
    Alloc &alloc = **(Alloc **)((char *)this + 0x648);
    obj->AddMember(name, 0xf, alloc);
    return src.get();
}
