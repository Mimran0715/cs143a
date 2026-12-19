echo + target remote localhost:1234\n
target remote localhost:1234

echo + symbol-file kernel\n
symbol-file build/kernel.bin
add-auto-load-safe-path /home/aburtsev/projects/cs143a/hw4/.gdbinit
