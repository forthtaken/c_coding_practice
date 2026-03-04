/**
 * Userspace test program for simple_chardev
 *
 * This demonstrates how a userspace application interacts with a
 * character device driver. Even if you can't build the kernel module,
 * understanding this userspace side is important for interviews.
 *
 * Usage (if the kernel module were loaded):
 *   gcc -Wall -o test_chardev test_chardev_userspace.c
 *   sudo insmod simple_chardev.ko
 *   ./test_chardev
 *   sudo rmmod simple_chardev
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>

/* Must match the kernel driver definitions */
#define SIMPLE_IOC_MAGIC   'S'
#define SIMPLE_IOC_RESET   _IO(SIMPLE_IOC_MAGIC, 0)
#define SIMPLE_IOC_GETSIZE _IOR(SIMPLE_IOC_MAGIC, 1, int)

#define DEVICE_PATH "/dev/simple_chardev"

int main(void)
{
    int fd;
    char write_buf[] = "Hello from userspace!";
    char read_buf[256] = {0};
    int data_size;
    ssize_t ret;

    printf("=== Character Device Driver Test ===\n\n");

    /* Step 1: Open the device */
    printf("1. Opening %s...\n", DEVICE_PATH);
    fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("   Failed to open device");
        printf("   (This is expected if the kernel module is not loaded)\n");
        printf("   Demonstrating the userspace API regardless:\n\n");

        /* Show what the calls would look like */
        printf("   fd = open(\"%s\", O_RDWR);\n", DEVICE_PATH);
        printf("   write(fd, data, len);\n");
        printf("   lseek(fd, 0, SEEK_SET);\n");
        printf("   read(fd, buf, sizeof(buf));\n");
        printf("   ioctl(fd, SIMPLE_IOC_GETSIZE, &size);\n");
        printf("   ioctl(fd, SIMPLE_IOC_RESET);\n");
        printf("   close(fd);\n");
        return 0;
    }

    /* Step 2: Write data to the device */
    printf("2. Writing: \"%s\"\n", write_buf);
    ret = write(fd, write_buf, strlen(write_buf));
    if (ret < 0) {
        perror("   Write failed");
        goto cleanup;
    }
    printf("   Wrote %zd bytes\n", ret);

    /* Step 3: Get data size via ioctl */
    printf("3. Getting data size via ioctl...\n");
    if (ioctl(fd, SIMPLE_IOC_GETSIZE, &data_size) < 0) {
        perror("   ioctl GETSIZE failed");
        goto cleanup;
    }
    printf("   Data size: %d bytes\n", data_size);

    /* Step 4: Seek back to beginning and read */
    printf("4. Reading back data...\n");
    lseek(fd, 0, SEEK_SET);
    ret = read(fd, read_buf, sizeof(read_buf) - 1);
    if (ret < 0) {
        perror("   Read failed");
        goto cleanup;
    }
    read_buf[ret] = '\0';
    printf("   Read %zd bytes: \"%s\"\n", ret, read_buf);

    /* Step 5: Verify data integrity */
    printf("5. Verifying data...\n");
    if (strcmp(write_buf, read_buf) == 0)
        printf("   PASS: Data matches!\n");
    else
        printf("   FAIL: Data mismatch!\n");

    /* Step 6: Reset via ioctl */
    printf("6. Resetting buffer via ioctl...\n");
    if (ioctl(fd, SIMPLE_IOC_RESET) < 0) {
        perror("   ioctl RESET failed");
        goto cleanup;
    }

    /* Verify reset */
    ioctl(fd, SIMPLE_IOC_GETSIZE, &data_size);
    printf("   Data size after reset: %d\n", data_size);

cleanup:
    /* Step 7: Close the device */
    printf("7. Closing device.\n");
    close(fd);

    printf("\nDone.\n");
    return 0;
}
