## Allwinner T113 / R528 notes

* SP\_MIN executes entirely from SRAM A2 and expects to hand off to an
  AWBoot/U-Boot image in non-secure SVC mode. Pass the AWBoot binary as
  `BL33=/path/to/awboot-fel.bin` when building the TF-A `fip` target to mimic
  the stock secure boot chain.
* When TF-A is present it exposes PSCI CPU\_ON/OFF/SUSPEND. Disable the legacy
  PSCI emulation inside AWBoot so that the non-secure monitor does not trap
  secure-world requests.
* For FEL bring-up you can push the images directly into SRAM/DRAM, e.g. (note
  that FEL itself uses the SRAM window below `0x00028000`, so load TF-A at
  `BL32_BASE = 0x0002c000`):
  ```
  sunxi-fel -p write 0x0002c000 build/t113/release/bl32.bin
  sunxi-fel -p write 0x40000000 /path/to/awboot-fel.bin
  sunxi-fel -p exec 0x0002c000
  ```
  To boot from SD/eMMC copy `build/t113/<build>/bl32.bin` into the AWBoot or
  U-Boot tree before generating the bootable image.
