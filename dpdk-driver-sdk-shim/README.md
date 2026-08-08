# DPDK driver-SDK header shim

Debian 13's `libdpdk-dev` (24.11.4-0+deb13u1) is built with the upstream
default `-Denable_driver_sdk=false`, so it does not ship the headers a
vdev-bus PMD like this one needs (`ethdev_vdev.h`, `ethdev_driver.h`,
`bus_vdev_driver.h`, `dev_driver.h`). These four files are vendored
verbatim (BSD-3-Clause, unmodified) from the matching upstream tarball
`dpdk_24.11.4.orig.tar.xz` used to build the Debian package, so they are
guaranteed ABI/struct-layout compatible with the installed `librte_*.so`.

`rte_eth_dev_allocate`/`rte_eth_dev_release_port`/`rte_vdev_device_name`
etc. are exported by the installed shared libraries under the
`INTERNAL`/unversioned symbol node (`nm -D librte_ethdev.so`), so linking
against them works even without the headers being packaged.

These headers are also installed into `libvyatta-dpdk-swport-dev`'s
include dir (alongside `vyatta_swport.h`), not just used to build this
package: `vyatta_swport.h` itself exposes DPDK's `struct eth_dev_ops` in
its public API (`sw_port_create_args.plugin_dev_ops`) and pulls in
`rte_ethdev_driver.h`, so any downstream consumer (e.g. vyatta-dataplane's
`fal_lag.c`) needs the same shim on its include path, not just swport's
own build.

If Debian ever ships these headers directly, or the project switches to a
self-built DPDK with `enable_driver_sdk=true`, this directory can be
deleted and `-Idpdk-driver-sdk-shim` removed from the Makefile.
