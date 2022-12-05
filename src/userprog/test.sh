make
cd build/
pintos --qemu --disk=filesys.dsk -- -f -q
pintos --qemu --disk=filesys.dsk -p ../../examples/echo -a echo -- -q
pintos --qemu --disk=filesys.dsk -- run 'echo x'
cd ../
