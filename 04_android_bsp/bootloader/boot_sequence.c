/**
 * Android Boot Sequence - Interview Reference
 *
 * This is one of the most frequently asked Android BSP interview questions:
 * "Walk me through the Android boot sequence from power-on to launcher."
 *
 * This file documents each stage with key details and interview Q&A.
 */

/*
 * ====================================================================
 * STAGE 0: POWER ON - BootROM / Primary Boot Loader (PBL)
 * ====================================================================
 *
 * What happens:
 * - SoC comes out of reset, CPU starts executing from ROM
 * - BootROM is burned into the SoC at the factory (cannot be modified)
 * - Initializes minimal hardware: clock, SRAM, boot device (eMMC/UFS/SPI NOR)
 * - Reads the first-stage bootloader (SPL/XBL) from boot media
 * - Verifies signature (Secure Boot chain of trust begins here)
 * - Loads SPL into internal SRAM and jumps to it
 *
 * Key points:
 * - ROM code is SoC-specific (Qualcomm PBL, MediaTek preloader, etc.)
 * - No DRAM available yet (only internal SRAM, typically 64KB-256KB)
 * - Boot media is determined by eFuse or boot pins (hardware strapping)
 *
 * Q: "What is Secure Boot?"
 * A: Chain of trust where each stage verifies the next before executing.
 *    ROM verifies SPL -> SPL verifies bootloader -> bootloader verifies kernel
 *    Uses RSA/ECDSA signatures. Public key is fused into OTP (one-time programmable).
 *    If verification fails, boot halts (bricked device).
 */

/*
 * ====================================================================
 * STAGE 1: SPL / Secondary Program Loader (XBL on Qualcomm)
 * ====================================================================
 *
 * What happens:
 * - Runs from internal SRAM (DRAM not yet initialized)
 * - Initializes DRAM controller (DDR training)
 * - Sets up PLLs, clocks, power rails (PMIC configuration)
 * - Initializes minimal storage access
 * - Loads main bootloader (U-Boot/LK/ABL) into DRAM
 * - Verifies its signature (Secure Boot stage 2)
 * - Jumps to main bootloader
 *
 * Platform-specific names:
 * - Qualcomm: XBL (eXtensible Boot Loader)
 * - MediaTek: preloader
 * - Samsung: BL1 + BL2
 * - Generic: SPL (Secondary Program Loader) / TPL
 *
 * Q: "What is DDR training?"
 * A: Process of calibrating the DDR memory controller:
 *    - Adjusts timing parameters (tCAS, tRCD, tRP, tRAS)
 *    - Runs read/write leveling to compensate for PCB trace differences
 *    - Stores calibration data to speed up subsequent boots
 *    Critical BSP task: bad DDR training = unstable system
 */

/*
 * ====================================================================
 * STAGE 2: BOOTLOADER (U-Boot / LK / ABL)
 * ====================================================================
 *
 * What happens:
 * - Full-featured bootloader running from DRAM
 * - Initializes display (shows splash screen / logo)
 * - Sets up USB for fastboot mode
 * - Reads boot/recovery partition
 * - Parses the boot image header (kernel + ramdisk + DTB)
 * - Loads kernel, ramdisk, and DTB into DRAM at correct addresses
 * - Sets up kernel command line (boot args)
 * - Verifies kernel signature (Android Verified Boot / AVB)
 * - Jumps to kernel entry point
 *
 * Common bootloaders:
 * - U-Boot: most common in embedded Linux, highly configurable
 * - LK (Little Kernel): Qualcomm Android devices (older)
 * - ABL (Android Boot Loader): Qualcomm newer (based on UEFI)
 * - Coreboot: Chromebooks, some Intel platforms
 *
 * Q: "What is the Android boot image format?"
 * A: boot.img contains:
 *    - Header (magic, kernel_size, ramdisk_size, page_size, etc.)
 *    - Kernel (zImage or Image.gz)
 *    - Ramdisk (init + /system mount logic)
 *    - DTB (device tree blob, appended or separate partition)
 *    Created by mkbootimg tool.
 *
 * Q: "What is fastboot?"
 * A: Protocol for flashing partitions over USB.
 *    Bootloader implements fastboot server.
 *    Host runs: fastboot flash boot boot.img
 *    Used for development and factory flashing.
 *
 * Q: "What is A/B partition scheme?"
 * A: Two copies of each partition (boot_a/boot_b, system_a/system_b).
 *    OTA updates write to inactive slot while device runs from active slot.
 *    On reboot, bootloader switches to the updated slot.
 *    If boot fails, rolls back to previous slot. Seamless updates.
 *
 * Q: "What is Android Verified Boot (AVB)?"
 * A: Ensures only trusted software runs:
 *    - dm-verity for system/vendor partitions (block-level verification)
 *    - VBMeta: signed metadata containing hashes of boot, system, vendor
 *    - Bootloader verifies VBMeta signature (root of trust in hardware)
 *    - Rollback protection prevents downgrade attacks
 */

/*
 * ====================================================================
 * STAGE 3: LINUX KERNEL
 * ====================================================================
 *
 * What happens:
 * - Decompresses itself (if compressed)
 * - Sets up page tables, enables MMU
 * - Initializes kernel subsystems (memory, scheduler, VFS, networking)
 * - Parses device tree (DTB passed by bootloader)
 * - Probes drivers matched to DT nodes
 * - Mounts ramdisk as initial rootfs
 * - Starts PID 1: /init (from ramdisk)
 *
 * Key boot parameters (passed via cmdline or DT chosen node):
 * - console=ttyMSM0,115200  (serial debug console)
 * - androidboot.hardware=<soc>
 * - androidboot.serialno=<serial>
 * - root=/dev/dm-0 (dm-verity device)
 * - skip_initramfs (for A/B devices, mount system directly)
 *
 * Q: "How do you debug a kernel boot failure?"
 * A: 1. Check serial console output (earlycon/earlyprintk)
 *    2. If no output: bootloader issue (DTB wrong, kernel load address wrong)
 *    3. If kernel panic: read the stack trace, check last function
 *    4. Common issues: wrong DTB, missing driver, clock not enabled
 *    5. Enable CONFIG_EARLY_PRINTK, CONFIG_DEBUG_INFO
 */

