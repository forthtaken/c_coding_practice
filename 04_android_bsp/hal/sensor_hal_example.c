/**
 * Android HAL (Hardware Abstraction Layer) - Interview Practice
 *
 * HAL sits between the Android framework and the Linux kernel driver.
 * It provides a standard interface so the framework doesn't depend
 * on specific hardware implementations.
 *
 * Evolution:
 * - Legacy HAL (hw_module_t): C-based, dlopen'd shared libraries
 * - HIDL (Hardware Interface Definition Language): Android 8+, IPC-based
 * - AIDL (Android Interface Definition Language): Android 11+, replacing HIDL
 *
 * This file demonstrates the Legacy HAL pattern (still asked in interviews)
 * and discusses HIDL/AIDL concepts.
 */

#if 0  /* Study-only, needs Android build system */

/* ====================================================================
 * LEGACY HAL (hw_module_t / hw_device_t)
 * ====================================================================
 *
 * Location: hardware/libhardware/include/hardware/
 *
 * Flow:
 * 1. Framework calls hw_get_module(MODULE_ID, &module)
 * 2. System loads /vendor/lib/hw/<module>.so via dlopen
 * 3. Library exports HAL_MODULE_INFO_SYM symbol
 * 4. Framework calls module->methods->open() to get device handle
 * 5. Framework calls device-specific functions via function pointers
 */

#include <hardware/hardware.h>
#include <hardware/sensors.h>

/* ---- Module ID (unique per HAL type) ---- */
#define SENSOR_HARDWARE_MODULE_ID "sensors"

/* ---- Device structure (extends hw_device_t) ---- */
struct sensor_device_t {
    struct hw_device_t common;  /* Must be first member */

    /* Device-specific operations */
    int (*activate)(struct sensor_device_t *dev, int sensor_handle, int enabled);
    int (*set_delay)(struct sensor_device_t *dev, int sensor_handle, int64_t ns);
    int (*poll)(struct sensor_device_t *dev, sensors_event_t *data, int count);
};

/* ---- Private implementation data ---- */
struct sensor_context {
    struct sensor_device_t device;   /* Public interface */
    int                    fd;       /* File descriptor to /dev/sensor */
    int                    enabled;
    pthread_mutex_t        lock;
};

/* ---- Implementation functions ---- */

static int sensor_activate(struct sensor_device_t *dev,
                           int sensor_handle, int enabled)
{
    struct sensor_context *ctx = (struct sensor_context *)dev;

    /*
     * TODO:
     * 1. Open /dev/sensor_device if not already open
     * 2. Use ioctl to enable/disable the sensor
     * 3. Track state
     */
    pthread_mutex_lock(&ctx->lock);
    ctx->enabled = enabled;
    /* ioctl(ctx->fd, SENSOR_IOC_ENABLE, &enabled); */
    pthread_mutex_unlock(&ctx->lock);

    return 0;
}

static int sensor_poll(struct sensor_device_t *dev,
                       sensors_event_t *data, int count)
{
    struct sensor_context *ctx = (struct sensor_context *)dev;

    /*
     * TODO:
     * 1. Read from /dev/sensor_device (blocking)
     * 2. Convert raw data to sensors_event_t format
     * 3. Fill data array, return number of events
     *
     * The framework calls this in a loop from SensorService.
     */
    return 0;
}

static int sensor_close(struct hw_device_t *dev)
{
    struct sensor_context *ctx = (struct sensor_context *)dev;
    /* close(ctx->fd); */
    pthread_mutex_destroy(&ctx->lock);
    free(ctx);
    return 0;
}

/* ---- Module open function ---- */
static int sensor_module_open(const struct hw_module_t *module,
                              const char *id,
                              struct hw_device_t **device)
{
    struct sensor_context *ctx;

    ctx = calloc(1, sizeof(*ctx));
    if (!ctx)
        return -ENOMEM;

    /* Initialize the hw_device_t base */
    ctx->device.common.tag     = HARDWARE_DEVICE_TAG;
    ctx->device.common.version = 0;
    ctx->device.common.module  = (struct hw_module_t *)module;
    ctx->device.common.close   = sensor_close;

    /* Set device-specific operations */
    ctx->device.activate  = sensor_activate;
    ctx->device.poll      = sensor_poll;

    pthread_mutex_init(&ctx->lock, NULL);
    ctx->fd = -1;

    *device = &ctx->device.common;
    return 0;
}

/* ---- Module methods ---- */
static struct hw_module_methods_t sensor_module_methods = {
    .open = sensor_module_open,
};

