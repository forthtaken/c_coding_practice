/**
 * Linux Kernel API Cheatsheet - Interview Quick Reference
 *
 * Common kernel APIs that come up in BSP/driver interviews.
 * This file is for STUDY — not meant to be compiled standalone.
 */

#if 0

/* ====================================================================
 * 1. MEMORY ALLOCATION
 * ==================================================================== */

/* Kernel heap allocation */
void *kmalloc(size_t size, gfp_t flags);       /* May return uninitialized memory */
void *kzalloc(size_t size, gfp_t flags);        /* Zero-initialized */
void *kcalloc(size_t n, size_t size, gfp_t flags); /* Array allocation */
void  kfree(void *ptr);

/* Device-managed (auto-freed on device remove) */
void *devm_kzalloc(struct device *dev, size_t size, gfp_t flags);
void *devm_kcalloc(struct device *dev, size_t n, size_t size, gfp_t flags);

/* GFP flags:
 * GFP_KERNEL  - normal allocation, may sleep (use in process context)
 * GFP_ATOMIC  - cannot sleep (use in interrupt context, spinlock held)
 * GFP_DMA     - for DMA-capable memory
 *
 * Q: "When do you use GFP_KERNEL vs GFP_ATOMIC?"
 * A: GFP_KERNEL in process context (probe, ioctl, workqueue).
 *    GFP_ATOMIC in interrupt context or when holding a spinlock.
 *    GFP_KERNEL can sleep to free pages; GFP_ATOMIC will fail if no pages available.
 */

/* Page allocation (for larger allocations) */
unsigned long __get_free_pages(gfp_t flags, unsigned int order);
void free_pages(unsigned long addr, unsigned int order);

/* Vmalloc (for very large, non-contiguous allocations) */
void *vmalloc(unsigned long size);     /* Virtually contiguous, not physically */
void  vfree(void *addr);

/* ====================================================================
 * 2. SYNCHRONIZATION PRIMITIVES
 * ==================================================================== */

/* --- Mutex (sleeping lock, process context only) --- */
struct mutex lock;
mutex_init(&lock);
mutex_lock(&lock);          /* Acquires or sleeps */
mutex_trylock(&lock);       /* Returns 1 if acquired, 0 if not */
mutex_unlock(&lock);

/* --- Spinlock (busy-wait, can use in interrupt context) --- */
spinlock_t lock;
spin_lock_init(&lock);
spin_lock(&lock);           /* Disables preemption */
spin_unlock(&lock);
spin_lock_irqsave(&lock, flags);    /* Also disables interrupts */
spin_unlock_irqrestore(&lock, flags);

/*
 * Q: "When do you use mutex vs spinlock?"
 * A: Mutex: when critical section may sleep (I/O, memory allocation)
 *    Spinlock: when in interrupt context or critical section is very short
 *    Rule: Never sleep while holding a spinlock!
 */

/* --- Semaphore --- */
struct semaphore sem;
sema_init(&sem, count);
down(&sem);                 /* Acquire (decrements, sleeps if 0) */
up(&sem);                   /* Release (increments) */

/* --- RW Lock --- */
rwlock_t lock;
read_lock(&lock);           /* Multiple readers OK */
read_unlock(&lock);
write_lock(&lock);          /* Exclusive */
write_unlock(&lock);

/* --- Atomic operations --- */
atomic_t counter = ATOMIC_INIT(0);
atomic_inc(&counter);
atomic_dec(&counter);
atomic_read(&counter);
atomic_set(&counter, val);
atomic_add_return(val, &counter);

/* --- Completion (one-shot signaling) --- */
struct completion done;
init_completion(&done);
wait_for_completion(&done);              /* Sleep until signaled */
wait_for_completion_timeout(&done, jiffies);
complete(&done);                         /* Wake one waiter */
complete_all(&done);                     /* Wake all waiters */

/* ====================================================================
 * 3. WORK DEFERRAL (bottom-half mechanisms)
 * ==================================================================== */

