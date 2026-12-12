---
title: "gdb"
weight: 1
# bookFlatSection: false
# bookToc: true
# bookHidden: false
# bookCollapseSection: false
# bookComments: false
# bookSearchExclude: false
# bookHref: ''
# bookIcon: ''
---

## Setups

```text
# Locate shared libraries from target environment
#   $ dpkg-deb -x libc6_*.deb sysroot
#   $ rpm2cpio glibc*.rpm | cpio -D sysroot -idmu
set sysroot ./sysroot

# Tell other user-defined libraries location
set solib-search-path ./user_libs

# .debug or build-id based symbol files path, probably unnecessary because
# GDB looks here by default
# set debug-file-directory ./sysroot/usr/lib/debug

# Map source code path
# set substitute-path /buildtime/src ./src

file ./executable
core ./coredump

# Show status of loaded shared objects
info sharedlibrary
```
```bash
gdb -x gdbinit
```

```bash
# Set the maximum size of core files unlimited
ulimit -c unlimited

# To generate a core from a running process
sudo gcore $PID

# When an app crashes, systemd-coredump enabled systems save coredumps as
/var/lib/systemd/coredump/core.appname.boot_id

coredumpctl info
coredumpctl info $PID
coredumpctl gdb $PID
coredumpctl -o core.$PID dump $PID
```

[Files (Debugging with GDB)](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Files.html)

[gcore(1)](https://man7.org/linux/man-pages/man1/gcore.1.html)

[coredumpctl(1)](https://man7.org/linux/man-pages/man1/coredumpctl.1.html)
[systemd-coredump(8)](https://man7.org/linux/man-pages/man8/systemd-coredump.8.html)
[coredump.conf(5)](https://man7.org/linux/man-pages/man5/coredump.conf.5.html)

[core(5)](https://man7.org/linux/man-pages/man5/core.5.html)\
systemd-coredump utilizes /proc/sys/kernel/core_pattern to process coredumps

## Commands

```text
(gdb) ptype /o struct foo
/* offset      |    size */  type = struct foo {
/*      0      |       4 */    int a;
/* XXX  4-byte hole      */
/*      8      |       8 */    long b;
/*     16      |       1 */    char c;
/* XXX  7-byte padding   */

                               /* total size (bytes):   24 */
                             }

(gdb) ptype struct foo
  Shows the definition only, without offsets.
(gdb) ptype /o variable
  Follows the variable to its type and shows the layout.
(gdb) ptype /ox struct foo
  Shows offsets in hexadecimal.
(gdb) print sizeof(struct foo)
  Shows only the size of the struct.
(gdb) print &((struct foo *)0)->b
  Shows the offset of a single member (same as offsetof).
(gdb) print offsetof(struct foo, b)
  Works only if you built with macro info (-g3).
(gdb) whatis expression
  Shows only the type name.
```
