#include <kolibri.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define check(expr) do { if (!(expr)) {printf("failure at line %d\n",__LINE__); return 1;} } while(0)
#define proc(op,a,b) k64_call(10,op,(long)(a),(long)(b),0)
typedef unsigned long Word;
static Word available(void) {
    Word info[9];
    return k64_call(13,142,(long)info,sizeof(info),0)>0 ? info[1] : 0;
}

static int verify(long handle, Word **result) {
    check(handle>0);
    Word *(*get)(void)=(void *)proc(29,handle,"get");
    Word *cell=(void *)proc(24,handle,1);
    check((Word)get>0xffffffffUL && (Word)cell>0xffffffffUL);
    check((Word)get+16==(Word)cell && get()==(Word *)cell[0]);
    check(cell[1]==0x100000007UL && ((unsigned char *)cell)[16]==42);
    check(!((unsigned char *)cell)[17] && !*get());
    *result=get();
    **result=handle;
    return 0;
}

int main(void) {
    const char *paths[]={"/raw.k64","/small.k64","/large.k64"};
    Word *tails[8],handles[8];
    long root=proc(23,"/dep0.k64",0);
    check(root>0);
    Word *(*get)(void)=(void *)proc(29,root,"get");
    check((long)get>0 && !*get());
    *get()=123;
    check(*get()==123 && !proc(25,root,0));
    for(int pass=0;pass<2;pass++){
        for(int i=0;i<8;i++){
            handles[i]=proc(23,paths[i%3],0);
            check(!verify(handles[i],&tails[i]));
        }
        check(proc(23,paths[0],0)<0);
        for(int i=7;i>=0;i--){
            check(*tails[i]==handles[i]);
            check(!proc(25,handles[i],0));
            check(proc(24,handles[i],0)<0);
        }
    }
    for(int i=2;i>=0;i--) {
        FILE *f=fopen(paths[i],"rb");
        check(f && !fseek(f,0,SEEK_END));
        long size=ftell(f);
        unsigned *data=malloc(size);
        check(data && !fseek(f,0,SEEK_SET) && fread(data,1,size,f)==size && !fclose(f));
        long handle=proc(90,data,size);
        if(!i) ((Word *)((char *)data+data[4]))[1]=123;
        check(!verify(handle,tails) && !proc(25,handle,0));
        if(!i) {
            check(proc(90,data,(8<<20)+1)<0);
            data[5]=(64<<20)+1;
            Word free_pages=available();
            check(free_pages);
            for(int attempt=0;attempt<12;attempt++) check(proc(90,data,size)<0);
            check(available()==free_pages);
            data[5]=64<<20;
            handle=proc(90,data,size);
            check(handle>0);
            Word *cell=(void *)proc(29,handle,"cell");
            Word *last=(Word *)((char *)cell-data[4]+data[5]-8);
            check(!*last);
            *last=0x100000007UL;
            check(*last==0x100000007UL && !proc(25,handle,0));
            check(available()==free_pages);
            /* The 256 MiB guest cannot commit all eight maximum-size
             * instances. A partial mapping must unwind without taking
             * the other handles or leaving a slot permanently busy. */
            int n=0;
            for(; n<8; n++) {
                long h=proc(90,data,size);
                if(h<0) break;
                handles[n]=h;
                Word *ptr=(void *)proc(29,h,"cell");
                check(ptr);
                tails[n]=(Word *)((char *)ptr-data[4]+data[5]-8);
                check(!*tails[n]);
                *tails[n]=0x100000000UL+n;
            }
#ifdef HIGH_RAM
            check(n==8);
#else
            check(n>0 && n<8);
#endif
            while(n) {
                --n;
                check(*tails[n]==0x100000000UL+n);
                check(!proc(25,handles[n],0));
            }
            check(available()==free_pages);
            handle=proc(90,data,size);
            check(handle>0 && !proc(25,handle,0));
            check(available()==free_pages);
        }
        free(data);
    }
    puts("large modules OK");
    return 0;
}
