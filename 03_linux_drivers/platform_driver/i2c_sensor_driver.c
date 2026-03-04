/**
 * I2C Sensor Platform Driver - Interview Practice
 *
 * A realistic example of what a BSP engineer writes day-to-day:
 * an I2C sensor driver that integrates with the kernel subsystems.
 *
 * This covers:
 * - Platform driver / I2C client driver structure
 * - Device tree matching (of_match_table)
 * - probe() / remove() lifecycle
 * - I2C read/write operations
 * - sysfs attributes for userspace access
 * - Power management (suspend/resume)
 * - IIO (Industrial I/O) subsystem basics
 *
 * Interview questions:
 * - "Walk me through what happens when a driver's probe() is called."
 * - "How does the kernel match a driver to a device?"
 * - "Write a simple I2C driver that reads a sensor register."
 */

#if 0  /* Enable when building against kernel headers */

#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/regmap.h>
#include <linux/delay.h>
#include <linux/pm.h>

/* ====================================================================
 * REGISTER DEFINITIONS (typical for a temperature sensor)
 * ==================================================================== */

#define SENSOR_REG_CHIP_ID      0x00
#define SENSOR_REG_CONFIG       0x01
#define SENSOR_REG_TEMP_MSB     0x02
#define SENSOR_REG_TEMP_LSB     0x03
#define SENSOR_REG_STATUS       0x04

#define SENSOR_CHIP_ID_VALUE    0x5A
#define SENSOR_CONFIG_ENABLE    BIT(0)
#define SENSOR_CONFIG_CONT      BIT(1)   /* Continuous mode */
#define SENSOR_STATUS_READY     BIT(0)

/* ====================================================================
 * DRIVER PRIVATE DATA
 * ==================================================================== */

struct sensor_data {
    struct i2c_client *client;
    struct regmap     *regmap;
    struct mutex       lock;
    bool               enabled;
};

/* ====================================================================
 * REGMAP CONFIGURATION
 * ====================================================================
 *
 * regmap abstracts register I/O, providing:
 * - Caching for read-only registers
 * - Locking for concurrent access
 * - Support for I2C, SPI, MMIO backends
 *
 * Q: Why use regmap instead of raw i2c_smbus calls?
 * A: 1. Abstraction (same API for I2C/SPI)
 *    2. Register caching (reduces bus traffic)
 *    3. Built-in locking
 *    4. Range checking
 */
static const struct regmap_config sensor_regmap_config = {
    .reg_bits    = 8,
    .val_bits    = 8,
    .max_register = SENSOR_REG_STATUS,
    .cache_type   = REGCACHE_RBTREE,
};

/* ====================================================================
 * I2C OPERATIONS (low-level, for understanding)
 * ====================================================================
 *
 * Even though regmap is preferred, you should know the raw I2C APIs:
 */

/*
 * Read one register using SMBus API.
 * i2c_smbus_read_byte_data() sends: [START][ADDR+W][REG][RESTART][ADDR+R][DATA][STOP]
 */
static int sensor_read_reg_raw(struct i2c_client *client, u8 reg, u8 *val)
{
    int ret = i2c_smbus_read_byte_data(client, reg);
    if (ret < 0)
        return ret;
    *val = ret & 0xFF;
    return 0;
}

/*
 * Write one register using SMBus API.
 * i2c_smbus_write_byte_data() sends: [START][ADDR+W][REG][DATA][STOP]
 */
static int sensor_write_reg_raw(struct i2c_client *client, u8 reg, u8 val)
{
    return i2c_smbus_write_byte_data(client, reg, val);
}

/* ====================================================================
 * SYSFS ATTRIBUTES
 * ====================================================================
 *
 * sysfs provides a filesystem interface for userspace to interact
 * with kernel drivers. Each attribute appears as a file under
 * /sys/bus/i2c/devices/<addr>/
 *
 * Example: cat /sys/bus/i2c/devices/1-0048/temperature
 */

/*
 * TODO: Implement sysfs show function for temperature reading
 *
 * This is called when userspace reads the "temperature" sysfs file.
 * Should read the sensor's temperature registers and format as a string.
 */
static ssize_t temperature_show(struct device *dev,
                                struct device_attribute *attr, char *buf)
{
    struct sensor_data *data = dev_get_drvdata(dev);
    unsigned int msb, lsb;
    int temp_raw;
    int ret;

