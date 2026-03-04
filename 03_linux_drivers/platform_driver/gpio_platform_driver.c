/**
 * GPIO Platform Driver - Interview Practice
 *
 * Platform drivers are used for SoC-integrated peripherals that
 * are memory-mapped (not on an external bus like I2C/SPI).
 *
 * This example shows:
 * - platform_driver registration
 * - Device tree resource parsing (reg, interrupts, clocks, gpios)
 * - Memory-mapped I/O (ioremap)
 * - Interrupt handling
 * - sysfs interface
 *
 * Q: "When do you use a platform driver vs an I2C/SPI driver?"
 * A: Platform driver for SoC peripherals accessed via MMIO (GPIO, UART, timer).
 *    I2C/SPI drivers for external devices connected via those buses.
 */

#if 0  /* Enable when building against kernel headers */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/clk.h>
#include <linux/pm_runtime.h>

/* Register offsets */
#define GPIO_DATA       0x00
#define GPIO_DIR        0x04
#define GPIO_INT_EN     0x08
#define GPIO_INT_STATUS 0x0C

struct gpio_priv {
    void __iomem    *base;      /* ioremap'd register base */
    struct clk      *clk;       /* Peripheral clock */
    int              irq;       /* Interrupt number */
    spinlock_t       lock;      /* Protect register access */
    struct device   *dev;
};

/* ====================================================================
 * INTERRUPT HANDLER
 * ====================================================================
 *
 * Q: "What are the top-half and bottom-half of interrupt handling?"
 * A: Top-half (hardirq): runs in interrupt context, must be fast,
 *    can't sleep, should only acknowledge the interrupt and schedule work.
 *    Bottom-half (threaded/tasklet/workqueue): runs in process context,
 *    can sleep, does the actual work.
 */

/*
 * Top-half: acknowledge interrupt, check if it's ours.
 */
static irqreturn_t gpio_irq_handler(int irq, void *dev_id)
{
    struct gpio_priv *priv = dev_id;
    u32 status;

    /* TODO:
     * status = readl(priv->base + GPIO_INT_STATUS);
     * if (!status)
     *     return IRQ_NONE;  // Not our interrupt (shared IRQ)
     *
     * // Clear interrupt (write-1-to-clear)
     * writel(status, priv->base + GPIO_INT_STATUS);
     *
     * return IRQ_WAKE_THREAD;  // Schedule threaded handler
     */
    return IRQ_NONE;
}

/*
 * Bottom-half: runs in thread context, can sleep.
 */
static irqreturn_t gpio_irq_thread(int irq, void *dev_id)
{
    struct gpio_priv *priv = dev_id;

    /* TODO:
     * dev_info(priv->dev, "GPIO interrupt processed\n");
     * // Do actual work here: read data, notify userspace, etc.
     * return IRQ_HANDLED;
     */
    return IRQ_HANDLED;
}

/* ====================================================================
 * PROBE - Resource parsing from device tree
 * ==================================================================== */

static int gpio_plat_probe(struct platform_device *pdev)
{
    struct gpio_priv *priv;
    struct resource *res;
    int ret;

    /* TODO:
     *
     * 1. Allocate private data:
     *    priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
     *    if (!priv) return -ENOMEM;
     *    priv->dev = &pdev->dev;
     *    spin_lock_init(&priv->lock);
     *    platform_set_drvdata(pdev, priv);
     *
     * 2. Get and map register memory:
     *    // DT provides: reg = <0x40020000 0x1000>;
     *    priv->base = devm_platform_ioremap_resource(pdev, 0);
     *    if (IS_ERR(priv->base)) return PTR_ERR(priv->base);
     *
     * 3. Get clock (optional):
     *    priv->clk = devm_clk_get(&pdev->dev, NULL);
     *    if (IS_ERR(priv->clk)) return PTR_ERR(priv->clk);
     *    clk_prepare_enable(priv->clk);
     *
     * 4. Get and request IRQ:
     *    priv->irq = platform_get_irq(pdev, 0);
     *    if (priv->irq < 0) return priv->irq;
     *
     *    ret = devm_request_threaded_irq(&pdev->dev, priv->irq,
     *                                     gpio_irq_handler,
     *                                     gpio_irq_thread,
     *                                     IRQF_SHARED,
     *                                     "gpio-plat", priv);
     *    if (ret) return ret;
     *
     * 5. Read custom DT properties:
     *    u32 num_pins;
     *    of_property_read_u32(pdev->dev.of_node, "num-pins", &num_pins);
     *    bool has_pullup = of_property_read_bool(pdev->dev.of_node, "has-pullup");
     *
     * 6. Initialize hardware:
     *    writel(0x00, priv->base + GPIO_DIR);       // All inputs
     *    writel(0xFF, priv->base + GPIO_INT_EN);    // Enable all interrupts
     *
     * 7. dev_info(&pdev->dev, "GPIO platform driver probed\n");
     *    return 0;
     */
    return 0;
}

static int gpio_plat_remove(struct platform_device *pdev)
{
    struct gpio_priv *priv = platform_get_drvdata(pdev);

    /* TODO:
     * writel(0, priv->base + GPIO_INT_EN);  // Disable interrupts
     * clk_disable_unprepare(priv->clk);
     * dev_info(&pdev->dev, "GPIO platform driver removed\n");
     */
    return 0;
}

/* ====================================================================
 * MATCHING & REGISTRATION
 * ==================================================================== */

static const struct of_device_id gpio_plat_of_match[] = {
    { .compatible = "vendor,soc-gpio" },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, gpio_plat_of_match);

static struct platform_driver gpio_plat_driver = {
    .probe  = gpio_plat_probe,
    .remove = gpio_plat_remove,
    .driver = {
        .name           = "soc-gpio",
        .of_match_table = gpio_plat_of_match,
    },
};

module_platform_driver(gpio_plat_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("GPIO platform driver example");

#endif /* kernel build guard */

/*
 * ====================================================================
 * INTERVIEW QUICK REFERENCE
 * ====================================================================
 *
 * Q: What is ioremap and why is it needed?
 * A: Maps physical hardware addresses into kernel virtual address space.
 *    The kernel uses virtual memory; hardware registers have physical addresses.
 *    ioremap creates a mapping so the kernel can access them.
 *    Use readl/writel (not direct pointer dereference) for proper barriers.
 *
 * Q: readl/writel vs ioread32/iowrite32?
 * A: readl/writel: for MMIO registers. Include memory barriers.
 *    ioread32/iowrite32: generic, works for both MMIO and port I/O.
 *    __raw_readl/__raw_writel: no endian conversion, no barriers (rarely used).
 *
 * Q: What is the difference between devm_request_irq and request_irq?
 * A: devm_ version auto-frees on device remove. Non-devm requires free_irq().
 *
 * Q: What is request_threaded_irq?
 * A: Registers both a hard IRQ handler (top-half) and a threaded handler
 *    (bottom-half). Top-half runs in interrupt context (fast, no sleeping).
 *    Threaded handler runs in kernel thread context (can sleep).
 *
 * Q: How do you read DT properties in a driver?
 * A: of_property_read_u32(node, "prop-name", &val);
 *    of_property_read_string(node, "prop-name", &str);
 *    of_property_read_bool(node, "prop-name");
 *    of_property_read_u32_array(node, "prop-name", arr, count);
 *
 * Q: What is devm_platform_ioremap_resource?
 * A: Combines platform_get_resource + devm_ioremap_resource.
 *    Gets the "reg" resource from DT and maps it. Auto-unmaps on remove.
 */