/*
 * ====================================================================
 * STAGE 4: ANDROID INIT (PID 1)
 * ====================================================================
 *
 * What happens (first stage):
 * - Mounts /dev, /proc, /sys
 * - Loads SELinux policy
 * - Parses init.rc scripts
 *
 * What happens (second stage):
 * - Sets up property service (Android's key-value config system)
 * - Mounts /system, /vendor, /data partitions
 * - Starts essential services defined in init.rc:
 *   - ueventd: handles /dev node creation from kernel uevents
 *   - logd: Android logging daemon
 *   - servicemanager: Binder service manager
 *   - hwservicemanager: HIDL service manager
 *   - vold: volume/storage manager
 *
 * Init.rc language:
 *   service <name> <path> [<args>]
 *       class <class_name>
 *       user <username>
 *       group <groupname>
 *       oneshot | restart
 *       disabled
 *
 *   on boot
 *       write /sys/power/wake_lock boot
 *       start <service>
 *
 * Q: "What is SELinux in Android?"
 * A: Mandatory Access Control (MAC) security system.
 *    Every process and file has a security context (label).
 *    Policy rules define what each context can access.
 *    Android enforces SELinux since Android 5.0.
 *    BSP work: writing sepolicy rules for new HALs and drivers.
 *
 * Q: "What is the Android property system?"
 * A: Key-value pairs accessible system-wide.
 *    Set: setprop("ro.hardware", "qcom")
 *    Get: property_get("ro.hardware", value, default)
 *    "ro." prefix = read-only (set once during boot)
 *    "persist." prefix = survives reboot (stored in /data)
 */

/*
 * ====================================================================
 * STAGE 5: ZYGOTE
 * ====================================================================
 *
 * What happens:
 * - Init starts Zygote process (app_process binary)
 * - Zygote starts the Android Runtime (ART)
 * - Preloads common Java classes and resources
 * - Forks to create System Server
 * - Listens on a socket for requests to fork new app processes
 *
 * Q: "Why does Android use Zygote to start apps?"
 * A: Performance: forking a pre-loaded process is much faster than
 *    starting a new runtime from scratch. The preloaded classes and
 *    resources are shared (copy-on-write) across all apps, saving memory.
 *
 * Q: "What is ART vs Dalvik?"
 * A: Dalvik: JIT compilation (Android 1.0 - 4.4)
 *    ART: AOT compilation + JIT (Android 5.0+). Compiles during install
 *    for better runtime performance. Profile-guided compilation in Android 7+.
 */

/*
 * ====================================================================
 * STAGE 6: SYSTEM SERVER
 * ====================================================================
 *
 * What happens:
 * - Forked from Zygote
 * - Starts all Android framework services:
 *   - ActivityManagerService (AMS): manages activities, processes
 *   - WindowManagerService (WMS): manages windows, display
 *   - PackageManagerService (PMS): manages installed packages
 *   - PowerManagerService: manages power, wakelocks
 *   - SensorService: manages sensor HAL
 *   - CameraService: manages camera HAL
 *   - SurfaceFlinger: display compositor
 *   - AudioFlinger: audio HAL management
 * - Sends ACTION_BOOT_COMPLETED broadcast
 * - Starts the Launcher (home screen app)
 *
 * Q: "What is Binder?"
 * A: Android's IPC mechanism. Kernel driver (/dev/binder).
 *    Allows processes to call methods on objects in other processes.
 *    Used everywhere: app<->framework, framework<->HAL.
 *    Types: binder (framework), hwbinder (HIDL HAL), vndbinder (vendor)
 */

/*
 * ====================================================================
 * BOOT SEQUENCE SUMMARY
 * ====================================================================
 *
 * Power On
 *   |
 *   v
 * BootROM (SoC ROM) -- verifies --> SPL/XBL
 *   |
 *   v
 * SPL (SRAM) -- init DRAM, verifies --> Bootloader
 *   |
 *   v
 * Bootloader (U-Boot/LK/ABL) -- loads & verifies --> Kernel + DTB
 *   |
 *   v
 * Linux Kernel -- probes drivers, mounts rootfs --> Init (PID 1)
 *   |
 *   v
 * Init -- parses init.rc, mounts partitions --> Zygote + Services
 *   |
 *   v
 * Zygote -- preloads runtime, forks --> System Server
 *   |
 *   v
 * System Server -- starts framework services --> Launcher
 *   |
 *   v
 * Home Screen visible  (~10-30 seconds total)
 *
 *
 * Q: "How do you optimize boot time?"
 * A: 1. Bootloader: reduce DDR training time, skip splash if possible
 *    2. Kernel: defer non-critical driver probes (deferred probing)
 *    3. Kernel: use LZ4 compression (faster than gzip)
 *    4. Init: parallelize service startup, reduce init.rc dependencies
 *    5. Zygote: optimize class preloading
 *    6. Measure with bootchart / systrace / ftrace
 *
 * Q: "How do you debug boot issues as a BSP engineer?"
 * A: 1. UART serial console (most important tool)
 *    2. If no serial output: JTAG debugger
 *    3. Check bootloader log, kernel dmesg, logcat
 *    4. adb shell dmesg (if kernel boots)
 *    5. adb logcat (if init starts)
 *    6. For early boot: earlycon, initcall_debug kernel params
 */
