struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct Str;
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
    sub_140ad10f0 &sub_140ad1240(const Str &);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_141165d60[], g_141165dd8[], g_141165e10[], g_141165e50[];
struct Descriptor { void *p; Str *name; };
struct Metadata { const Descriptor *d; void *r; };
struct Message {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual Metadata GetMetadata() const;
    const Descriptor *GetDescriptor() const { return GetMetadata().d; }
};
extern "C" void sub_140b013c0(const Message &, Message *);
extern "C" void sub_140af66d0(Message *to, const Message &from) {
    const Descriptor *descriptor = to->GetDescriptor();
    !(from.GetDescriptor() == descriptor) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141165d60, 0x40)
        .sub_140ad1360(g_141165dd8).sub_140ad1360(g_141165e10).sub_140ad1240(*descriptor->name)
        .sub_140ad1360(g_141165e50).sub_140ad1240(*from.GetDescriptor()->name)) : (void)0;
    sub_140b013c0(from, to);
}
