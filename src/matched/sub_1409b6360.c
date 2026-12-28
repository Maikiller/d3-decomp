extern bool sub_14071e310(void *);
extern bool sub_14071e310(void *);

bool sub_1409b6360(char *p) {
    if (!sub_14071e310(p + 0x30) || !sub_14071e310(p + 0x48) || !sub_14071e310(p + 0x60))
        return false;
    return true;
}
