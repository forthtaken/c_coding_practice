/**
 * Simple Character Device Driver - Interview Practice
 *
 * This is the #1 most asked kernel driver interview question:
 * "Write a basic character device driver."
 *
 * This driver creates /dev/simple_chardev that:
 * - Stores data written to it in a kernel buffer
 * - Returns that data when read
 * - Supports ioctl to reset the buffer or get buffer size
 *
 * Build: Requires kernel headers. See Kbuild and the Makefile in this directory.
 *        On a development machine, you can study the code without building.
 *
 * Key concepts tested:
 * - file_operations struct
 * - module_init / module_exit
 * - cdev and device registration
 * - copy_to_user / copy_from_user
 * - ioctl handling
 * - Mutex for concurrent access
 * - Error handling with goto cleanup pattern
 *
 * Interview flow:
 * 1. Explain the overall structure
 * 2. Write the init function (registration sequence)
 * 3. Write open/release
 * 4. Write read/write with copy_to_user/copy_from_user
 * 5. Write ioctl
 * 6. Explain cleanup and error handling
 */

/* ---- Includes ----
 * In a real driver these would be kernel headers.
 * We include them commented for study purposes.
 */
#if 0  /* Enable when building against kernel headers */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/slab.h>

#endif

/*
 * ====================================================================
 * IOCTL DEFINITIONS (shared between kernel and user space)
 * ====================================================================
 *
 * Convention: _IO, _IOR, _IOW, _IOWR macros
 * - _IO(type, nr)           - no data transfer
 * - _IOR(type, nr, size)    - read from kernel
 * - _IOW(type, nr, size)    - write to kernel
 * - _IOWR(type, nr, size)   - read and write
 *
 * 'S' is the magic number (unique per driver)
 */
#define SIMPLE_IOC_MAGIC  'S'
#define SIMPLE_IOC_RESET  _IO(SIMPLE_IOC_MAGIC, 0)       /* Reset buffer */
#define SIMPLE_IOC_GETSIZE _IOR(SIMPLE_IOC_MAGIC, 1, int) /* Get data size */
#define SIMPLE_IOC_SETSIZE _IOW(SIMPLE_IOC_MAGIC, 2, int) /* Set buffer capacity */

/*
 * ====================================================================
 * DRIVER DATA STRUCTURES
 * ====================================================================
 */

#define DEVICE_NAME    "simple_chardev"
#define CLASS_NAME     "simple_class"
#define BUF_SIZE       4096

#if 0  /* Enable when building against kernel headers */

struct simple_dev {
    struct cdev    cdev;        /* Character device structure */
    struct class  *dev_class;   /* Device class */
    struct device *device;      /* Device instance */
    dev_t          devno;       /* Major:minor number */

    struct mutex   lock;        /* Protect buffer access */
    char          *buffer;      /* Data buffer */
    size_t         buf_size;    /* Buffer capacity */
    size_t         data_len;    /* Current data length */
};

static struct simple_dev *sdev;

/*
 * ====================================================================
 * FILE OPERATIONS
 * ====================================================================
 */

/*
 * TODO: Implement open
 *
 * Called when user does: int fd = open("/dev/simple_chardev", O_RDWR);
 *
 * Typical implementation:
 * 1. Get device struct from inode (container_of on inode->i_cdev)
 * 2. Store in filp->private_data for use in read/write/ioctl
 * 3. Return 0
 */
static int simple_open(struct inode *inode, struct file *filp)
{
    struct simple_dev *dev;

    /* TODO:
     * dev = container_of(inode->i_cdev, struct simple_dev, cdev);
     * filp->private_data = dev;
     * pr_info("simple_chardev: opened\n");
     * return 0;
     */
    return 0;
}

/*
 * TODO: Implement release (close)
 *
 * Called when user does: close(fd);
 * Often a no-op for simple drivers.
 */
static int simple_release(struct inode *inode, struct file *filp)
{
    /* TODO:
     * pr_info("simple_chardev: closed\n");
     * return 0;
     */
    return 0;
}

/*
 * TODO: Implement read
 *
 * Called when user does: read(fd, buf, count);
 *
 * Critical points:
 * - MUST use copy_to_user() to transfer data to userspace
 * - Never dereference user pointers directly (security + page faults)
 * - Handle partial reads (return number of bytes actually copied)
 * - Update *f_pos (file position)
 * - Return 0 at EOF
 */
