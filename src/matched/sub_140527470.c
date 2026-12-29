extern "C" {
void sub_14017db00(void *);
void sub_1401ff020(void *);
void sub_1401ff980(void *);
void sub_14017db80(void *);
}
struct String {
    char storage[0x18];
    String() { sub_14017db00(this); }
    ~String() { sub_14017db80(this); }
};
struct Data {
    char storage[0x2d0];
    Data() { sub_1401ff020(this); }
    ~Data() { sub_1401ff980(this); }
};
struct Request {
    void *ptr;
    String a, b;
    Data data;
    void *next;
    int count;
    void *end;
    Request() : ptr(0), next(0), count(0), end(0) {}
};
extern "C" int sub_140527470(void *p, void *arg)
{
    Request request;
    return (*(int (**)(void *, void *, Request *))((char *)*(void **)p + 0xa0))(p, arg, &request);
}
