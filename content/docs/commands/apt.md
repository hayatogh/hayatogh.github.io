---
title: "apt"
weight: 1
# bookFlatSection: false
# bookToc: true
# bookHidden: false
# bookCollapseSection: false
# bookComments: false
# bookSearchExclude: false
# bookHref: ''
# bookIcon: ''
draft: true
---

```bash
# Install kernel debug package
sudo apt install linux-image-amd64-dbg

# Install specific kernel debug package
sudo apt install linux-image-$(uname -r)-dbg
# Remove kernel debug package except for current running one's
dpkg-query -W -f '${Package}\n' linux-image-*-dbg | grep -v $(uname -r)
```


# yum の Tips
# パッケージ名
# または
# -p パッケージファイル名
# yum-utils for yumdownloader repoquery


## Changelog of package

### installed

### remote

```
rpm -qp --changelog package.rpm
rpm -q --changelog package_name
dnf changelog package_name

dpkg-deb --fsys-tarfile package.deb | tar -xO ./usr/share/doc/package_name/changelog.Debian.gz | zless
zless /usr/share/doc/package_name/changelog.gz
zless /usr/share/doc/package_name/changelog.Debian.gz
apt-get changelog package_name
apt changelog package_name
```

## List files of package
```
rpm -qlp package.rpm
rpm2cpio package.rpm | cpio -t
dnf repoquery -l package

dpkg -c package.deb
dpkg -L package
apt-file list package
```

# パッケージを展開
rpm2cpio X.rpm | cpio -idm

# インストール済みパッケージ一覧を表示
rpm -qa                                           dpkg -l
                                                  apt list --installed
# リモートの全パッケージを表示
yum list                                          apt list
# リモートのグループの表示
yum group list

# パッケージの詳細情報を表示
                                                  dpkg -s tmux
                                                  dpkg -I tmux.deb
rpm -qi kernel                                    apt-cache show tmux
yum info kernel                                   apt info tmux

# 指定パスのファイルを提供しているインストール済みパッケージを出す
rpm -qf /usr/bin/screen
# このファイル名のファイルを提供するパッケージを検索 コマンド
                                                  dpkg -S screen
yum provides '*/tmux'                             apt-file search tmux

# パッケージを検索
yum search tmux                                   apt-cache search tmux
                                                  apt search tmux

# インストール済みパッケージファイル名を出力
rpm -q kernel

# パッケージ or ソース rpm をダウンロード
yumdownloader tmux                                apt download tmux
yumdownloader --source tmux
yum download tmux


# アップデート可能なパッケージの表示
                                                  apt-get update
yum check-update                                  apt list --upgradable
# 全部をアップデート
yum update                                        apt-get upgrade
                                                  apt full-upgrade

# インストール
rpm -i tmux.rpm                                   dpkg -i tmux.deb
rpm -U tmux.rpm                                   dpkg -iGE tmux.deb
rpm -F tmux.rpm
yum install tmux                                  apt-get install tmux
yum group install 'Virtualization Host'
                                                  apt-get dist-update

# アンインストール
rpm -e tmux.rpm                                   dpkg -r tmux
                                                  dpkg -P tmux

yum remove tmux                                   apt-get remove tmux
                                                  apt-get purge tmux
# インストールをシミュレート
                                                  apt-get install -s tmux
# このパッケージに依存するパッケージを表示
dnf repoquery -q --installed --whatrequires libdb apt-cache rdepends --installed tmux
                                                  apt-cache showpkg tmux
# このパッケージが依存するパッケージを表示
yum deplist tmux                                  apt-cache depends tmux
# ユーザがインストールしたパッケージを表示
yumdb search reason user                          apt-mark showmanual
                                                  apt list --installed | grep -F '[installed]'
# 依存関係のインストールの理由を表示
                                                  aptitude why libssl-dev
                                                  apt-cache rdepends --installed --recurse libssl-dev
# このパッケージのファイル一覧
dnf repoquery -l libdb


apt-get autoclean
apt-get autoremove

