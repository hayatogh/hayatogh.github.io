---
title: "xfs_quota"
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

## Project quota setup example

```text
# /etc/fstab
/dev/vg0/home  /home  xfs  defaults,prjquota  0 0

# /etc/projid
home_alice:2001

# /etc/projects
2001:/home/alice
```

```bash
# Set the project ID and the inheritance flag on every inode in the whole tree.
xfs_quota -xc 'project -s home_alice' /home
# Enforce limits
xfs_quota -xc 'limit -p bsoft=0 bhard=1t home_alice' /home

# Check enforcement
xfs_quota -xc 'project -c home_alice' /home

# Show state
xfs_quota -xc 'report -ph' /home
# blocks used
xfs_quota -xc 'report -pb' /home
# inodes used
xfs_quota -xc 'report -pi' /home

# Clear project ID
xfs_quota -xc 'project -C home_alice' /home
```

```bash
# Use UID for project identifiers
u=bob
name=home_$u
uid=$(id -u $u)
grep -q "^$name:" /etc/projid || echo "$name:$uid" >> /etc/projid
grep -q "^$uid:" /etc/projects || echo "$uid:/home/$u" >> /etc/projects
xfs_quota -xc "project -s $name" /home
xfs_quota -xc "limit -p bsoft=0 bhard=1t $name" /home
```
