struct Object { virtual void release() = 0; virtual void retain() = 0; };
struct Ref { Object *value;
    Ref(Object *p) : value(p) { if (value) value->retain(); }
    ~Ref(); };
struct sub_140aba240 {
    void *header[4];
    Object *obj;
    Ref get();
};
Ref sub_140aba240::get() {
    return Ref(obj);
}
