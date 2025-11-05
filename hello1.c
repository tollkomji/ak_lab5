// SPDX-License-Identifier: GPL-3.0
/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */


#include <linux/module.h>
#include <linux/init.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include "hello1.h"

MODULE_AUTHOR("Bilostenniy Bohda <bilostenniy.bohdan@lll.kpi.ua>");
MODULE_DESCRIPTION("Hello1 module - prints hello and measures time");
MODULE_LICENSE("GPL");

struct list_head print_times;

static int __init hello1_init(void)
{
	INIT_LIST_HEAD(&print_times);
	pr_info("hello1: Module loaded\n");
	return 0;
}

void print_hello(void)
{
	struct print_time *pt;
	ktime_t start, end;

	pt = kmalloc(sizeof(*pt), GFP_KERNEL);
	if (!pt) {
		pr_err("hello1: Failed to allocate memory for print_time\n");
		return;
	}

	start = ktime_get();
	pr_info("Hello from hello1!\n");
	end = ktime_get();

	pt->start = start;
	pt->end = end;
	pt->duration_ns = ktime_to_ns(ktime_sub(end, start));

	list_add(&pt->list, &print_times);
}
EXPORT_SYMBOL(print_hello);

static void __exit hello1_exit(void)
{
	struct print_time *pt, *tmp;

	if (list_empty(&print_times)) {
		pr_warn("hello1: No print operations recorded\n");
		return;
	}

	pr_info("hello1: Print duration statistics:\n");
	list_for_each_entry_safe(pt, tmp, &print_times, list) {
		pr_info("hello1: Print took %lld ns\n", pt->duration_ns);
		list_del(&pt->list);
		kfree(pt);
	}

	pr_info("hello1: Module unloaded\n");
}
EXPORT_SYMBOL(print_times);

module_init(hello1_init);
module_exit(hello1_exit);