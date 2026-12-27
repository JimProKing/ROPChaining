# ROP chaining lab environment
#
# Debian 11.0 exactly as released (Aug 2021): gcc 10.2.1, glibc 2.31-13, gdb 10.1, Python 2.7,
# plus gdb-peda. Every PC that builds this image gets the same compiler and the same libc,
# so the addresses match the ones shown in the lab manual.
#
# The package set is pinned to a snapshot.debian.org date on purpose. Later glibc security
# updates for Debian 11 (2.31-13+deb11u11 and newer) move exit() to an address that ends in
# 0x00, and a NULL byte cannot be passed to the vulnerable program through argv.
FROM debian:11.0

ENV DEBIAN_FRONTEND=noninteractive LANG=C.UTF-8

RUN printf '%s\n' \
      'deb [check-valid-until=no] http://snapshot.debian.org/archive/debian/20210820T000000Z bullseye main' \
      'deb [check-valid-until=no] http://snapshot.debian.org/archive/debian-security/20210820T000000Z bullseye-security main' \
      > /etc/apt/sources.list \
 && apt-get update \
 && apt-get install -y --no-install-recommends \
      gcc gcc-multilib gdb python2 python-is-python2 nano vim-tiny file less \
 && rm -rf /var/lib/apt/lists/*

# gdb-peda (https://github.com/longld/peda), the gdb front-end used in this lab.
# clearscr off: keep the program's earlier output on screen instead of clearing it at every stop.
# autosave off: do not leave peda-session-*.txt files in the work folder.
ADD https://github.com/longld/peda/archive/refs/heads/master.tar.gz /tmp/peda.tar.gz
RUN mkdir /root/peda \
 && tar xzf /tmp/peda.tar.gz -C /root/peda --strip-components=1 \
 && rm /tmp/peda.tar.gz \
 && printf '%s\n' \
      'source ~/peda/peda.py' \
      'python config.Option.set("clearscr", "off"); config.Option.set("autosave", "off")' \
      > /root/.gdbinit

WORKDIR /root/labs/rop1
CMD ["bash"]
