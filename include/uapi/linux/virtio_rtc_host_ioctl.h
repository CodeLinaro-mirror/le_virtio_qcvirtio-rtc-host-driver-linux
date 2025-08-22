/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: GPL-2.0-only with Linux-syscall-note
 */
/*
 * coqos-virtio-rtc host driver UAPI
 */

#ifndef VIRTIO_RTC_HOST_IOCTL_H
#define VIRTIO_RTC_HOST_IOCTL_H

#include <linux/types.h>

#define VIRTIO_RTC_HOST_MAGIC 'c'

/** clocksource ids for userspace */
enum virtio_rtc_host_cs_id {
	/** generic clocksource id */
	VIRTIO_RTC_HOST_CSID_GENERIC = 0,
	/** Arm Generic Timer clocksource id */
	VIRTIO_RTC_HOST_CSID_ARM_ARCH_COUNTER,
};

/**
 * struct virtio_rtc_host_snapshot - cross-timestamp snapshot
 * @cycles: clocksource counter value producing below system times
 * @real: CLOCK_REALTIME system time [ns]
 * @raw: CLOCK_MONOTONIC_RAW system time [ns]
 * @cs_id: clocksource id with values from enum virtio_rtc_host_cs_id
 * @reserved: pad struct size to a 64-bit multiple
 *
 * The fields expose part of the kernel internal struct system_time_snapshot to
 * userspace.
 */
struct virtio_rtc_host_snapshot {
	__u64 cycles;
	__u64 real;
	__u64 raw;
	__u32 cs_id;
	__u32 clock_was_set_seq;
	__u8 cs_was_changed_seq;
	__u8 reserved[7];
};

/**
 * VIRTIO_RTC_HOST_IOCTL_GET_SNAPSHOT - get cross-timestamp snapshot
 *
 * The ioctl exposes part of the ktime_get_snapshot() result to userspace.
 *
 * Return: Zero on success, negative error code otherwise.
 */
#define VIRTIO_RTC_HOST_IOCTL_GET_SNAPSHOT \
	_IOR(VIRTIO_RTC_HOST_MAGIC, 0, struct virtio_rtc_host_snapshot)

#endif /* VIRTIO_RTC_HOST_IOCTL_H */
