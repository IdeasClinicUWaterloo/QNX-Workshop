# Flash a QNX SD Card for Raspberry Pi 5

## Overview

Use the links below to jump to each section:

- [1. Download the QNX Raspberry Pi 5 Image](#1-download-the-qnx-raspberry-pi-5-image)
- [2. Flash the SD Card](#2-flash-the-sd-card)
- [3. Configure Wi-Fi on the SD Card](#3-configure-Wi-Fi-on-the-sd-card)
- [4. Boot the Raspberry Pi](#4-boot-the-raspberry-pi)
- [5. Configure a Unique Wi-Fi MAC Address](#5-configure-a-unique-wi-fi-mac-address)
- [6. Reboot the Raspberry Pi](#6-reboot-the-raspberry-pi)
- [7. Check the Raspberry Pi IP Address](#7-check-the-raspberry-pi-ip-address)


---

## 1. Download the QNX Raspberry Pi 5 Image

Open **QNX Software Center** on the Windows computer.

Install the **QNX SDP 8.0 Quick Start Target Image for Raspberry Pi 5** package.

You can find the official Raspberry Pi 5 Quick Start documentation here:

[QNX Raspberry Pi 5 Quick Start Guide](https://www.qnx.com/developers/docs/qnxeverywhere/com.qnx.doc.target_images/topic/qsti/intro.html)

In QNX Software Center, look for the Raspberry Pi 5 Quick Start package and install it.

The package ID is:

```text
com.qnx.qnx800.quickstart.rpi5
```

After installation, locate the downloaded Raspberry Pi 5 image on the computer.

The image file is typically located under:

```text
C:\Users\<username>\qnx80x\images
```

The Raspberry Pi 5 image file is typically named similar to:

```text
qnx_sdp8.0_rpi5_quickstart_YYYYMMDD.img
```
---

## 2. Flash the SD Card

Insert the microSD card into the Windows computer.

Open **Raspberry Pi Imager**.

Select the following:

1. **Raspberry Pi Device:** Select **Raspberry Pi 5**
2. **Operating System:** Select **Use custom**, then select the extracted QNX OS image file
3. **Storage:** Select the microSD card you want to flash

Click **NEXT**.

Select **YES** to confirm that the SD card can be erased and begin flashing.

Wait for the writing process to complete. Raspberry Pi Imager will eject the SD card when it is finished.

---
## 3. Configure Wi-Fi on the SD Card

After Raspberry Pi Imager finishes writing the image, open the SD card's **boot partition** in File Explorer.

Locate the following file:

```text
wpa_supplicant.conf
```

Open the file in a text editor and use the following format:

```text
network={
    ssid="UW-Lab"
    key_mgmt=WPA-PSK
    psk="<Wi-Fi password>"
}
```

Replace `<Wi-Fi password>` with the password provided for the workshop.

Save the file.

## 4. Boot the Raspberry Pi

After flashing is complete:

1. Remove the microSD card from the computer.
2. Insert it into the Raspberry Pi 5.
3. Connect a monitor.
4. Connect a keyboard.
5. Connect the Raspberry Pi to power.
6. Wait for QNX to finish booting.

The default QNX account is:

```text
Username: qnxuser
Password: qnxuser
```

---

## 5. Configure a Unique Wi-Fi MAC Address

Multiple Raspberry Pis flashed with the same QNX image may initially use the same Wi-Fi MAC address.

If multiple Raspberry Pis use the same MAC address, they may receive the same IP address or experience network conflicts.

Each Raspberry Pi should therefore be assigned a unique Wi-Fi MAC address.

Each Raspberry Pi used for the workshop has a number written on its case. Use this Pi number when assigning its MAC address so that the address is easy to identify and remains consistent.

Use the Pi number written on the case as the last part of the MAC address.

For example:

```text
Pi 3 → 02:00:00:00:00:03
Pi 7 → 02:00:00:00:00:07
```

Open the Wi-Fi firmware configuration file:

```bash
sudo vi /etc/wifi/firmware/brcmfmac43455-sdio.raspberrypi,5-model-b.txt
```

Find the active `macaddr` line:

```text
macaddr=b8:27:eb:74:f2:6c
```

Move the cursor to the beginning of this line and press:

```text
cc
```

This will delete the current line and enter Insert mode.

Type the new MAC address using the number written on the Raspberry Pi case:

```text
macaddr=02:00:00:00:00:XX
```

Replace `XX` with the Pi number.

For example, for **Pi 3**:

```text
macaddr=02:00:00:00:00:03
```

When finished, press:

```text
Esc
```

To save the changes and exit, enter:

```text
:wq
```

To exit without saving, enter:

```text
:q!
```

Each Raspberry Pi must use a different MAC address!

---

## 6. Reboot the Raspberry Pi

After changing the MAC address, reboot the Raspberry Pi:

```bash
sudo shutdown -S reboot
```

Wait for QNX to boot again.

---

## 7. Check the Raspberry Pi IP Address

After the Raspberry Pi finishes rebooting, run:

```bash
ifconfig bcm0
```

Look for the following fields:

```text
ether
inet
status
```

For example:

```text
ether 02:00:00:00:00:01
inet 10.37.72.42
status: associated
```

Confirm that:

- `ether` shows the unique MAC address assigned to this Raspberry Pi.
- `status` shows `associated`.
- `inet` shows the Raspberry Pi's current IP address.

Record the IP address.

You will use this IP address later for SSH and deployment.

After confirming the Raspberry Pi's current IP address, print the IP address on a label and attach it to the Raspberry Pi case.

For example:

```text
10.37.72.42
```

Make sure the label matches the correct Raspberry Pi.
