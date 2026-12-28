extern void sub_140175be0(void *);

struct Object {
    ~Object();
};

Object::~Object()
{
    if (((__int64 *)this)[2] >= 0)
        sub_140175be0(*(void **)this);
}
