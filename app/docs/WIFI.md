# Wi-Fi

DEVICE SETTINGS > WI-FI joins one wireless network (WPA / WPA2 personal, or open) and takes an
address from it by DHCP.

## Using it

- WI-FI ON turns the radio on. The networks in range are listed under it, strongest first, with
  their signal; secured ones carry a padlock.
- Enter on a secured network opens the password keyboard: the D-pad moves, Enter types the key.
  The wide keys below switch pages (small letters, capitals, symbols), type a space, delete, and
  OK. OK needs at least 8 characters; Cancel leaves without joining.
- Enter on an open network joins it at once.
- The card at the top shows the network in use: its address and signal once joined, or JOINING,
  GETTING AN ADDRESS, WRONG PASSWORD, NOT IN RANGE.
- Enter on the network in use leaves and forgets it.
- The Brick rejoins its network whenever Wi-Fi is on, at every start.
- WEP, enterprise (802.1X) and WPA3-only networks are listed but not offered.

## How it runs

- `src/wifi.*`. The XR829's Wi-Fi half is the stock BSP driver: `xradio_mac`, `xradio_core`,
  `xradio_wlan`, loaded by the app with `finit_module`. Each load runs in a mount namespace of its
  own in which the firmware folder sits at `/lib/firmware`, and the kernel's firmware search path
  (`/sys/module/firmware_class/parameters/path`, a runtime setting gone at the next boot) points
  at it too, for firmware loaded later from a work queue. `firmware/lib/firmware -> ..` covers the
  driver's absolute firmware names on that path.
- The stock `wpa_supplicant` (with `libnl-tiny.so` beside it) associates, driven through its
  control socket in `/tmp/amalthea-wifi` (ADD_NETWORK, SET_NETWORK, SELECT_NETWORK, SCAN,
  SCAN_RESULTS, STATUS, SIGNAL_POLL). It ends with the app (parent-death signal). Its output:
  `/tmp/amalthea-wifi.log`.
- DHCP is the app's own client (RFC 2131 over a UDP socket bound to `wlan0`, asking for broadcast
  replies), renewing at T1 and starting over on a NAK or at expiry. The address, netmask and
  default route are set with ioctls.
- The radio thread runs at nice 5; scans happen every 6 s while the WI-FI page is open, every 20 s
  otherwise until joined.
- Settings: `wifi.amalthea` beside the device settings (`AMWF1`, the name and passphrase as hex),
  mode 0600. Never in a session, never in the session backups.
- Files on the Brick: `/mnt/UDISK/amalthea-linux/app/wifi/` (the three modules, `wpa_supplicant`,
  `libnl-tiny.so`, `firmware/*_xr829.bin`), copied from the donor image by `tools/deploy_brick.py`.

## Limits

- The read-only root has no `/etc/resolv.conf`, so programs cannot look up names yet; the DNS
  servers DHCP gives are kept by the app. A feature that needs names will need that file (a root
  change) or its own resolver.
- One network is remembered at a time.
