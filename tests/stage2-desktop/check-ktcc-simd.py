#!/usr/bin/env python3
"""Compare KTCC GPR and SIMD encodings to fasm2 and run an original FFmpeg DSP routine."""
import argparse
import os
from pathlib import Path
import re
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))


def instructions(work):
    att, intel = [], []

    def add(name, *operands):
        def source(x):
            if x == 'mem':
                return '3(%rsi,%rcx,4)'
            return ('$' if x.isdigit() else '%') + x

        att.append(name + ' ' + ','.join(map(source, operands)))
        intel.append(name + ' ' + ','.join('[rsi+rcx*4+3]' if x == 'mem' else x
                                           for x in reversed(operands)))

    for i in range(16):
        a, b = f'xmm{i}', f'xmm{15-i}'
        add('movdqu', 'mem', a)
        add('movdqu', b, 'mem')
        add('movdqa', a, b)
        add('pshufd', '27', b, a)
        add('psrlw', '8', a)
        add('movq', a, 'rcx')
        add('movq', 'rdx', a)
        add('movd', 'eax', b)
        add('movd', b, 'edx')
        add('pmovmskb', a, 'ecx')
    for op in ('packssdw packsswb packuswb paddb paddw paddd paddq paddsb paddsw paddusb '
               'paddusw pand pandn pcmpeqb pcmpeqw pcmpeqd pcmpeqq pcmpgtb pcmpgtw pcmpgtd '
               'pmaddwd pmulhw pmullw por psllw pslld psllq psraw psrad psrlw psrld psrlq '
               'psubb psubw psubd psubq psubsb psubsw psubusb psubusw punpckhbw punpckhwd '
               'punpckhdq punpcklbw punpcklwd punpckldq pxor pavgb pavgw pmaxsw pmaxub '
               'pminsw pminub punpcklqdq punpckhqdq pmuludq pmulhuw psadbw pshufb pmaddubsw '
               'pmulhrsw pmulld andps andnps orps xorps rcpss movaps movups movss movsd').split():
        add(op, 'xmm13', 'xmm11')
    for suffix in ('ss','sd','pd'):
        for op in ('add','sub','mul','div','min','max','sqrt'):
            add(op+suffix, 'xmm9', 'xmm14')
            add(op+suffix, 'mem', 'xmm8')
    for op in ('andpd','andnpd','orpd','xorpd','cvtss2sd','cvtsd2ss'):
        add(op, 'xmm8', 'xmm15')
    for op in 'pminsb pminsd pminuw pminud pmaxsb pmaxsd pmaxuw pmaxud'.split():
        add(op,'xmm14','xmm9')
        add(op,'mem','xmm15')
    for op in ('movapd','movupd'):
        add(op,'mem','xmm8')
        add(op,'xmm15','mem')
    add('movntdqa','mem','xmm13')
    add('cvtss2si','xmm8','r9d')
    add('cvttss2si','xmm15','eax')
    for op in 'psllw pslld psllq psraw psrad psrlw psrld psrlq pslldq psrldq'.split():
        add(op, '3', 'xmm14')
    for op in 'pshufhw pshuflw shufps palignr'.split():
        add(op, '13', 'mem', 'xmm15')
    for op in 'movntdq movntps movq movhps movlps'.split():
        add(op, 'xmm9', 'mem')
    for op in 'prefetchnta prefetcht0 prefetcht1 prefetcht2'.split():
        add(op, 'mem')
    for op in 'pavgb pavgw pxor'.split():
        add(op, 'mm5', 'mm2')
    for op in 'emms lfence sfence mfence pause rdtscp xgetbv vzeroupper'.split():
        add(op)

    def pair(gas, fasm):
        att.append(gas)
        intel.append(fasm)

    for i in range(8, 16):
        a, b = f'r{i}', f'r{23-i}'
        for suffix, width in zip('bwlq', ('b', 'w', 'd', '')):
            pair(f'mov{suffix} %{a}{width},%{b}{width}', f'mov {b}{width},{a}{width}')
        pair(f'pushq %{a}', f'push {a}')
        pair(f'pop %{a}', f'pop {a}')
        pair(f'incq %{a}', f'inc {a}')
        pair(f'decl %{b}d', f'dec {b}d')
        pair(f'movq (%{a}),%{b}', f'mov {b},[{a}]')
        pair(f'movq %{b},-9(%{a},%{b},8)', f'mov [{a}+{b}*8-9],{b}')
        pair(f'movdqu (%{a},%{b},4),%xmm{i}', f'movdqu xmm{i},[{a}+{b}*4]')
        pair(f'movq %{a},%xmm{i}', f'movq xmm{i},{a}')
        pair(f'movq %xmm{i},%{a}', f'movq {a},xmm{i}')
        pair(f'movl $12345,%{a}d', f'mov {a}d,12345')
    for reg in ('spl', 'bpl', 'sil', 'dil', 'ah', 'bh', 'ch', 'dh'):
        pair(f'movb %{reg},%al', f'mov al,{reg}')
        pair(f'movb $42,%{reg}', f'mov {reg},42')
    for gas, fasm in (
        ('movsbq %sil,%r15', 'movsx r15,sil'),
        ('movswq %r12w,%rcx', 'movsx rcx,r12w'),
        ('movslq %r15d,%r8', 'movsxd r8,r15d'),
        ('movzbw %r8b,%r15w', 'movzx r15w,r8b'),
        ('movzbl %dil,%r8d', 'movzx r8d,dil'),
        ('movzbq %r8b,%r9', 'movzx r9,r8b'),
        ('movzwq (%r13),%r11', 'movzx r11,word [r13]'),
        ('movl (%r11d,%r12d,4),%r13d', 'mov r13d,[r11d+r12d*4]'),
        ('movq (,%r12,8),%rdx', 'mov rdx,[r12*8]'),
        ('movq $42,(%r13)', 'mov qword [r13],42'),
        ('movq $0x123456789,%r11', 'mov r11,0x123456789'),
        ('movq 16(%rip),%r8', 'mov r8,[rip+16]'),
        ('movabsq $0x123456789,%r12', 'mov r12,0x123456789'),
        ('bswap %r11', 'bswap r11'),
        ('bswapq %r12', 'bswap r12'),
        ('bswapl %r13d', 'bswap r13d'),
        ('imulq $1000,%r11,%r9', 'imul r9,r11,1000'),
        ('pushw %r9w', 'push r9w'),
        ('popw %r9w', 'pop r9w'),
        ('call *%r11', 'call r11'),
        ('jmp *8(%r12,%r15,8)', 'jmp qword [r12+r15*8+8]'),
    ):
        pair(gas, fasm)

    fork = Path(os.environ.get('FASM2_DIR', suite['ROOT'].parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    (work/'ref.asm').write_text('use64\n'+'\n'.join(intel)+'\n')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", 'ref.asm', 'ref.bin'],
                   cwd=work, env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    code = 'void opcodes(void){__asm__("ud2;ud2;'+ ';'.join(att) +';ud2;ud2");}\n'
    return code.encode(), (work/'ref.bin').read_bytes(), att


GPR = br"""
static unsigned long pair[2]={3,40};
static unsigned long read_pair(unsigned long *p, unsigned char n) {
    unsigned long out;
    __asm__ volatile("movq %1,%%r12; movzbq %b2,%%r13;"
                     "leaq (%%r12,%%r13,8),%%r14; movq (%%r14),%%r15;"
                     "movb $2,%%r8b; movzbl %%r8b,%%r11d;"
                     "addq %%r11,%%r15; movq %%r15,%0"
                     : "=r"(out) : "r"(p), "S"(n)
                     : "r8b","r11d","r12","r13","r14","r15","cc","memory");
    return out;
}
int main(void) {
    unsigned long saved;
    unsigned long original;
    __asm__ volatile("movq %%r15,%0; movq $0x10000002a,%%r15" : "=m"(original));
    int ok = (unsigned long)pair>0xffffffffUL && read_pair(pair,0)==5 && read_pair(pair,1)==42;
    __asm__ volatile("movq %%r15,%0; movq %1,%%r15" : "=r"(saved) : "m"(original));
    return ok && saved==0x10000002aUL ? 42 : 2;
}
"""

PIXELS = br"""
static unsigned char storage[112];
int main(void) {
    unsigned char *dst=(unsigned char *)(((unsigned long)storage+31)&-16UL);
    unsigned char *src=dst+33;
    int mask;
    for(int j=0;j<16;j++) src[j]=j*9+7;
    dst[-1]=19; dst[16]=33;
    __asm__ volatile("movdqu (%1), %%xmm15; pshufd $27, %%xmm15, %%xmm8;"
                     "movntdq %%xmm8,(%2); sfence; pcmpeqb %%xmm8,%%xmm8;"
                     "pmovmskb %%xmm8,%0"
                     : "=&r"(mask) : "r"(src), "r"(dst) : "xmm8", "xmm15", "memory");
    if(mask!=65535 || dst[-1]!=19 || dst[16]!=33) return 10;
    for(int j=0;j<16;j++) if(dst[j]!=src[j^12]) return 11;
    return 42;
}
"""

XMM = br"""
typedef struct { unsigned char b[16]; } Block;
static struct { unsigned before; Block v; unsigned after; } guard;
struct { unsigned long left; double d; unsigned long right; } fields={17,16.0,71};
static double sum=0.5;
static int calls;
static double inc(double *x) { ++calls; return *x + 2.0; }
static int exercise(double *d, float *f, Block *p) {
    double out;
    unsigned word;
    unsigned long wide;
    __asm__ volatile("addsd %2,%0; movd %3,%1"
                     : [dst] "=&x"(out), "=a"(word)
                     : "x"(inc(d)), "x"(0x89abcdefu), "[dst]"(*d)
                     : "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7","xmm8");
    if(out!=8.0 || calls!=1 || word!=0x89abcdefu) return 1;
    __asm__ volatile("mulsd %1,%0; addsd %2,%0" : "+x"(*d) : "x"(2.5), "x"(sum));
    if(*d!=8.0) return 2;
    __asm__ volatile("addss %1,%x0" : "+x"(*f) : "x"(1.25f));
    if(*f!=4.75f) return 3;
    __asm__ volatile("movq %1,%0" : "=x"(wide) : "x"(0x112233448000002aUL));
    if(wide!=0x112233448000002aUL) return 4;
    __asm__ volatile("pxor %%xmm0,%%xmm0; pxor %%xmm8,%%xmm8; addsd %1,%0"
                     : "+x"(sum) : "x"(*d)
                     : "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7",
                       "xmm8","xmm9","xmm10","xmm11","xmm12","xmm13");
    if(sum!=8.5) return 5;
    __asm__ volatile("pshufd $27,%0,%0" : "+x"(*p) ::
                     "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7",
                     "xmm8","xmm9","xmm10","xmm11","xmm12","xmm13","xmm14");
    return 0;
}
int main(void) {
    double d=3.0;
    float f=3.5f;
    guard.before=21; guard.after=79;
    for(int i=0;i<16;i++) guard.v.b[i]=i+1;
    int r=exercise(&d,&f,&guard.v);
    if(r) return r;
    if(guard.before!=21 || guard.after!=79) return 6;
    for(int i=0;i<16;i++) if(guard.v.b[i]!=(i^12)+1) return 7;
    __asm__ volatile("sqrtsd %0,%0" : "+x"(fields.d));
    if(fields.d!=4.0 || fields.left!=17 || fields.right!=71) return 10;
    __asm__ volatile("movsd %1,%0; addsd %2,%0" : "=&x"(sum) : "xm"(d), "xm"(1.25)
                     : "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7",
                       "xmm8","xmm9","xmm10","xmm11","xmm12","xmm13","xmm14");
    if(sum!=9.25) return 8;
    unsigned long v;
    __asm__ volatile("movq %1,%0" : "=x"(v) : "x"(-0.0));
    return v==0x8000000000000000UL ? 42 : 9;
}
"""


JIT = br"""
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int f(void){double x=6.0;"
           "asm(\"mulsd %1,%0\" : \"+x\"(x) : \"x\"(7.0)); return (int)x;}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void)=tcc_get_symbol(s,"f");
    int result=f ? f() : 2;
    tcc_delete(s);
    return result;
}
"""


def mesa(required):
    root = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/Mesa/mesa-10.6.0/src'
    header = root/'gallium/auxiliary/util/u_sse.h'
    if not required and not header.is_file():
        return {}
    # Keep both Mesa translation units unmodified. Limit their platform
    # dependencies to the two original macros and the needed C headers.
    main = root/'mesa/main'
    macros = re.findall(r'^#define (?:MIN2|ALIGN)\(.*$', (main/'macros.h').read_text(), re.M)
    assert len(macros)==2
    tri = (root/'gallium/drivers/llvmpipe/lp_rast_tri.c').read_text()
    masks = tri[tri.index('static INLINE void\nbuild_masks_32'):tri.index('#define NR_PLANES 3',tri.index('build_masks_32('))]
    return {
        'main/macros.h': b'#include <assert.h>\n#include <stdint.h>\n#include <string.h>\n'+
                         ('\n'.join(macros)+'\n').encode(),
        'main/sse_minmax.h': (main/'sse_minmax.h').read_bytes(),
        'main/streaming-load-memcpy.h': (main/'streaming-load-memcpy.h').read_bytes(),
        'minmax.c': (main/'sse_minmax.c').read_bytes(),
        'stream.c': (main/'streaming-load-memcpy.c').read_bytes(),
        'util/u_sse.h': header.read_bytes(),
        'pipe/p_config.h': b"""#define PIPE_ARCH_SSE 1
#define INLINE inline
#define debug_printf(...) ((void)0)
typedef unsigned char ubyte;
typedef unsigned short ushort;
typedef unsigned uint;
""",
        'mesa.c': b"""#include <stdint.h>
#include <string.h>
#include "main/sse_minmax.h"
#include "main/streaming-load-memcpy.h"
#include "util/u_sse.h"
""" + masks.encode() + br"""
static unsigned src[96] __attribute__((aligned(16)));
static unsigned char dst[384] __attribute__((aligned(16)));
int main(void) {
    union m128i v,m,r;
    for(int i=0;i<16;i++) v.ub[i]=i*13+1;
    for(int k=0;k<256;k++) {
        for(int i=0;i<16;i++) m.ub[i]=(k+i*117)&255;
        r.m=_mm_shuffle_epi8(v.m,m.m);
        for(int i=0;i<16;i++) {
            int n=m.ub[i];
            if(r.ub[i] != ((n&128) ? 0 : v.ub[n&15])) return 10+i;
        }
        r.m=mm_mullo_epi32(v.m,m.m);
        for(int i=0;i<4;i++) if(r.ui[i]!=v.ui[i]*m.ui[i]) return 26;
    }
    union m128i row[4],col[4];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) row[i].ui[j]=i*13+j;
    transpose4_epi32(&row[0].m,&row[1].m,&row[2].m,&row[3].m,
                     &col[0].m,&col[1].m,&col[2].m,&col[3].m);
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) if(col[i].ui[j]!=row[j].ui[i]) return 27;
    for(int k=-512;k<512;k++){
        int c=k*73, diff=k*5, dx=33-k, dy=k*11-93;
        unsigned out=0,part=0,ref=0,shift=0;
        build_masks_32(c,diff,dx,dy,&out,&part);
        for(int i=0;i<16;i++){
            int t=c+(i%4)*dx+(i/4)*dy;
            if(t<0) ref |= 1u<<i;
            if(t+diff<0) shift |= 1u<<i;
        }
        if(out!=ref || part!=shift || build_mask_linear_32(c,dx,dy)!=ref) return 28;
    }
    for(int i=0;i<96;i++) src[i]=i*2654435761u+31;
    for(int i=0;i<4;i++) for(int n=0;n<=90;n++){
        unsigned lo=~0u,hi=0,gotlo,gothi;
        for(int j=0;j<n;j++) {
            if(src[j+i]<lo) lo=src[j+i];
            if(src[j+i]>hi) hi=src[j+i];
        }
        _mesa_uint_array_min_max(src+i,&gotlo,&gothi,n);
        if(gotlo!=lo || gothi!=hi) return 29;
    }
    static const int sizes[]={0,1,7,15,16,31,63,64,65,79,127,128,129,301};
    for(int i=0;i<16;i++) for(int j=0;j<16;j++) for(int n=0;n<14;n++){
        int len=sizes[n];
        unsigned char *s=(unsigned char *)src+16+i, *d=dst+16+j;
        memset(dst,0xa5,sizeof(dst));
        _mesa_streaming_load_memcpy(d,s,len);
        if(memcmp(d,s,len) || d[-1]!=0xa5 || d[len]!=0xa5) return 30;
    }
    return 42;
}
"""}


SNOW_TEST = br"""
void ff_snow_horizontal_compose97i(short *, short *, int);
void snow_reference(short *, short *, int);
static short storage[6][416];
int main(void) {
    static const int widths[]={64,65,96,127,128,129,192,255,256,319,320,321};
    short *p[6];
    int rounding=0;
    for (int i=0;i<6;i++) p[i]=(short *)(((unsigned long)storage[i]+63)&-32UL);
    for (int k=0;k<12;k++) {
        int w=widths[k];
        for (int i=-8;i<w+32;i++) {
            p[4][i]=p[0][i]=p[1][i]=(i>=0 && i<w) ? ((i*73+k*17)%257)-128 : 1234;
            p[5][i]=p[2][i]=p[3][i]=4321;
        }
        ff_snow_horizontal_compose97i_sse2(p[0],p[2],w);
        ff_snow_horizontal_compose97i(p[1],p[3],w);
        snow_reference(p[4],p[5],w);
        for (int i=-8;i<w+32;i++) {
            if (p[0][i]!=p[4][i] || p[2][i]!=p[5][i]) return 1000*k+i+100;
            if (p[0][i]==p[1][i]) continue;
            // Original SSE2 uses W_BO-1 for sample zero in Lift 2.
            // Compare that path independently and pin both scalar deltas.
            if (w!=128 || i<0 || i>1 || p[0][i]!=-58+3*i || p[1][i]!=-57+4*i)
                return 20000+1000*k+i+100;
            rounding++;
        }
    }
    return rounding==2 ? 42 : 55;
}
"""


def snow(required):
    base = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/ffmpeg/ffmpeg-2.8/libavcodec'
    if not required and not (base/'x86/snowdsp.c').exists():
        return {}
    c = (base/'x86/snowdsp.c').read_text(encoding='latin1')
    h = (base/'snow.h').read_text(encoding='latin1')
    constants = re.findall(r'^#define W_[A-D][MOS] \d+$', (base/'snow_dwt.h').read_text(), re.M)
    assert len(constants) == 12
    helpers = h[h.index('static av_always_inline void snow_interleave_line_header'):h.index('/* common code */')]
    body = c[c.index('static void ff_snow_horizontal_compose97i_sse2'):c.index('static void ff_snow_horizontal_compose97i_mmx')]
    prefix = 'typedef short IDWTELEM;\ntypedef long x86_reg;\n#define av_always_inline inline\n'
    src = (prefix+'\n'.join(constants)+'\n'+helpers+body).encode() + SNOW_TEST
    ref = (base/'snow_dwt.c').read_text(encoding='latin1')
    scalar = ref[ref.index('void ff_snow_horizontal_compose97i('):ref.index('static void vertical_compose97iH0')]
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu', '-O1',
             '-ffreestanding','-fPIC','-x','c','-c','-','-o','-']
    oracle = (prefix+'\n'.join(constants)+'\n'+helpers+body).replace(
        'static void ff_snow_horizontal_compose97i_sse2', 'void snow_reference')
    return {'snow.c': src, 'scalar.o': subprocess.check_output(clang, input=(prefix+scalar).encode()),
            'oracle.o': subprocess.check_output(clang+['-O0'], input=oracle.encode())}


def check(work, bin_dir, required):
    matrix, expected, att = instructions(work)
    inputs = {'matrix.c':matrix, 'pixels.c':PIXELS, 'gpr.c':GPR, 'xmm.c':XMM, **mesa(required), **snow(required)}
    cases = [('-Werror -c matrix.c -o /matrix.o',0), ('-Werror pixels.c -o /pixels.bin',0),
             ('!/pixels.bin',42), ('-Werror gpr.c -o /gpr.bin',0), ('!/gpr.bin',42)]
    sdk = suite['SDK']
    inputs['jit.c'] = JIT
    cases.extend([('-Werror -c xmm.c -o /xmm.o',0), ('xmm.o -o /xmm.bin',0), ('!/xmm.bin',42),
                  ('-Wl,--whole-archive -ltcc -run jit.c',42),
                  ('@'+sdk+'BOOT.TXT -o /self.bin',0), ('!/self.bin -c xmm.c -o /self.o',0)])
    # Compile the same source with each compiler's own headers. Only a
    # byte-buffer API crosses the ABI boundary.
    source = (HERE/'ktcc-intrinsics.c').read_bytes()
    inputs['intrin.c'] = source
    inputs['ref.o'] = subprocess.check_output([
        os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu', '-ffreestanding',
        '-msse4.1','-O1','-fPIC','-DORACLE','-x','c','-c','-','-o','-'],input=source)
    cases.extend([('-Werror -c intrin.c -o /intrin.o',0),
                  ('intrin.o ref.o -o /intrin.bin',0), ('!/intrin.bin',42),
                  ('!/self.bin -Werror -c intrin.c -o /intrin2.o',0)])
    vectors = (HERE/'ktcc-vector.c').read_bytes()
    inputs['vec.c'] = vectors
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-ffreestanding','-O1','-fPIC','-x','c','-c','-','-o','-']
    for name, flags in [('caller',['-DCALLER']), ('callee',[])]:
        inputs[name+'.o'] = subprocess.check_output(clang+flags, input=vectors)
    cases.extend([('-Werror -DCALLER -c vec.c -o /vcall.o',0),
                  ('-Werror -c vec.c -o /vimpl.o',0),
                  ('vcall.o callee.o -o /vk.bin',0), ('!/vk.bin',42),
                  ('caller.o vimpl.o -o /vc.bin',0), ('!/vc.bin',42),
                  ('!/self.bin -Werror -c vec.c -o /vself.o',0),
                  ('vcall.o vself.o -o /vs.bin',0), ('!/vs.bin',42)])
    if 'mesa.c' in inputs:
        header = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/Mesa/mesa-10.6.0/include/CL/cl_platform.h'
        typedefs = re.findall(r'^ +typedef .*vector_size\(16\).*;', header.read_text(), re.M)
        assert len(typedefs)==10
        inputs['cl.c'] = b'''typedef unsigned char cl_uchar;
typedef signed char cl_char;
typedef unsigned short cl_ushort;
typedef short cl_short;
typedef unsigned cl_uint;
typedef int cl_int;
typedef unsigned long cl_ulong;
typedef long cl_long;
typedef double cl_double;
''' + ('\n'.join(typedefs)+'\n').encode() + b'''
__cl_int4 add(__cl_int4 a, __cl_int4 b) { return a+b; }
__cl_float4 mul(__cl_float4 a, __cl_float4 b) { return a*b; }
'''
        cases.append(('-Werror -c cl.c -o /cl.o',0))
        cases.extend([('-Werror -I/ -c minmax.c -o /minmax.o',0),
                      ('-Werror -I/ -c stream.c -o /stream.o',0),
                      ('-Werror -I/ mesa.c minmax.o stream.o -o /mesa.bin',0), ('!/mesa.bin',42),
                      ('!/self.bin -Werror -I/ -DPIPE_ARCH_SSSE3=1 mesa.c minmax.o stream.o -o /mesa2.bin',0),
                      ('!/mesa2.bin',42)])
    if 'snow.c' in inputs:
        cases.extend([('-Werror snow.c scalar.o oracle.o -o /snow.bin',0), ('!/snow.bin',42)])
    invalid = ['movntdqa %xmm0,%xmm1','pminud %eax,%xmm1','movntdq %xmm1,%xmm2','pshufd $256,%xmm3,%xmm0','pxor %mm1,%xmm3',
               'movdqa %eax,%xmm2','movaps %eax,%xmm1','prefetchnta %al',
               'movdqu %xmm16,(%rdi)','cpuid %eax','pause %eax','vzeroupper %eax',
               'movb %ah,%r8b','movb %spl,%bh','movb %ah,(%r12)','movq %r16,%r9',
               'movq (%r8,%rsp,4),%rax','movq (%r8,%eax,4),%rdx','movq (%rip,%r9),%rax',
               'movslq %eax,%r8d','movq %r9d,%r8','pushl %r8d','add %r11w,%r12d',
               'movq $0xffffffff,(%r10)','imulq $0x80000000,%r14,%r15']
    for i, op in enumerate(invalid):
        name = f'bad{i}.c'
        inputs[name] = f'void bad(void){{__asm__("{op}");}}'.encode()
        cases.append((f'-c {name} -o /xmm.o',1))
    clobbers = ','.join(f'"xmm{i}"' for i in range(16))
    errors = ['typedef int A __attribute__((vector_size(32)));',
              'typedef void *A __attribute__((vector_size(16)));',
              'typedef int A __attribute__((mode(QI),vector_size(16)));',
              'typedef int A __attribute__((vector_size(16))); A x; (void)(x + 1);',
              'long double a; asm("" : "=x"(a));',
              'struct { long a[3]; } a; asm("" : "+x"(a));',
              'short a; asm("" : "=x"(a));',
              'double a; asm("" : "=x"(a) : "0"(1));',
              'int a; asm("" : "+x"(a) : "0"(2));',
              'int a; asm("movl %b0,%%eax" :: "x"(a));',
              'int a; asm("" : "=x"(a) :: '+clobbers+');']
    for i, src in enumerate(errors):
        name = f'err{i}.c'
        inputs[name] = ('void bad(void){'+src+'}').encode()
        cases.append((f'-c {name} -o /xmm.o',1))
    for name, data in inputs.items():
        (work/name).parent.mkdir(exist_ok=True,parents=True)
        (work/name).write_bytes(data)
    extra = {'/'+name:work/name for name in inputs}
    files = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra.update((p,f) for p,f in files.items() if p.startswith(sdk+'SOURCE')
                 or p in (sdk+'BOOT.TXT',sdk+'LIB/LIBTCC.A'))
    results = suite['run_batch'](work, bin_dir, extra, [name for name,_ in cases], memory=256, cpu='qemu64,+popcnt,+ssse3,+sse4.1')
    for (cmd, status), (rc, log) in zip(cases, results, strict=True):
        assert rc == status and (rc != 1 or b'error:' in log), (cmd,rc,log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/vimpl.o') == disk.read('/vself.o')
    print('PASS vector_size(16) KTCC/Clang in both directions, callbacks, SSEUP, stack, varargs and self-host')
    obj = disk.read('/intrin.o')
    assert obj == disk.read('/intrin2.o')
    assert bytes.fromhex('f3440f6f38') in obj and bytes.fromhex('f3440f7f38') in obj
    print('PASS packed intrinsic output vs Clang across 128 inputs, inline 16-byte copies and self-host')
    assert disk.read('/xmm.o') == disk.read('/self.o')
    print('PASS XMM libtcc, self-hosted object equality and failed-output protection')
    data = disk.read('/matrix.o').split(bytes.fromhex('0f0b0f0b'))
    assert len(data)==3
    got = data[1]
    if expected != got:
        i = next((i for i,(a,b) in enumerate(zip(got,expected)) if a!=b), min(len(got),len(expected)))
        raise ValueError((i, got[i:i+16].hex(), expected[i:i+16].hex()))
    print('PASS KTCC and fasm2 agree on',len(att),'instructions,',len(got),'bytes, 16 GPRs and 16 XMM registers')
    print('PASS XMM ties, early clobbers, read/write, mixed GPR, 16-byte guards and',len(errors),'invalid constraints')
    if 'mesa.c' in inputs:
        print('PASS Mesa 10.6.0 u_sse.h both shuffle paths, 256 masks, multiply and transpose')
        print('PASS 1024 llvmpipe edge masks, 364 unsigned extrema and 3584 streaming copies per build')
    print('PASS unaligned source, lane reversal, streaming store, guards and',len(invalid),'invalid instructions')
    if 'snow.c' in inputs:
        print('PASS FFmpeg 2.8 Snow SSE2 at 12 widths, exact Clang match and two original scalar rounding differences')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-upstream',action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-simd.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
