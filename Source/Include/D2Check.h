// Layout checks for the shared structs: a wrong size or offset makes the array size negative and stops the compile.
#pragma once

#ifndef D2_LAYOUT_CHECK_FAIL
#define D2_LAYOUT_CHECK_FAIL -1
#endif
#define D2_CHECK_SIZE(T, n) typedef char D2SizeCheck_##T[(sizeof(T) == (n)) ? 1 : D2_LAYOUT_CHECK_FAIL]
#define D2_CHECK_OFFSET(T, m, n) typedef char D2OffsetCheck_##T##_##m[((unsigned int)&((T*)0)->m == (n)) ? 1 : D2_LAYOUT_CHECK_FAIL]
