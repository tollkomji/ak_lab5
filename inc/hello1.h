// SPDX-License-Identifier: GPL-3.0-only

#ifndef HELLO1_H
#define HELLO1_H

#include <linux/ktime.h>
#include <linux/list.h>

struct print_time {
	struct list_head list;
	ktime_t start;
	ktime_t end;
	s64 duration_ns;
};

extern struct list_head print_times;
void print_hello(void);

#endif