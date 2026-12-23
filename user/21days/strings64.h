// Freestanding byte strings and the 21 days subset of sys.cpp.
// Derived from Maxim Grishin's 2014 game, GPL-2.0-or-later.
#ifndef DAYS_STRINGS64_H
#define DAYS_STRINGS64_H

// A CP866 byte is exactly one console column, including line-drawing glyphs.
namespace std {
class string {
    char *data=nullptr;
    size_t used=0,capacity=0;

    void reserve(size_t n) {
        if(n<=capacity) return;
        size_t next=capacity ? capacity*2 : 31;
        if(next<n) next=n;
        data=(char *)realloc(data,next+1);
        capacity=next;
    }
    string(const char *s,size_t n) {
        if(n) {
            reserve(n);
            memcpy(data,s,n);
            data[n]=0;
            used=n;
        }
    }
public:
    string()=default;
    string(const char *s):string(s,strlen(s)) {}
    string(const string& other):string(other.c_str(),other.used) {}
    ~string() { free(data); }
    string& operator=(const string& other) {
        if(this!=&other) {
            reserve(other.used);
            used=other.used;
            if(data) memcpy(data,other.c_str(),used+1);
        }
        return *this;
    }
    const char *c_str() const { return data ? data : ""; }
    char operator[](size_t i) const { return c_str()[i]; }
    size_t length() const { return used; }
    bool empty() const { return used==0; }
    string substr(size_t start,size_t n=~size_t(0)) const {
        if(start>=used) return {};
        if(n>used-start) n=used-start;
        return string(data+start,n);
    }
    string& operator+=(const string& other) {
        size_t n=other.used;
        if(n) {
            reserve(used+n);
            // Self-append remains valid even after realloc.
            memcpy(data+used,other.data,n);
            used+=n;
            data[used]=0;
        }
        return *this;
    }
    bool operator==(const string& other) const {
        if(used!=other.used) return false;
        for(size_t i=0;i<used;i++) if(data[i]!=other.data[i]) return false;
        return true;
    }
    bool operator!=(const string& other) const { return !(*this==other); }
};
}

using std::string;

inline string itos(int value) {
    char buf[12];
    char *p=buf+sizeof(buf);
    *--p=0;
    unsigned n=value<0 ? 0u-(unsigned)value : (unsigned)value;
    do {
        *--p='0'+n%10;
        n/=10;
    } while(n);
    if(value<0) *--p='-';
    return p;
}

// Each argument replaces only the first matching placeholder. Literal percent
// signs, such as the one after the course completion number, pass through.
static string days_substitute(const string& s,char type,const string& value) {
    for(size_t i=0;i+1<s.length();i++) {
        if(s[i]!='%' || s[i+1]!=type) continue;
        string out=s.substr(0,i);
        out+=value;
        out+=s.substr(i+2);
        return out;
    }
    return s;
}

inline string txt(string s,int n) { return days_substitute(s,'d',itos(n)); }
inline string txt(string s,char c) {
    char buf[]={c,0};
    return days_substitute(s,'c',buf);
}
inline string txt(string s,string a) { return days_substitute(s,'s',a); }
inline string txt(string s,string a,string b) { return txt(txt(s,a),b); }
inline string txt(string s,char a,string b) { return txt(txt(s,a),b); }
inline string txt(string s,char a,string b,char c) { return txt(txt(s,a,b),c); }
inline string txt(string s,int a,int b) { return txt(txt(s,a),b); }
inline string txt(string s,int a,int b,int c) { return txt(txt(s,a,b),c); }
inline string txt(string s,int a,int b,int c,int d) { return txt(txt(s,a,b,c),d); }
#endif
