
mkdir -p mnt/boot/

sudo losetup -fP disk.img

sudo losetup -j disk.img

sudo mount /dev/loop23p1 mnt

sudo cp myos.elf mnt/boot/

sudo umount mnt

sudo losetup -d /dev/loop23

make run
