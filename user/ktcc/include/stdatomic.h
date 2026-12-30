/* Native LP64 scalar subset of the KolibriOS newlib C11 interface. */
#ifndef K64_STDATOMIC_H
#define K64_STDATOMIC_H

#include <stdint.h>

#define ATOMIC_BOOL_LOCK_FREE 2
#define ATOMIC_CHAR_LOCK_FREE 2
#define ATOMIC_CHAR16_T_LOCK_FREE 2
#define ATOMIC_CHAR32_T_LOCK_FREE 2
#define ATOMIC_WCHAR_T_LOCK_FREE 2
#define ATOMIC_SHORT_LOCK_FREE 2
#define ATOMIC_INT_LOCK_FREE 2
#define ATOMIC_LONG_LOCK_FREE 2
#define ATOMIC_LLONG_LOCK_FREE 2
#define ATOMIC_POINTER_LOCK_FREE 2

typedef enum {
    memory_order_relaxed = __ATOMIC_RELAXED,
    memory_order_consume = __ATOMIC_CONSUME,
    memory_order_acquire = __ATOMIC_ACQUIRE,
    memory_order_release = __ATOMIC_RELEASE,
    memory_order_acq_rel = __ATOMIC_ACQ_REL,
    memory_order_seq_cst = __ATOMIC_SEQ_CST
} memory_order;

typedef _Atomic(_Bool) atomic_bool;
typedef _Atomic(char) atomic_char;
typedef _Atomic(signed char) atomic_schar;
typedef _Atomic(unsigned char) atomic_uchar;
typedef _Atomic(short) atomic_short;
typedef _Atomic(unsigned short) atomic_ushort;
typedef _Atomic(int) atomic_int;
typedef _Atomic(unsigned int) atomic_uint;
typedef _Atomic(long) atomic_long;
typedef _Atomic(unsigned long) atomic_ulong;
typedef _Atomic(long long) atomic_llong;
typedef _Atomic(unsigned long long) atomic_ullong;
typedef _Atomic(unsigned short) atomic_char16_t;
typedef _Atomic(unsigned int) atomic_char32_t;
typedef _Atomic(wchar_t) atomic_wchar_t;

#define __K64_ATOMIC_ALIAS(T) typedef _Atomic(T) atomic_##T
__K64_ATOMIC_ALIAS(int_least8_t);
__K64_ATOMIC_ALIAS(uint_least8_t);
__K64_ATOMIC_ALIAS(int_least16_t);
__K64_ATOMIC_ALIAS(uint_least16_t);
__K64_ATOMIC_ALIAS(int_least32_t);
__K64_ATOMIC_ALIAS(uint_least32_t);
__K64_ATOMIC_ALIAS(int_least64_t);
__K64_ATOMIC_ALIAS(uint_least64_t);
__K64_ATOMIC_ALIAS(int_fast8_t);
__K64_ATOMIC_ALIAS(uint_fast8_t);
__K64_ATOMIC_ALIAS(int_fast16_t);
__K64_ATOMIC_ALIAS(uint_fast16_t);
__K64_ATOMIC_ALIAS(int_fast32_t);
__K64_ATOMIC_ALIAS(uint_fast32_t);
__K64_ATOMIC_ALIAS(int_fast64_t);
__K64_ATOMIC_ALIAS(uint_fast64_t);
__K64_ATOMIC_ALIAS(intptr_t);
__K64_ATOMIC_ALIAS(uintptr_t);
__K64_ATOMIC_ALIAS(size_t);
__K64_ATOMIC_ALIAS(ptrdiff_t);
__K64_ATOMIC_ALIAS(intmax_t);
__K64_ATOMIC_ALIAS(uintmax_t);
#undef __K64_ATOMIC_ALIAS

typedef struct { atomic_bool __flag; } atomic_flag;
#define ATOMIC_FLAG_INIT {0}
#define ATOMIC_VAR_INIT(v) (v)
#define kill_dependency(v) ((void)0, (v))
#define atomic_is_lock_free(p) __atomic_is_lock_free(sizeof(*(p)),(p))
#define atomic_init(p,v) __c11_atomic_init((p),(v))
#define atomic_thread_fence(m) __c11_atomic_thread_fence(m)
#define atomic_signal_fence(m) __c11_atomic_signal_fence(m)
#define atomic_load_explicit(p,m) __c11_atomic_load((p),(m))
#define atomic_store_explicit(p,v,m) __c11_atomic_store((p),(v),(m))
#define atomic_exchange_explicit(p,v,m) __c11_atomic_exchange((p),(v),(m))
#define atomic_compare_exchange_strong_explicit(p,e,v,s,f) \
    __c11_atomic_compare_exchange_strong((p),(e),(v),(s),(f))
#define atomic_compare_exchange_weak_explicit(p,e,v,s,f) \
    __c11_atomic_compare_exchange_weak((p),(e),(v),(s),(f))
#define atomic_fetch_add_explicit(p,v,m) __c11_atomic_fetch_add((p),(v),(m))
#define atomic_fetch_sub_explicit(p,v,m) __c11_atomic_fetch_sub((p),(v),(m))
#define atomic_fetch_and_explicit(p,v,m) __c11_atomic_fetch_and((p),(v),(m))
#define atomic_fetch_or_explicit(p,v,m) __c11_atomic_fetch_or((p),(v),(m))
#define atomic_fetch_xor_explicit(p,v,m) __c11_atomic_fetch_xor((p),(v),(m))
#define atomic_flag_test_and_set_explicit(p,m) ((_Bool)__atomic_test_and_set(&(p)->__flag,(m)))
#define atomic_flag_clear_explicit(p,m) __atomic_clear(&(p)->__flag,(m))

#define atomic_load(p) atomic_load_explicit(p,__ATOMIC_SEQ_CST)
#define atomic_store(p,v) atomic_store_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_exchange(p,v) atomic_exchange_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_compare_exchange_strong(p,e,v) \
    atomic_compare_exchange_strong_explicit(p,e,v,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST)
#define atomic_compare_exchange_weak(p,e,v) \
    atomic_compare_exchange_weak_explicit(p,e,v,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST)
#define atomic_fetch_add(p,v) atomic_fetch_add_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_fetch_sub(p,v) atomic_fetch_sub_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_fetch_and(p,v) atomic_fetch_and_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_fetch_or(p,v) atomic_fetch_or_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_fetch_xor(p,v) atomic_fetch_xor_explicit(p,v,__ATOMIC_SEQ_CST)
#define atomic_flag_test_and_set(p) atomic_flag_test_and_set_explicit(p,__ATOMIC_SEQ_CST)
#define atomic_flag_clear(p) atomic_flag_clear_explicit(p,__ATOMIC_SEQ_CST)
#endif