static ssize_t simple_read(struct file *filp, char __user *buf,
                           size_t count, loff_t *f_pos)
{
    struct simple_dev *dev = filp->private_data;
    ssize_t retval = 0;

    /* TODO:
     * 1. mutex_lock(&dev->lock);
     *
     * 2. If *f_pos >= dev->data_len, goto out (EOF, retval = 0)
     *
     * 3. Clamp count: if (*f_pos + count > dev->data_len)
     *        count = dev->data_len - *f_pos;
     *
     * 4. Copy to user:
     *    if (copy_to_user(buf, dev->buffer + *f_pos, count)) {
     *        retval = -EFAULT;  // Bad address
     *        goto out;
     *    }
     *
     * 5. *f_pos += count;
     *    retval = count;
     *
     * out:
     *    mutex_unlock(&dev->lock);
     *    return retval;
     */
    return retval;
}

/*
 * TODO: Implement write
 *
 * Called when user does: write(fd, data, len);
 *
 * Critical points:
 * - MUST use copy_from_user() to read data from userspace
 * - Check buffer boundaries
 * - Return -ENOSPC if buffer full
 * - Return -EFAULT if copy_from_user fails
 */
static ssize_t simple_write(struct file *filp, const char __user *buf,
                            size_t count, loff_t *f_pos)
{
    struct simple_dev *dev = filp->private_data;
    ssize_t retval = 0;

    /* TODO:
     * 1. mutex_lock(&dev->lock);
     *
     * 2. Check space: if (*f_pos + count > dev->buf_size)
     *        count = dev->buf_size - *f_pos;
     *    if (count == 0) { retval = -ENOSPC; goto out; }
     *
     * 3. Copy from user:
     *    if (copy_from_user(dev->buffer + *f_pos, buf, count)) {
     *        retval = -EFAULT;
     *        goto out;
     *    }
     *
     * 4. *f_pos += count;
     *    if (*f_pos > dev->data_len)
     *        dev->data_len = *f_pos;
     *    retval = count;
     *
     * out:
     *    mutex_unlock(&dev->lock);
     *    return retval;
     */
    return retval;
}

/*
 * TODO: Implement ioctl
 *
 * Called when user does: ioctl(fd, SIMPLE_IOC_RESET, ...);
 *
 * Must validate the command number and handle each case.
 */
static long simple_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    struct simple_dev *dev = filp->private_data;
    int retval = 0;
    int tmp;

    /* TODO:
     * 1. Validate magic number:
     *    if (_IOC_TYPE(cmd) != SIMPLE_IOC_MAGIC) return -ENOTTY;
     *
     * 2. Switch on command:
     *    case SIMPLE_IOC_RESET:
     *        mutex_lock(&dev->lock);
     *        memset(dev->buffer, 0, dev->buf_size);
     *        dev->data_len = 0;
     *        mutex_unlock(&dev->lock);
     *        break;
     *
     *    case SIMPLE_IOC_GETSIZE:
     *        mutex_lock(&dev->lock);
     *        tmp = dev->data_len;
     *        mutex_unlock(&dev->lock);
     *        if (copy_to_user((int __user *)arg, &tmp, sizeof(tmp)))
     *            retval = -EFAULT;
     *        break;
     *
     *    default:
     *        retval = -ENOTTY;  // Inappropriate ioctl for device
     */
    return retval;
}

/*
 * File operations structure - the heart of a character driver.
 * Each function pointer maps to a system call.
 */
static const struct file_operations simple_fops = {
    .owner          = THIS_MODULE,
    .open           = simple_open,
    .release        = simple_release,
    .read           = simple_read,
    .write          = simple_write,
    .unlocked_ioctl = simple_ioctl,
};

/*
 * ====================================================================
 * MODULE INIT / EXIT
 * ====================================================================
 *
 * The init function is the most important part to know for interviews.
 * The registration sequence and error-handling pattern come up constantly.
 */

/*
 * TODO: Implement module init
 *
 * Registration sequence:
 * 1. alloc_chrdev_region() - get major:minor number
 * 2. cdev_init() + cdev_add() - register char device
 * 3. class_create() - create device class in /sys/class
 * 4. device_create() - create device node /dev/xxx
 *
 * Error handling: Use the goto-cleanup pattern (very common in kernel code)
 */
