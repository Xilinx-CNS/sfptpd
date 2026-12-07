/* SPDX-License-Identifier: BSD-3-Clause */
/* (c) Copyright 2026 Advanced Micro Devices, Inc. */

#ifndef _C_COMPAT_H
#define _C_COMPAT_H

/* gcc-4 compatible guard to defer to built-in defer where available */
#if defined(__has_include)
#if __has_include(<stddefer.h>)
#include <stddefer.h>
#endif
#endif

#ifndef defer
/* gcc macro compat for proposed defer keyword following Jens Gustedt's
 * method. Requires braces around body. */
#define defer __DEFER_EVAL(__COUNTER__)
#define __DEFER_EVAL(n) __DEFER_UNIQUIFIED(n)
#define __DEFER_UNIQUIFIED(n) __DEFER__(__defer_func_ ## n, __defer_dummy_ ## n)
#define __DEFER__(func, dummy) \
	auto void func(int *); \
	__attribute__((__cleanup__(func))) int dummy; \
	auto void func(int *__defer_anon __attribute__((__unused__)))
#endif

#endif
