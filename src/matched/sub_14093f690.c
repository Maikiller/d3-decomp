struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
#define CHECK_NE(a,b,file,line,msg) (!((a)!=(b)) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,file,line).sub_140ad1360(msg)) : (void)0)
extern char g_141128d00[], g_141040130[];
typedef __int64 E;

struct Tag {}; void sub_1403e13e0(Tag *, E *dst, const E *src, int n);
struct Rep {
    E *data; int size; int total;
    void sub_1403e2a10(int);
    void MergeFrom(const Rep &other) {
        CHECK_NE(&other, this, g_141040130, 0x2d5, "CHECK failed: (&other) != (this): ");
        if (other.size != 0) {
            sub_1403e2a10(size + other.size);
            Tag t; sub_1403e13e0(&t, data + size, other.data, other.size);
            size += other.size;
        }
    }
};
extern "C" void sub_14093f690(char* self, char* from){
 CHECK_NE(from, self, g_141128d00, 0x16bb, "CHECK failed: (&from) != (this): ");
 { Rep *d = (Rep *)(self+0x18); d->MergeFrom(*(Rep *)(from+0x18)); }
 sub_140af7270(self+0x8, from+0x8);
}
