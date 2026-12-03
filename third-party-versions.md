# Pinned third-party versions — LalandeOS fork

These are the versions the first compile must use. Bump only by
editing this file and the matching references below.

| Component | Pinned version | Source |
| --- | --- | --- |
| ESP-IDF | v5.5.6 | https://github.com/espressif/esp-idf/releases/tag/v5.5.6 |
| WAMR (WebAssembly Micro Runtime) | WAMR-2.4.5 | https://github.com/wasm-micro-runtime/wasm-micro-runtime/releases/tag/WAMR-2.4.5 |

WAMR is not yet integrated into this fork — no WAMR code is vendored
here. When the WASM application layer is added, it must use
WAMR-2.4.5 (or later), never an earlier tag.

## Security fixes carried by these versions (verified 2026-12-02)

| CVE | Component | Severity | Fix in |
| --- | --- | --- | --- |
| CVE-2026-113780 | ESP-IDF ESP-TEE trap entry (`esp_tee_vectors_plic.S` / `_clic.S`) | Critical, CVSS 9.3 | ESP-IDF 5.5.6 |
| CVE-2026-113783 | ESP-IDF lwIP DNS cached-lookup overflow (`dns.c`) | High, CVSS 7.4 | ESP-IDF 5.5.6 |
| CVE-2026-54914 | WAMR `wasi_poll_oneoff` heap overflow | High, CVSS 8.3 | WAMR 2.4.5 |

Notes:

- CVE-2026-113780 affects ESP32-C5/C6/C61/H2 (TEE), not the ESP32-S3
  target of this fork — the 5.5.6 bump still carries the fix.
- CVE-2026-113783 affects any ESP-IDF build using lwIP DNS with
  `CONFIG_LWIP_DNS_MAX_HOST_IP > 1`; the S3 Wi-Fi path uses it.
- WAMR 2.4.5 also fixes CVE-2026-54912 (fast-interp loader,
  CVSS 8.8) and CVE-2026-54913 (ref.null uninitialized memory,
  CVSS 6.9).

## Where the versions are referenced in this tree

- ESP-IDF: `.devcontainer/devcontainer.json` (`IDF_VERSION`),
  `.devcontainer/Dockerfile` (`ARG IDF_VERSION`), `OPERATIONS.md` §1.
- WAMR: this file only, until the runtime is integrated.
