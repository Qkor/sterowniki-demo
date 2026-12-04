#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
// #include <linux/mutex.h>
#include <linux/device.h>
#include <linux/uaccess.h>

static int cnt=0;
// static DEFINE_MUTEX(counter_mutex);

static struct class *demo_class;
static struct device *demo_device;

static int major;

static ssize_t my_read(struct file *filp, char __user *user_buf, size_t len, loff_t *off){
    char buf[32];
    int tmp;
    int size;

    // mutex_lock(&counter_mutex);
    tmp = cnt;
    // mutex_unlock(&counter_mutex);

    size = snprintf(buf, sizeof(buf), "%d\n", tmp);

    return simple_read_from_buffer(
        user_buf, len, off, buf, size
    );
}

static ssize_t my_write(struct file *filp, const char __user *user_buf, size_t len, loff_t *off){
    // mutex_lock(&counter_mutex);
    cnt++;
    // mutex_unlock(&counter_mutex);
    return len;
}

static struct file_operations fops = {
    .owner = THIS_MODULE,
	.read = my_read,
    .write = my_write
};

static char *demo_devnode(const struct device *dev, umode_t *mode){
    if (mode)
        *mode = 0666;
    return NULL;
}

static int __init my_init(void)
{
    major = register_chrdev(0, "demo_mutex", &fops);

    if (major < 0) {
        pr_err("demo_mutex - error registering chrdev\n");
        return major;
    }

    demo_class = class_create("demo_class");

    if (IS_ERR(demo_class)) {
        unregister_chrdev(major, "demo_mutex");
        return PTR_ERR(demo_class);
    }

    demo_class->devnode = demo_devnode;

    demo_device = device_create(demo_class, NULL, MKDEV(major, 0), NULL, "demo_mutex");

    if (IS_ERR(demo_device)) {
        class_destroy(demo_class);
        unregister_chrdev(major, "demo_mutex");
        return PTR_ERR(demo_device);
    }

    return 0;
}

static void __exit my_exit(void){
    device_destroy(demo_class, MKDEV(major, 0));
    class_destroy(demo_class);
    unregister_chrdev(major, "demo_mutex");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("JK");