    /* TODO:
     * mutex_lock(&data->lock);
     *
     * ret = regmap_read(data->regmap, SENSOR_REG_TEMP_MSB, &msb);
     * if (ret) goto out;
     *
     * ret = regmap_read(data->regmap, SENSOR_REG_TEMP_LSB, &lsb);
     * if (ret) goto out;
     *
     * temp_raw = (msb << 8) | lsb;
     * // Convert: temp_raw is in 1/256 degree C units
     * ret = sysfs_emit(buf, "%d.%02d\n", temp_raw / 256,
     *                  (temp_raw % 256) * 100 / 256);
     *
     * out:
     *     mutex_unlock(&data->lock);
     *     return ret;
     */
    return 0;
}

static ssize_t enable_store(struct device *dev,
                            struct device_attribute *attr,
                            const char *buf, size_t count)
{
    struct sensor_data *data = dev_get_drvdata(dev);
    bool enable;
    int ret;

    /* TODO:
     * ret = kstrtobool(buf, &enable);
     * if (ret) return ret;
     *
     * mutex_lock(&data->lock);
     * if (enable)
     *     ret = regmap_update_bits(data->regmap, SENSOR_REG_CONFIG,
     *                              SENSOR_CONFIG_ENABLE, SENSOR_CONFIG_ENABLE);
     * else
     *     ret = regmap_update_bits(data->regmap, SENSOR_REG_CONFIG,
     *                              SENSOR_CONFIG_ENABLE, 0);
     * data->enabled = enable;
     * mutex_unlock(&data->lock);
     *
     * return ret ? ret : count;
     */
    return count;
}

static DEVICE_ATTR_RO(temperature);  /* Creates dev_attr_temperature */
static DEVICE_ATTR_WO(enable);       /* Creates dev_attr_enable */

static struct attribute *sensor_attrs[] = {
    &dev_attr_temperature.attr,
    &dev_attr_enable.attr,
    NULL,
};

ATTRIBUTE_GROUPS(sensor);  /* Creates sensor_groups[] */

/* ====================================================================
 * PROBE AND REMOVE
 * ==================================================================== */

/*
 * TODO: Implement probe
 *
 * probe() is called when the kernel matches a device to this driver.
 * Matching happens via:
 * 1. Device tree: compatible = "vendor,sensor-temp"
 * 2. ACPI
 * 3. Board file (legacy)
 *
 * Q: "What triggers probe()?"
 * A: When a device is registered (DT parse, hotplug, manual) AND a matching
 *    driver is found, the bus core calls driver->probe(device).
 *    For I2C: the I2C adapter enumerates devices from DT or board info,
 *    the I2C core matches against registered drivers, then calls probe.
 */
static int sensor_probe(struct i2c_client *client)
{
    struct sensor_data *data;
    unsigned int chip_id;
    int ret;

    /* TODO:
     *
     * 1. Allocate driver private data:
     *    data = devm_kzalloc(&client->dev, sizeof(*data), GFP_KERNEL);
     *    if (!data) return -ENOMEM;
     *
     * 2. Initialize:
     *    data->client = client;
     *    mutex_init(&data->lock);
     *    i2c_set_clientdata(client, data);
     *
     * 3. Setup regmap:
     *    data->regmap = devm_regmap_init_i2c(client, &sensor_regmap_config);
     *    if (IS_ERR(data->regmap)) return PTR_ERR(data->regmap);
     *
     * 4. Verify chip ID:
     *    ret = regmap_read(data->regmap, SENSOR_REG_CHIP_ID, &chip_id);
     *    if (ret) { dev_err(&client->dev, "Failed to read chip ID\n"); return ret; }
     *    if (chip_id != SENSOR_CHIP_ID_VALUE) {
     *        dev_err(&client->dev, "Unknown chip ID: 0x%x\n", chip_id);
     *        return -ENODEV;
     *    }
     *
     * 5. Configure sensor:
     *    ret = regmap_write(data->regmap, SENSOR_REG_CONFIG,
     *                       SENSOR_CONFIG_ENABLE | SENSOR_CONFIG_CONT);
     *    if (ret) return ret;
     *    data->enabled = true;
     *
     * 6. dev_info(&client->dev, "Sensor probed successfully\n");
     *    return 0;
     *
     * Note: devm_ (device-managed) allocations are automatically freed
     * when the device is removed. No manual cleanup needed!
     */
    return 0;
}

/*
 * TODO: Implement remove
 *
 * Called when the device is unbound from the driver.
 * With devm_ allocations, remove is often minimal or empty.
 */
static void sensor_remove(struct i2c_client *client)
{
    struct sensor_data *data = i2c_get_clientdata(client);

    /* TODO:
     * mutex_lock(&data->lock);
     * regmap_write(data->regmap, SENSOR_REG_CONFIG, 0);  // Disable sensor
     * data->enabled = false;
     * mutex_unlock(&data->lock);
     * dev_info(&client->dev, "Sensor removed\n");
     */
}

