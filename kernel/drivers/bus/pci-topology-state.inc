; BSP-owned inventory. Each bit represents one routing ID in segment zero.
align 8
pci_present rq PCI_BDF_LIMIT / 64
pci_ari_buses rq 4
pci_bus_parent rd 256               ; upstream BDF + 1, 0 unknown, -1 ambiguous
pci_inventory_ready db 0
