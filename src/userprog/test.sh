make
cd build/
pintos --qemu --disk=filesys.dsk -- -f -q
clear
#
make tests/userprog/args-none.result SIMULATOR=--qemu
make tests/userprog/args-single.result SIMULATOR=--qemu
make tests/userprog/args-multiple.result SIMULATOR=--qemu
make tests/userprog/args-many.result SIMULATOR=--qemu
make tests/userprog/args-dbl-space.result SIMULATOR=--qemu
#
cd ../

# pintos --qemu --disk=filesys.dsk -p ../../examples/ls -a ls -- -q
# pintos --qemu --disk=filesys.dsk -- -q run 'ls -l foo bar'

# pintos --qemu --disk=filesys.dsk -p ../../examples/echo -a echo -- -q
# pintos --qemu --disk=filesys.dsk -- run 'echo avadacedavra'