/* --- Workqueue (most common, runs in kernel thread context) --- */
struct work_struct work;
INIT_WORK(&work, work_handler_fn);
schedule_work(&work);                    /* Queue on system workqueue */
cancel_work_sync(&work);                 /* Cancel and wait */

/* Delayed work */
struct delayed_work dwork;
INIT_DELAYED_WORK(&dwork, handler_fn);
schedule_delayed_work(&dwork, msecs_to_jiffies(100));

/* --- Tasklet (runs in softirq context, no sleeping) --- */
struct tasklet_struct tl;
tasklet_init(&tl, handler_fn, data);
tasklet_schedule(&tl);

/* --- Timer --- */
struct timer_list timer;
timer_setup(&timer, callback, 0);
mod_timer(&timer, jiffies + msecs_to_jiffies(1000));
del_timer_sync(&timer);

/*
 * Q: "What is the difference between workqueue, tasklet, and timer?"
 * A: Workqueue: runs in process context, CAN sleep. Best for most tasks.
 *    Tasklet: runs in softirq context, CANNOT sleep. For fast, simple work.
 *    Timer: fires after a delay. Cannot sleep. For periodic/delayed actions.
 */

/* ====================================================================
 * 4. WAIT QUEUES (sleeping until condition met)
 * ==================================================================== */

wait_queue_head_t wq;
init_waitqueue_head(&wq);

/* Sleep until condition is true */
wait_event(wq, condition);
wait_event_interruptible(wq, condition);     /* Can be woken by signal */
wait_event_timeout(wq, condition, timeout);

/* Wake up waiters */
wake_up(&wq);                /* Wake one waiter */
wake_up_all(&wq);            /* Wake all */
wake_up_interruptible(&wq);

/* ====================================================================
 * 5. LINKED LISTS (kernel's intrusive list)
 * ==================================================================== */

struct list_head {
    struct list_head *next, *prev;
};

/* Usage pattern: embed list_head in your struct */
struct my_device {
    int id;
    struct list_head list;   /* Embedded list node */
};

LIST_HEAD(device_list);      /* Define and initialize head */
INIT_LIST_HEAD(&head);       /* Initialize dynamically */
list_add(&entry->list, &device_list);       /* Add at head */
list_add_tail(&entry->list, &device_list);  /* Add at tail */
list_del(&entry->list);                     /* Remove */
list_empty(&device_list);                   /* Check if empty */

/* Iterate (use _safe variant when deleting during iteration) */
list_for_each_entry(pos, &device_list, list) { /* ... */ }
list_for_each_entry_safe(pos, tmp, &device_list, list) { /* ... */ }

/* Get containing struct from list_head pointer */
struct my_device *dev = container_of(ptr, struct my_device, list);
/* Or use: list_entry(ptr, struct my_device, list); */

/* ====================================================================
 * 6. KERNEL PRINTING & DEBUGGING
 * ==================================================================== */

printk(KERN_INFO "Message\n");        /* Old style */
pr_info("Message\n");                 /* Preferred (file-level) */
pr_err("Error: %d\n", ret);
pr_warn("Warning\n");
pr_debug("Debug\n");                  /* Only if DEBUG defined or dynamic debug */

dev_info(dev, "Message\n");           /* Device-level (includes device name) */
dev_err(dev, "Error: %d\n", ret);
dev_warn(dev, "Warning\n");
dev_dbg(dev, "Debug\n");

/* ====================================================================
 * 7. ERROR HANDLING PATTERNS
 * ==================================================================== */

/* ERR_PTR / PTR_ERR / IS_ERR pattern */
struct clk *clk = clk_get(dev, "bus");
if (IS_ERR(clk)) {
    int err = PTR_ERR(clk);  /* Extract error code */
    return err;
}

/* Goto cleanup pattern (standard in kernel) */
static int my_probe(struct platform_device *pdev)
{
    int ret;

    ret = step_1();
    if (ret) goto err_1;

    ret = step_2();
    if (ret) goto err_2;

    ret = step_3();
    if (ret) goto err_3;

    return 0;

err_3:  undo_step_2();
err_2:  undo_step_1();
err_1:  return ret;
}

#endif /* study-only guard */
