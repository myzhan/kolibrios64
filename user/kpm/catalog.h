/* View of the attribute-only XML subset read by KPM. The catalog owns all
 * nodes and strings until the report finishes. No implicit string copies. */
#ifndef KPM_CATALOG_H
#define KPM_CATALOG_H
#include <stddef.h>

typedef struct { char *ptr; int n; } Word;
typedef struct { Word name; char *value; } XmlAttr;
typedef struct XmlElement XmlElement;

#ifdef __cplusplus
extern "C" {
#endif
void *catalog_alloc(size_t bytes);
XmlElement *kpm_read_catalog(const char *path);
#ifdef __cplusplus
}
#endif

struct XmlElement {
    Word name;
    XmlAttr *attrs;
    int n;
    XmlElement *first, *next;
#ifdef __cplusplus
    static bool matches(Word word, const char *key) {
        for (int i=0; i<word.n; ++i)
            if (word.ptr[i]!=key[i]) return false;
        return key[word.n]==0;
    }
    static XmlElement *find(XmlElement *node, const char *key) {
        while (node && !matches(node->name,key)) node=node->next;
        return node;
    }
    XmlElement *FirstChildElement(const char *key) const { return find(first,key); }
    XmlElement *NextSiblingElement(const char *key) const { return find(next,key); }
    char *Attribute(const char *key) const {
        for (int i=0; i<n; ++i)
            if (matches(attrs[i].name,key)) return attrs[i].value;
        return nullptr;
    }
#endif
};

#ifdef __cplusplus
class XmlDocument {
    XmlElement *root=nullptr;
public:
    void LoadFile(const char *path) { root=kpm_read_catalog(path); }
    XmlElement *FirstChildElement(const char *key) const {
        return XmlElement::find(root,key);
    }
};
#endif
#endif
