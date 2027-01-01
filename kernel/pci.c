#include <nexus/io.h>
#include <nexus/pci.h>
#include <nexus/terminal.h>
#include <stdint.h>

#define PCI_CONFIG_ADDRESS 0xCF8
#define PCI_CONFIG_DATA    0xCFC
#define PCI_MAX_BUSES      256
#define PCI_MAX_DEVICES    32
#define PCI_MAX_FUNCTIONS  8

static uint32_t pci_read(uint8_t bus, uint8_t device, uint8_t function,
                         uint8_t offset)
{
    uint32_t address = 0x80000000u
        | ((uint32_t)bus << 16)
        | ((uint32_t)device << 11)
        | ((uint32_t)function << 8)
        | ((uint32_t)offset & 0xFCu);

    outl(PCI_CONFIG_ADDRESS, address);
    return inl(PCI_CONFIG_DATA);
}

static void write_hex16(uint16_t value)
{
    static const char digits[] = "0123456789ABCDEF";
    char text[5] = {'0', 'x', '0', '0', '0'};
    for (int i = 0; i < 4; ++i)
        text[4 - i] = digits[(value >> (i * 4)) & 0xF];
    terminal_write(text);
}

static void write_hex8(uint8_t value)
{
    static const char digits[] = "0123456789ABCDEF";
    char text[3] = {'0', '0', 0};
    text[0] = digits[(value >> 4) & 0xF];
    text[1] = digits[value & 0xF];
    terminal_write(text);
}

static void pci_report(uint8_t bus, uint8_t device, uint8_t function)
{
    uint32_t identity = pci_read(bus, device, function, 0x00);
    if ((identity & 0xFFFFu) == 0xFFFFu)
        return;

    uint32_t class_info = pci_read(bus, device, function, 0x08);
    uint8_t revision = (uint8_t)(class_info & 0xFFu);
    uint8_t prog_if = (uint8_t)((class_info >> 8) & 0xFFu);
    uint8_t subclass = (uint8_t)((class_info >> 16) & 0xFFu);
    uint8_t class_code = (uint8_t)((class_info >> 24) & 0xFFu);
    uint16_t vendor = (uint16_t)(identity & 0xFFFFu);
    uint16_t product = (uint16_t)(identity >> 16);

    terminal_write("PCI ");
    write_hex8(bus);
    terminal_write(":");
    write_hex8(device);
    terminal_write(".");
    write_hex8(function);
    terminal_write("  vendor=");
    write_hex16(vendor);
    terminal_write(" device=");
    write_hex16(product);
    terminal_write(" class=");
    write_hex8(class_code);
    terminal_write(":");
    write_hex8(subclass);
    terminal_write(" rev=");
    write_hex8(revision);

    if (class_code == 0x02u) {
        if (subclass == 0x00u)
            terminal_write(" [Ethernet controller]");
        else if (subclass == 0x80u)
            terminal_write(" [Other network controller; possible Wi-Fi]");
        else
            terminal_write(" [Network controller]");
    }
    terminal_writeline("");
}

void pci_initialize(void)
{
    uint32_t devices = 0;
    uint32_t network_devices = 0;

    terminal_writeline("PCI: scanning configuration space...");

    for (uint32_t bus = 0; bus < PCI_MAX_BUSES; ++bus) {
        for (uint32_t device = 0; device < PCI_MAX_DEVICES; ++device) {
            uint32_t first = pci_read((uint8_t)bus, (uint8_t)device, 0, 0x00);
            if ((first & 0xFFFFu) == 0xFFFFu)
                continue;

            uint32_t header = pci_read((uint8_t)bus, (uint8_t)device, 0, 0x0C);
            uint8_t header_type = (uint8_t)((header >> 16) & 0xFFu);
            uint32_t function_count = (header_type & 0x80u) ? 8u : 1u;

            for (uint32_t function = 0; function < function_count; ++function) {
                uint32_t identity = pci_read((uint8_t)bus, (uint8_t)device,
                                             (uint8_t)function, 0x00);
                if ((identity & 0xFFFFu) == 0xFFFFu)
                    continue;

                uint32_t class_info = pci_read((uint8_t)bus, (uint8_t)device,
                                               (uint8_t)function, 0x08);
                uint8_t class_code = (uint8_t)(class_info >> 24);
                if (class_code == 0x02u)
                    ++network_devices;

                pci_report((uint8_t)bus, (uint8_t)device, (uint8_t)function);
                ++devices;
            }
        }
    }

    terminal_write("PCI: ");
    if (devices == 0)
        terminal_writeline("no devices found.");
    else {
        terminal_write("detected ");
        write_hex16((uint16_t)devices);
        terminal_writeline(" device function(s).");
    }

    terminal_write("PCI network controllers: ");
    write_hex16((uint16_t)network_devices);
    terminal_writeline("");
}
