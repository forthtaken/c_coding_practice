/**
 * System Design Interview Questions - Android BSP / Firmware
 *
 * These are open-ended design questions commonly asked in senior-level
 * BSP and firmware engineer interviews. Practice explaining your
 * design decisions, trade-offs, and the full system architecture.
 */

/*
 * ====================================================================
 * DESIGN 1: OTA (Over-The-Air) Firmware Update System
 * ====================================================================
 *
 * Prompt: "Design an OTA update system for an embedded device."
 *
 * Requirements:
 * - Device downloads firmware update from server
 * - Update must be atomic (no bricking on power loss)
 * - Must support rollback on boot failure
 * - Secure (verify authenticity and integrity)
 *
 * Key design decisions:
 *
 * 1. UPDATE STRATEGY:
 *    a) A/B partitions (preferred for Android):
 *       - Two copies of each partition (boot_a/boot_b, system_a/system_b)
 *       - Write update to inactive slot while device runs from active slot
 *       - Switch active slot on reboot
 *       - Rollback = switch back to previous slot
 *       - Pro: seamless, no downtime
 *       - Con: doubles storage for updatable partitions
 *
 *    b) Recovery partition:
 *       - Boot into recovery mode, apply update
 *       - Device is unusable during update
 *       - Simpler but not seamless
 *
 *    c) Differential update (delta OTA):
 *       - Only send the differences (binary diff)
 *       - Much smaller download
 *       - Requires matching base version
 *
 * 2. SECURITY:
 *    - Sign firmware image with private key (RSA-2048 or ECDSA)
 *    - Device verifies signature with embedded public key
 *    - Include version number to prevent rollback attacks
 *    - Use TLS for download (certificate pinning)
 *    - Verify hash of entire image before applying
 *
 * 3. POWER LOSS RESILIENCE:
 *    - Never modify the running system in-place
 *    - Write to inactive partition, verify, then atomically switch
 *    - Boot counter: increment on boot, clear on successful boot
 *      If counter > threshold, roll back to previous slot
 *    - Store update state in persistent storage:
 *      IDLE -> DOWNLOADING -> VERIFYING -> APPLYING -> REBOOTING -> DONE
 *      On unexpected restart, resume from last state
 *
 * 4. UPDATE FLOW:
 *    a) Device checks server for updates (periodic poll or push notification)
 *    b) Download update package to temporary storage
 *    c) Verify package signature and hash
 *    d) Write to inactive partition(s)
 *    e) Verify written data (read back and compare hash)
 *    f) Mark inactive slot as bootable
 *    g) Reboot
 *    h) Bootloader boots new slot, increments boot counter
 *    i) New system runs health check
 *    j) If healthy, mark boot successful (clear counter)
 *    k) If unhealthy after N attempts, bootloader rolls back
 *
 * 5. ANDROID-SPECIFIC:
 *    - update_engine: Android's OTA client (A/B updates)
 *    - Payload format: header + delta operations + signatures
 *    - Boot control HAL: interface for marking slots active/successful
 *    - dm-verity: block-level integrity verification after update
 */

/*
 * ====================================================================
 * DESIGN 2: SENSOR DATA ACQUISITION PIPELINE
 * ====================================================================
 *
 * Prompt: "Design a system that reads data from multiple sensors,
 *          processes it, and delivers it to an Android application."
 *
 * Architecture (bottom to top):
 *
 * ┌─────────────────────────────────────────┐
 * │  Android App (SensorManager API)        │
 * ├─────────────────────────────────────────┤
 * │  SensorService (Framework)              │
 * ├─────────────────────────────────────────┤
 * │  Sensor HAL (AIDL/HIDL)                 │
 * │  - poll() returns events                │
 * │  - activate() / setDelay()              │
 * ├─────────────────────────────────────────┤
 * │  Kernel Driver (/dev/iio:deviceN)       │
 * │  - I2C/SPI communication                │
 * │  - Interrupt-driven data ready          │
 * │  - Ring buffer in kernel                │
 * ├─────────────────────────────────────────┤
 * │  Hardware (accelerometer, gyro, etc.)   │
 * └─────────────────────────────────────────┘
 *
 * Key design decisions:
 *
 * 1. INTERRUPT VS POLLING:
 *    - Interrupt-driven: sensor asserts DATA_READY pin -> GPIO interrupt
 *      -> ISR reads data via I2C/SPI -> stores in kernel buffer
 *    - Polling: timer-based periodic reads (less CPU efficient)
 *    - Best: interrupt-driven for event sensors, FIFO for high-rate sensors
 *
 * 2. DATA PATH OPTIMIZATION:
 *    - Sensor hub (dedicated MCU) offloads main CPU
 *    - Hardware FIFO in sensor reduces interrupt frequency
 *    - Batch mode: collect N samples, deliver together
 *    - Direct channel (Android): shared memory between HAL and app
 *      (zero-copy, lowest latency)
 *
 * 3. POWER OPTIMIZATION:
 *    - Use sensor's low-power modes when app doesn't need high rate
 *    - Batch wakeup: collect data while CPU sleeps, wake only when FIFO full
 *    - Wake-on-motion: keep accelerometer in low-power mode,
 *      wake CPU only on significant motion
 *
 * 4. SENSOR FUSION:
 *    - Combine accelerometer + gyroscope + magnetometer
 *    - Compute orientation, gravity, linear acceleration
 *    - Can run in: sensor hub, HAL, or framework
 *    - Kalman filter or complementary filter for best results
 *
 * 5. KERNEL SUBSYSTEM: IIO (Industrial I/O)
 *    - Standard kernel subsystem for sensors
 *    - Provides: buffer, trigger, event, sysfs interface
 *    - /sys/bus/iio/devices/iio:device0/in_accel_x_raw
 *    - Ring buffer accessible via /dev/iio:device0
 */

