// Test both public consumers of the generated C-- scanner over read-only spans.
#include <assert.h>
#include <string.h>
#include "css-selectors-translated.h"

static void expect(Span html, Span key, const char *value) {
    AttrValue attr=wv_attribute((addr)html.p,(addr)html.end,(addr)key.p);
    Span css=sel_attr(html,key);
    assert((addr)css.p==attr.start);
    if (!value) {
        assert(!attr.start && !attr.length && !css.end);
        return;
    }
    assert(css.p>=html.p && css.end<=html.end && css.p<=css.end);
    assert(attr.length==strlen(value) && css.end-css.p==attr.length);
    assert(!memcmp(css.p,value,attr.length));
}

int main(void) {
    char name[8];
    Span tag=WORD("W:Ab_c/>");
    assert(wv_tag_name((addr)tag.p,(addr)tag.end,(addr)name,sizeof(name))==(addr)tag.p+6);
    assert(!strcmp(name,"w:ab_c"));
    assert(wv_tag_name((addr)tag.p,(addr)tag.end,(addr)name,6)==(addr)tag.p+6 && !*name);
    Span html=WORD(" name=first NAME=second NaMeX=3 disabled href=/it's?q=a=b/ title = ' Next > ' empty='' />");
    expect(html,WORD("name"),"first");
    expect(html,WORD("NAME"),"first");
    expect(html,WORD("dis"),0);
    expect(html,WORD("disabled"),"");
    expect(html,WORD("href"),"/it's?q=a=b/");
    expect(html,WORD("title")," Next > ");
    expect(html,WORD("empty"),"");
    expect(WORD(" d:a='xml'"),WORD("d:a"),"xml");
    expect(WORD(" =bad / x=2"),WORD("x"),"2");
    expect(WORD(" x='missing"),WORD("x"),0);
    expect(WORD(" src="),WORD("src"),"");
    // No NUL termination at either slice boundary.
    Span key=WORD("href-extra");
    key.end=key.p+4;
    Span result=sel_attr(html,key);
    assert(sel_equal(result,WORD("/it's?q=a=b/"),0));
    assert(wv_tag_end((addr)html.p,(addr)html.end,0)==(addr)html.end-1);
    Span comment=WORD("<!-- > --><x>");
    assert(wv_comment_end((addr)comment.p+4,(addr)comment.end)==(addr)comment.p+9);
    for (addr end=(addr)comment.p+4;end<=(addr)comment.p+9;end++)
        assert(wv_comment_end((addr)comment.p+4,end)==end);
    Span bad=WORD(" title='unterminated>");
    assert(wv_tag_end((addr)bad.p,(addr)bad.end,0)==(addr)bad.end);
    Span decl=WORD("!DOCTYPE x PUBLIC 'a>b'>");
    assert(wv_tag_end((addr)decl.p,(addr)decl.end,1)==(addr)decl.end-1);
}