static int __init simple_init(void)
{
    int ret;

    /* TODO:
     * 1. Allocate device struct:
     *    sdev = kzalloc(sizeof(*sdev), GFP_KERNEL);
     *    if (!sdev) return -ENOMEM;
     *
     * 2. Allocate buffer:
     *    sdev->buffer = kzalloc(BUF_SIZE, GFP_KERNEL);
     *    if (!sdev->buffer) { ret = -ENOMEM; goto err_buf; }
     *    sdev->buf_size = BUF_SIZE;
     *
     * 3. Initialize mutex:
     *    mutex_init(&sdev->lock);
     *
     * 4. Get device number:
     *    ret = alloc_chrdev_region(&sdev->devno, 0, 1, DEVICE_NAME);
     *    if (ret < 0) goto err_region;
     *
     * 5. Initialize and add cdev:
     *    cdev_init(&sdev->cdev, &simple_fops);
     *    sdev->cdev.owner = THIS_MODULE;
     *    ret = cdev_add(&sdev->cdev, sdev->devno, 1);
     *    if (ret) goto err_cdev;
     *
     * 6. Create class:
     *    sdev->dev_class = class_create(THIS_MODULE, CLASS_NAME);
     *    if (IS_ERR(sdev->dev_class)) { ret = PTR_ERR(sdev->dev_class); goto err_class; }
     *
     * 7. Create device:
     *    sdev->device = device_create(sdev->dev_class, NULL, sdev->devno, NULL, DEVICE_NAME);
     *    if (IS_ERR(sdev->device)) { ret = PTR_ERR(sdev->device); goto err_device; }
     *
     * 8. pr_info("simple_chardev: registered with major %d\n", MAJOR(sdev->devno));
     *    return 0;
     *
     * Error cleanup (reverse order):
     * err_device:  class_destroy(sdev->dev_class);
     * err_class:   cdev_del(&sdev->cdev);
     * err_cdev:    unregister_chrdev_region(sdev->devno, 1);
     * err_region:  kfree(sdev->buffer);
     * err_buf:     kfree(sdev);
     *              return ret;
     */
    return 0;
}

/*
 * TODO: Implement module exit
 *
 * Cleanup in reverse order of init.
 */
static void __exit simple_exit(void)
{
    /* TODO:
     * device_destroy(sdev->dev_class, sdev->devno);
     * class_destroy(sdev->dev_class);
     * cdev_del(&sdev->cdev);
     * unregister_chrdev_region(sdev->devno, 1);
     * kfree(sdev->buffer);
     * kfree(sdev);
     * pr_info("simple_chardev: unregistered\n");
     */
}

module_init(simple_init);
module_exit(simple_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Interview Practice");
MODULE_DESCRIPTION("Simple character device driver");

#endif /* kernel build guard */

/*
 * ====================================================================
 * INTERVIEW QUICK REFERENCE
 * ====================================================================
 *
 * Q: What is the difference between character and block devices?
 * A: Character devices transfer data byte-by-byte (serial, terminal, sensor).
 *    Block devices transfer data in fixed-size blocks (disk, flash).
 *
 * Q: What is major and minor number?
 * A: Major identifies the driver, minor identifies the specific device instance.
 *
 * Q: Why use copy_to_user/copy_from_user instead of memcpy?
 * A: 1. User addresses may be invalid or swapped out (page faults)
 *    2. Security: validates the user pointer
 *    3. Architecture-specific handling (memory domains on ARM)
 *
 * Q: What happens if you don't use mutex in read/write?
 * A: Data corruption when multiple processes read/write simultaneously.
 *    Race condition between buffer pointer update and data copy.
 *
 * Q: Explain the goto error handling pattern.
 * A: Resources are freed in reverse order of allocation.
 *    Each label undoes one step, then falls through to the next.
 *    This prevents resource leaks and is the standard kernel pattern.
 *
 * Q: What does __init and __exit mean?
 * A: __init marks code that can be freed after module loads.
 *    __exit marks code that can be omitted if module is built-in (not loadable).
 *
 * Q: What is THIS_MODULE?
 * A: Pointer to the current module's struct module. Used for reference counting
 *    to prevent unloading while the device is in use.
 */
