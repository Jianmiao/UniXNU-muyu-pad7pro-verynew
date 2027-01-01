/* SPDX-License-Identifier: BSD-2-Clause-Patent */
/* This board snapshot has no Bluetooth driver; the iOS 27 source-storage builder
 * still lists BluetoothFirmware.c. Keep the weak WCN6750 firmware interface inert
 * so the kernel links without pulling in the bluetooth partition reader. */
#include <stddef.h>
#include <stdint.h>

volatile uint32_t native_bluetooth_firmware_source;
char native_bluetooth_files[256];

int sheng_bt_firmware_read(const char *name, uint8_t **data, size_t *size) {
    (void)name; (void)data; (void)size;
    return 22; /* EINVAL: no Bluetooth firmware on this board */
}

void sheng_bt_firmware_release(uint8_t *data, size_t size) {
    (void)data; (void)size;
}