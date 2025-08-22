/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: GPL-2.0-only
 */
/*
 * coqos-virtio-rtc host driver
 */

#include <linux/version.h>

#include <linux/fs.h>
#include <linux/ktime.h>
#include <linux/timekeeping.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/module.h>
#include <linux/typecheck.h>

#include <uapi/linux/virtio_rtc_host_ioctl.h>

/**
 * viortc_host_get_snapshot() - get cross-timestamp snapshot
 * @arg: ioctl argument
 *
 * Context: Process context.
 * Return: Zero on success, negative error code otherwise.
 *
 * Do ktime_get_snapshot(), convert for userspace, write to ioctl arg.
 */
static int viortc_host_get_snapshot(struct virtio_rtc_host_snapshot __user *arg)
{
	struct system_time_snapshot kernel_snapshot;
	struct virtio_rtc_host_snapshot uapi_snapshot = { 0 };

	ktime_get_snapshot(&kernel_snapshot);

	uapi_snapshot.cycles = kernel_snapshot.cycles;
	uapi_snapshot.real = ktime_to_ns(kernel_snapshot.real);
	uapi_snapshot.raw = ktime_to_ns(kernel_snapshot.raw);

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 13, 0) && \
	!defined CONFIG_OPSY_SNAPSHOT_HAS_CSID
	/* missing
	 * - 100148d0fc7d (clocksource: Add clocksource id for arm arch counter)
	 * - b2c67cbe9f44 (time: Add mechanism to recognize clocksource in time_get_snapshot)
	 */
	uapi_snapshot.cs_id = VIRTIO_RTC_HOST_CSID_GENERIC;
#else
	switch (kernel_snapshot.cs_id) {
	case CSID_ARM_ARCH_COUNTER:
		uapi_snapshot.cs_id = VIRTIO_RTC_HOST_CSID_ARM_ARCH_COUNTER;
		break;
	default:
		uapi_snapshot.cs_id = VIRTIO_RTC_HOST_CSID_GENERIC;
		break;
	}
#endif

	typecheck(typeof(uapi_snapshot.clock_was_set_seq),
		  kernel_snapshot.clock_was_set_seq);
	uapi_snapshot.clock_was_set_seq = kernel_snapshot.clock_was_set_seq;

	typecheck(typeof(uapi_snapshot.cs_was_changed_seq),
		  kernel_snapshot.cs_was_changed_seq);
	uapi_snapshot.cs_was_changed_seq = kernel_snapshot.cs_was_changed_seq;

	if (copy_to_user(arg, &uapi_snapshot, sizeof(uapi_snapshot)))
		return -EFAULT;

	return 0;
}

/** viortc_host_ioctl() - dispatch ioctls */
static long viortc_host_ioctl(struct file *file, unsigned int cmd,
			      unsigned long arg)
{
	switch (cmd) {
	case VIRTIO_RTC_HOST_IOCTL_GET_SNAPSHOT:
		return viortc_host_get_snapshot(
			(struct virtio_rtc_host_snapshot __user *)arg);
	default:
		return -ENOTTY;
	}
}

static const struct file_operations viortc_host_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = viortc_host_ioctl
};

static struct miscdevice viortc_host_dev = { .minor = MISC_DYNAMIC_MINOR,
					     .name = "viortc_host",
					     .fops = &viortc_host_fops };
module_misc_device(viortc_host_dev);

MODULE_DESCRIPTION("coqos-virtio-rtc-host driver");
MODULE_LICENSE("GPL");
