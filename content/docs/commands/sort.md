---
title: "sort"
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

## Examples

- Rules to remember:
  - `-s` to turn off the last resort text comparison surprises, especially for numeric keys.
  - before relying on the last resort, use second key for a tiebreaker.
  - be careful when mixing global and per-key options

- By default, each field is `/[[:blank:]]*[^[:blank:]]+/`
- `-k1` means key is field 1 to the end
- `-k1,1` means key is field 1 only
- If the key is the same, full line is compared as text as last-resort comparison.
- Global options, like `-n` and `-r`, are ignored when per-key options are present.
- `-s` disables the last-resort to become stable sort
- `--debug` shows where the comparison can happen including last-resort full line even if not used.

```bash
# stable sort with AWK like fields; removing leading blanks from fields
sort -sbk1,1
# $ printf '100 b\n100 a\n' | sort -sbk1,1 --debug
# sort: text ordering performed using ‘C.utf8’ sorting rules
# 100 b
# ___
# 100 a
# ___

# AWK like fields, key 1 text, last resort full line text
sort -bk1,1

# Numaric key 1 and stable sort
sort -snk1,1

# ':' separated list, key 1 numeric sort, with last resort full line as text
sort -t: -k1,1n
```

## Pitfalls

I think it's confusing numeric sort with last resort text sort, and mixing global and per-key options.
They will be useful in some complex sorting cases.

```bash
# Numaric sort, with last resort full line as text
# In this case, no difference in below two.
sort -nk1,1
sort -k1,1n

# Per-field overwrite; global options are ignored
sort -r -k1,1n # numeric, not reverse, last resort full text is reversed
sort -n -k1,1r # reverse text, not numeric, and last resort full text
```