/* ---- Module definition (exported symbol) ---- */
/*
 * This struct MUST be named HAL_MODULE_INFO_SYM.
 * The framework's hw_get_module() looks for this symbol via dlsym().
 */
struct hw_module_t HAL_MODULE_INFO_SYM = {
    .tag      = HARDWARE_MODULE_TAG,
    .id       = SENSOR_HARDWARE_MODULE_ID,
    .name     = "Example Sensor HAL",
    .author   = "Interview Practice",
    .methods  = &sensor_module_methods,
};

#endif /* Android build guard */

/*
 * ====================================================================
 * HIDL (Hardware Interface Definition Language) - Android 8+
 * ====================================================================
 *
 * HIDL replaced legacy HALs with a well-defined interface:
 *
 * File: hardware/interfaces/sensors/2.0/ISensors.hal
 *
 *   package android.hardware.sensors@2.0;
 *
 *   interface ISensors {
 *       getSensorsList() generates (vec<SensorInfo> list);
 *       activate(int32_t sensorHandle, bool enabled) generates (Result result);
 *       poll(int32_t maxCount)
 *           generates (Result result, vec<Event> events);
 *       setOperationMode(OperationMode mode) generates (Result result);
 *   };
 *
 * Two modes:
 * - Passthrough: HAL runs in the same process as the client (like legacy)
 * - Binderized: HAL runs in a separate process, IPC via hwbinder
 *
 * Q: "What is the difference between passthrough and binderized HAL?"
 * A: Passthrough: dlopen in client process. Same as legacy but with HIDL interface.
 *    Binderized: HAL in separate process. Better security (isolation), stability
 *    (HAL crash doesn't kill framework). Required for treble compliance.
 *
 * Implementation pattern:
 *
 *   // Sensors.h
 *   struct Sensors : public ISensors {
 *       Return<void> getSensorsList(getSensorsList_cb _hidl_cb) override;
 *       Return<Result> activate(int32_t handle, bool enabled) override;
 *       Return<void> poll(int32_t maxCount, poll_cb _hidl_cb) override;
 *   };
 *
 *   // Sensors.cpp
 *   Return<Result> Sensors::activate(int32_t handle, bool enabled) {
 *       // Open /dev/sensor, ioctl to enable
 *       return Result::OK;
 *   }
 */

/*
 * ====================================================================
 * AIDL HAL (Android 11+, replacing HIDL)
 * ====================================================================
 *
 * AIDL is simpler than HIDL and is now the standard:
 *
 * File: hardware/interfaces/sensors/aidl/android/hardware/sensors/ISensors.aidl
 *
 *   package android.hardware.sensors;
 *
 *   interface ISensors {
 *       SensorInfo[] getSensorsList();
 *       void activate(int sensorHandle, boolean enabled);
 *       Event[] poll(int maxCount);
 *   }
 *
 * Benefits over HIDL:
 * - Single definition language for framework and HAL
 * - Simpler syntax
 * - Better versioning
 * - Same language as Android framework services
 */

/*
 * ====================================================================
 * INTERVIEW QUICK REFERENCE
 * ====================================================================
 *
 * Q: What is Android HAL?
 * A: Interface between Android framework and Linux kernel drivers.
 *    Allows the same framework code to work with different hardware.
 *    Located in /vendor/lib/hw/ (legacy) or runs as HIDL/AIDL service.
 *
 * Q: What is Project Treble?
 * A: Modular architecture (Android 8+) that separates vendor (HAL) from
 *    framework. Vendors can update HALs independently of system updates.
 *    Requires binderized HALs and a vendor interface (VINTF).
 *
 * Q: What is VINTF (Vendor Interface)?
 * A: Manifest files that declare what HALs a vendor provides and what
 *    the framework expects. Compatibility is checked at boot and OTA.
 *    /vendor/manifest.xml - vendor declares provided HALs
 *    /system/manifest.xml - framework declares required HALs
 *
 * Q: How does the framework find and load a HAL?
 * A: Legacy: hw_get_module() -> dlopen /vendor/lib/hw/<id>.<variant>.so
 *    HIDL: ServiceManager::getService("android.hardware.sensors@2.0::ISensors")
 *    AIDL: ServiceManager::getService("android.hardware.sensors.ISensors/default")
 *
 * Q: HAL communication path:
 * A: App -> Framework (Java) -> JNI -> Native Service -> HAL (HIDL/AIDL)
 *    -> Kernel Driver (/dev/xxx) -> Hardware
 *
 * Q: Where does HAL source code live in AOSP?
 * A: hardware/interfaces/       - HIDL/AIDL interface definitions
 *    hardware/libhardware/      - legacy HAL headers
 *    vendor/<company>/<device>/ - vendor-specific implementations
 */