/* ====================================================================
 * POWER MANAGEMENT
 * ====================================================================
 *
 * Q: "How do you handle suspend/resume in a driver?"
 * A: Implement pm_ops callbacks. The kernel calls these during
 *    system sleep (suspend_late, resume_early) or runtime PM.
 */

static int sensor_suspend(struct device *dev)
{
    struct sensor_data *data = dev_get_drvdata(dev);

    /* TODO:
     * mutex_lock(&data->lock);
     * regmap_update_bits(data->regmap, SENSOR_REG_CONFIG,
     *                    SENSOR_CONFIG_ENABLE, 0);
     * mutex_unlock(&data->lock);
     * return 0;
     */
    return 0;
}

static int sensor_resume(struct device *dev)
{
    struct sensor_data *data = dev_get_drvdata(dev);

    /* TODO:
     * mutex_lock(&data->lock);
     * if (data->enabled)
     *     regmap_update_bits(data->regmap, SENSOR_REG_CONFIG,
     *                        SENSOR_CONFIG_ENABLE, SENSOR_CONFIG_ENABLE);
     * mutex_unlock(&data->lock);
     * return 0;
     */
    return 0;
}

static SIMPLE_DEV_PM_OPS(sensor_pm_ops, sensor_suspend, sensor_resume);

/* ====================================================================
 * DEVICE MATCHING
 * ====================================================================
 *
 * The of_match_table tells the kernel which device tree entries
 * this driver supports. The "compatible" property is the key.
 */

static const struct of_device_id sensor_of_match[] = {
    { .compatible = "vendor,sensor-temp" },
    { .compatible = "vendor,sensor-temp-v2", .data = (void *)2 }, /* version 2 */
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, sensor_of_match);

/* I2C device ID table (for non-DT systems) */
static const struct i2c_device_id sensor_id[] = {
    { "sensor-temp", 0 },
    { "sensor-temp-v2", 2 },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(i2c, sensor_id);

/* ====================================================================
 * DRIVER REGISTRATION
 * ==================================================================== */

static struct i2c_driver sensor_driver = {
    .driver = {
        .name           = "sensor-temp",
        .of_match_table = sensor_of_match,
        .pm             = &sensor_pm_ops,
        .dev_groups     = sensor_groups,
    },
    .probe    = sensor_probe,
    .remove   = sensor_remove,
    .id_table = sensor_id,
};

/*
 * module_i2c_driver() is a convenience macro that expands to
 * module_init(i2c_register_driver) and module_exit(i2c_del_driver).
 * No need to write init/exit manually for bus drivers.
 */
module_i2c_driver(sensor_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Interview Practice");
MODULE_DESCRIPTION("I2C temperature sensor driver");

#endif /* kernel build guard */

/*
 * ====================================================================
 * INTERVIEW QUICK REFERENCE
 * ====================================================================
 *
 * Q: What is the probe/remove lifecycle?
 * A: 1. Device is registered (DT, ACPI, board file)
 *    2. Kernel tries to match device with a driver (compatible string)
 *    3. If match found, bus core calls driver->probe(device)
 *    4. probe() initializes hardware, allocates resources
 *    5. On unbind/unload, bus core calls driver->remove(device)
 *    6. remove() disables hardware, frees resources
 *
 * Q: What is devm_ (device-managed)?
 * A: Resources allocated with devm_ are automatically freed when the
 *    device is unbound. Eliminates manual cleanup in remove() and error paths.
 *    Examples: devm_kzalloc, devm_ioremap, devm_request_irq, devm_clk_get
 *
 * Q: What is regmap?
 * A: Abstraction layer for register I/O. Supports I2C, SPI, MMIO backends.
 *    Provides caching, locking, range checking. Preferred over raw bus APIs.
 *
 * Q: How does device tree matching work?
 * A: 1. DT node has: compatible = "vendor,device-name"
 *    2. Driver has: of_match_table with matching compatible strings
 *    3. Kernel compares strings; on match, calls probe()
 *
 * Q: What is the difference between platform_driver and i2c_driver?
 * A: platform_driver: for SoC-integrated peripherals (MMIO)
 *    i2c_driver: for devices on the I2C bus
 *    spi_driver: for devices on the SPI bus
 *    All follow the same probe/remove pattern.
 *
 * Q: What are the common error return codes?
 * A: -ENOMEM: out of memory
 *    -ENODEV: device not found
 *    -EBUSY: resource in use
 *    -EFAULT: bad address (copy_to/from_user failed)
 *    -EINVAL: invalid argument
 *    -ETIMEDOUT: timeout
 *    -EIO: I/O error
 *    -ENOTTY: inappropriate ioctl
 *    -ENOSPC: no space left
 *    -ENOENT: no such file/entry
 */
