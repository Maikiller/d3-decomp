struct Result { ~Result(); };
struct Source { Result sub_140ad24b0(); };
struct Wrapper { Source *source; Result sub_140aa4e10(); };
Result Wrapper::sub_140aa4e10() {
    return source->sub_140ad24b0();
}
