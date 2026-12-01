# Updates over Wi-Fi

When the Brick reaches the home screen with Wi-Fi joined, it looks once (per start) for a newer
build. If there is one, a dialog shows the installed build and the new one with its release date:
YES downloads it and restarts the appliance (blank and stopped, as every start); NO closes the
dialog until the next start. DEVICE SETTINGS shows the installed build and its release date.

## What a release carries

Next to the installer archive (`tools/make_release.sh`), `tools/make_update.sh` in the public
repository adds:

| Asset | What |
|---|---|
| `amalthea-<build>-app` | the appliance binary |
| `update.json` | `build`, `date`, `app` (the binary's address), `size`, `sha256`, `root` (SHA-256 of the root image it runs on) |
| `update.json.sig` | ECDSA P-256 over SHA-256 of `update.json`, by the release key |

The Brick reads `update.json` and `update.json.sig` from
`github.com/nzimas/amalthea/releases/latest/download/`, so the latest release always answers.

## How the Brick checks and installs

- `src/updater.*`. Names are looked up with the DNS servers DHCP gave (the root has no resolver
  configuration); HTTPS is Mbed TLS 2.28 (`third_party/mbedtls`), redirects followed.
- The server is not authenticated by certificate (the Brick has no certificate store). Authenticity
  comes from the signature: the manifest must verify against the release key's public half, built
  into the appliance, and the binary must match the manifest's size and SHA-256.
- A build whose `root` differs from `/mnt/UDISK/amalthea-linux/installed-root.sha256` (written by
  the installer) needs the installer: the dialog says so and offers only OK.
- Installing writes `app/amalthea.download` beside the running binary, checks it, renames it over
  `app/amalthea` and ends the appliance; the root supervisor starts the new binary, and runs the
  built-in one instead if it fails to start three times. Sessions are not touched.

## The release key

The private key lives on the release computer only (`~/.amalthea/update-signing-key.pem`, mode
0600, outside every repository). Losing it means builds can no longer be offered over Wi-Fi until
an installer build carries a new public key.
