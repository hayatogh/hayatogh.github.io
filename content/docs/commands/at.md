---
title: "at"
weight: 1
params:
  # bookFlatSection: false
  # bookToc: true
  # bookBreadcrumbs: false
  # bookPageLinks: false
  # bookHidden: false
  # bookCollapseSection: false
  # bookComments: false
  # bookSearchExclude: false
  # bookHref: ''
  # bookIcon: ''
---

## Example

```bash
# scheduling reboots
echo '/sbin/shutdown -r 22:00' | sudo sh -c 'cd / && at 17:00'
echo '/sbin/shutdown -r 22:00' | sudo sh -c 'cd / && at 17:00 tomorrow'
echo '/sbin/shutdown -r 3:14' | sudo sh -c 'cd / && at 17:00 2038-1-19'
echo '/usr/bin/dnf --refresh -y upgrade ; shutdown -r 22:00' | sudo sh -c 'cd / && at 17:00'

# list (needs sudo to list jobs queued with sudo)
atq
# show queued command
at -c 1
# remove command
atrm 1
```
