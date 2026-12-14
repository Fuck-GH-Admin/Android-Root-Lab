#include <libusb.h>
#include <stdio.h>
#include <stdlib.h>

static int has_adb_interface(const struct libusb_config_descriptor *config)
{
    for (int i = 0; i < config->bNumInterfaces; i++) {
        const struct libusb_interface *interface = &config->interface[i];
        for (int j = 0; j < interface->num_altsetting; j++) {
            const struct libusb_interface_descriptor *setting = &interface->altsetting[j];
            if (setting->bInterfaceNumber == 1 &&
                setting->bInterfaceClass == LIBUSB_CLASS_VENDOR_SPEC &&
                setting->bInterfaceSubClass == 0x42 && setting->bInterfaceProtocol == 1) {
                return 1;
            }
        }
    }
    return 0;
}

int main(void)
{
    libusb_context *context = NULL;
    int result = libusb_init_context(&context, NULL, 0);
    if (result < 0) {
        fprintf(stderr, "Cannot initialize USB: %s\n", libusb_strerror(result));
        return EXIT_FAILURE;
    }

    libusb_device **devices;
    ssize_t count = libusb_get_device_list(context, &devices);
    if (count < 0) {
        fprintf(stderr, "Cannot list USB devices: %s\n", libusb_strerror((int)count));
        libusb_exit(context);
        return EXIT_FAILURE;
    }

    const struct libusb_version *version = libusb_get_version();
    printf("libusb %u.%u.%u\n", version->major, version->minor, version->micro);

    int status = EXIT_FAILURE;
    int found = 0;
    for (ssize_t index = 0; index < count; index++) {
        libusb_device *device = devices[index];
        struct libusb_device_descriptor descriptor;
        if (libusb_get_device_descriptor(device, &descriptor) < 0 ||
            descriptor.idVendor != 0x04dd || descriptor.idProduct != 0x9dfb) {
            continue;
        }
        found = 1;

        struct libusb_config_descriptor *config;
        result = libusb_get_active_config_descriptor(device, &config);
        if (result < 0) {
            fprintf(stderr, "Cannot read active USB configuration: %s\n", libusb_strerror(result));
            continue;
        }
        int adb_interface = has_adb_interface(config);
        libusb_free_config_descriptor(config);
        if (!adb_interface) {
            fputs("SH-51A has no active ADB interface 01.\n", stderr);
            continue;
        }

        libusb_device_handle *handle;
        result = libusb_open(device, &handle);
        if (result < 0) {
            fprintf(stderr, "SH-51A USB open failed: %s\n", libusb_strerror(result));
            continue;
        }
        libusb_close(handle);
        puts("SH-51A 04dd:9dfb, interface 01 (ff/42/01): device opened successfully.");
        status = EXIT_SUCCESS;
    }

    if (!found) {
        fputs("USB device 04dd:9dfb was not detected.\n", stderr);
    }
    libusb_free_device_list(devices, 1);
    libusb_exit(context);
    return status;
}
