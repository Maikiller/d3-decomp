struct Request { int type; char pad[0x14]; void *arg; char rest[0xb0]; };
struct Context {
    char d[0x8];
    Context();
    ~Context();
    bool sub_14011b690(Request *);
};
extern "C" bool sub_14011bcb0(void *arg) {
    Context context;
    Request request;
    request.type = 0x38;
    request.arg = arg;
    return context.sub_14011b690(&request);
}
