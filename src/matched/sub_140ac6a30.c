struct Point { float x; int y; };
extern "C" void sub_140ac4b70(void *, int, float, int);
struct Object {
    Object(const Point &p, int mode) { sub_140ac4b70(this, p.y, p.x, mode); }
    ~Object();
};
Object sub_140ac6a30(const Point &p, int mode) {
    return Object(p, mode);
}
