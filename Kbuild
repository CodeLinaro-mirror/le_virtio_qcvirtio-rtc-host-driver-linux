# SPDX-License-Identifier: GPL-2.0-or-later

obj-m := virtio_rtc_host.o

ccflags-y := -I$(src)/include
ccflags-y += -Werror

# if using a kernel < v5.13, it is recommended to backport the following
# commits...
#
#       100148d0fc7d (clocksource: Add clocksource id for arm arch counter)
#       b2c67cbe9f44 (time: Add mechanism to recognize clocksource in time_get_snapshot)
#
# ... and set the following:
# ccflags-y += -DCONFIG_OPSY_SNAPSHOT_HAS_CSID=1

virtio_rtc_host-y := virtio_rtc_host_driver.o
