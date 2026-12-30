extern int sub_140c381c0(char *,const char *,...);
int sub_140c38970(char * p, char * type, char * boundary) {
    return sub_140c381c0(p,"Content-Type: %s%s%s",type,boundary ? "; boundary=" : "",boundary ? boundary : "");
}