/*
 * ====================================================================
 * DESIGN 3: NEW BOARD BRINGUP CHECKLIST
 * ====================================================================
 *
 * Prompt: "You receive a new board. Walk me through the bringup process."
 *
 * Phase 1: HARDWARE VERIFICATION
 * - Inspect board for obvious assembly issues
 * - Verify power rails with multimeter (1.8V, 3.3V, 5V, etc.)
 * - Check clock signals with oscilloscope
 * - Verify JTAG/SWD connectivity
 * - Check boot pin configuration
 *
 * Phase 2: BOOTLOADER BRINGUP
 * - Flash BootROM/SPL via JTAG or USB download mode
 * - Get UART serial console output (most critical first step)
 * - Debug DDR initialization (most common bringup issue)
 * - Bring up main bootloader (U-Boot/LK)
 * - Verify basic peripherals: UART, I2C, SPI, GPIO
 * - Test eMMC/UFS storage access
 * - Enable fastboot for easy image flashing
 *
 * Phase 3: KERNEL BRINGUP
 * - Start with minimal DTS (SoC DTSI + board DTS)
 * - Bring up serial console first (earlycon)
 * - Add peripherals one at a time to DTS:
 *   1. Clock controller
 *   2. Interrupt controller (GIC)
 *   3. GPIO controller
 *   4. I2C/SPI buses
 *   5. Storage (eMMC/UFS)
 *   6. Network (Ethernet/WiFi)
 *   7. Display
 *   8. USB
 *   9. Camera, Audio, other peripherals
 * - Write/port drivers for custom hardware
 * - Debug each subsystem before moving to next
 *
 * Phase 4: ANDROID BRINGUP
 * - Build AOSP for the target (device tree, BoardConfig.mk)
 * - Get init running (init.rc customization)
 * - Bring up display (SurfaceFlinger + DRM/KMS driver)
 * - Bring up input (touchscreen, buttons)
 * - Bring up WiFi, Bluetooth, cellular
 * - Implement HALs for custom hardware
 * - Write SELinux policies for new HALs/services
 * - CTS (Compatibility Test Suite) compliance
 * - Performance tuning, power optimization
 *
 * Phase 5: PRODUCTION
 * - Factory test image (tests all hardware)
 * - Secure boot configuration (fuse keys)
 * - OTA update system setup
 * - Production kernel config (disable debug, enable security)
 *
 * Q: "What is your most common debugging tool during bringup?"
 * A: UART serial console. If I get serial output, I can debug almost anything.
 *    If no serial: JTAG debugger. After that: oscilloscope for hardware issues.
 *
 * Q: "What is the most common bringup failure?"
 * A: DDR initialization failure. Wrong timing, wrong training, board routing issues.
 *    Second: clock configuration (wrong PLL settings, missing clock enables).
 *    Third: device tree errors (wrong addresses, missing nodes).
 */

/*
 * ====================================================================
 * DESIGN 4: DISPLAY PIPELINE (bonus)
 * ====================================================================
 *
 * Prompt: "Explain the Android display pipeline from buffer to screen."
 *
 * App draws to Surface (GraphicBuffer, backed by GPU memory)
 *   |
 *   v
 * SurfaceFlinger composites all visible layers
 *   |
 *   v
 * HWC (Hardware Composer) HAL - decides GPU vs overlay composition
 *   |
 *   v
 * DRM/KMS kernel driver - programs display controller registers
 *   |
 *   v
 * Display controller DMA reads framebuffer from memory
 *   |
 *   v
 * DSI/HDMI/eDP interface sends pixel data to panel
 *   |
 *   v
 * LCD/OLED panel shows the image
 *
 * Key concepts:
 * - Triple buffering (front + back + queue)
 * - VSync: synchronize frame presentation with display refresh
 * - DRM: Direct Rendering Manager (kernel graphics subsystem)
 * - KMS: Kernel Mode Setting (set resolution, refresh rate)
 * - Planes: overlay, primary, cursor (hardware compositing)
 */

/*
 * ====================================================================
 * DESIGN 5: WATCHDOG & SYSTEM RELIABILITY (bonus)
 * ====================================================================
 *
 * Prompt: "How do you ensure an embedded device doesn't get stuck?"
 *
 * Layers of protection:
 *
 * 1. Hardware watchdog timer (WDT):
 *    - SoC peripheral, counts down from a set value
 *    - Software must periodically "pet" (reset) the watchdog
 *    - If countdown reaches 0, hardware forces a system reset
 *    - Cannot be disabled by software (if fused)
 *
 * 2. Kernel watchdog (/dev/watchdog):
 *    - Kernel driver opens hardware WDT
 *    - Userspace daemon pets /dev/watchdog periodically
 *    - If daemon crashes, watchdog resets the system
 *
 * 3. Android watchdog (system_server):
 *    - Monitors critical framework services
 *    - If a service is stuck (ANR), kills and restarts it
 *    - If system_server is stuck, triggers a restart
 *
 * 4. Kernel panic handler:
 *    - On kernel panic, save crash dump to persistent storage (pstore)
 *    - Reboot with special flag to indicate crash
 *    - Ramoops: save last kernel log to reserved RAM region
 *
 * 5. Boot failure detection:
 *    - Bootloader increments boot counter
 *    - If system boots successfully, counter is cleared
 *    - If counter > threshold, boot into recovery
 *
 * Q: "What is a brownout and how do you handle it?"
 * A: Voltage drops below minimum but device doesn't fully power off.
 *    Can corrupt flash writes, cause random behavior.
 *    Solutions: brownout detector (BOD) in SoC triggers clean reset,
 *    capacitor hold-up time for safe shutdown, filesystem journaling.
 */
