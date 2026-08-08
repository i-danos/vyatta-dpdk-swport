/* Compat shim: DPDK dropped the rte_ prefix from this driver-SDK header
 * around 21.11. See README.md in this directory.
 */
#include <ethdev_driver.h>
