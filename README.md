<!--
SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
SPDX-License-Identifier: EUPL-1.2
-->
# redGrid

redGrid collects data from industrial devices and meters, stores it and shows it on the web. A small Linux gateway, close to the machines, speaks their protocols; a server receives the readings of many gateways.

It was developed by WPS S.R.L. (Italy) from 2010 and used in industrial installations. It is now being prepared for release as free software.

> **Status: under revision.** The code was cleaned up in 2026 and tested with simulated devices only. Read [docs/known-issues.md](docs/known-issues.md) before using it, and keep it on a trusted network.

## How it works

```
 devices            gateway (C, one process per protocol)              server
                 +------------------------------------------+     +----------------------+
 Modbus RTU/TCP  |  mb_rtu_srv  mb_tcp_srv  opcua_srv ...   |     | socket_server (C++)  |
 OPC UA       -->|            |                             |     |    |                 |
 IEC 62056       |            v                             | JSON|    v                 |
 scales, ...     |      shared memory --> store_srv --------+---->|  MariaDB/MySQL       |
                 |            |               |             | TCP |    ^                 |
                 |      rule_service     SQLite, queue      |     |  web interface, API  |
                 +------------------------------------------+     +----------------------+
```

- Each protocol service reads its devices and writes the values to shared memory. A problem with one protocol does not stop the others.
- `store_srv` saves the readings in SQLite and sends them to the server. When the server or its database cannot be reached, readings wait in a queue on disk and are sent later.
- Commands go the opposite way: `shm_srv` puts a value in shared memory and the protocol service writes it to the device.

| Service | Purpose |
|---|---|
| `mb_rtu_srv`, `mb_tcp_srv` | Modbus RTU and TCP, read and write |
| `opcua_srv` | OPC UA client, read and write |
| `iec62056_srv` | electricity meters with an optical or serial port |
| `aurora_srv` | Aurora solar inverters, through an external program |
| `weigher_srv`, `vision_srv`, `printer_srv` | devices with a text protocol over TCP |
| `virtual_srv`, `i_meter` | values computed from other readings |
| `store_srv`, `realtime_srv` | storage, and live values for the server |
| `com_srv` | answers requests for values over TCP |
| `rule_service` | conditions, alarms and actions |
| `distribution_srv`, `remote_srv` | exchange of values between gateways |
| `shm_srv` | reads and writes shared memory from the command line |

## Build

On Debian 12, Ubuntu 24.04 or later:

```sh
sudo apt install build-essential cmake git pkg-config python3 \
     libmodbus-dev libsqlite3-dev libmariadb-dev
sh build.sh
```

The programs are created in `build/bin`. To install and configure them, follow [docs/installation.md](docs/installation.md).

## Repository

| Folder | Content |
|---|---|
| `gateway/` | gateway services, with an example configuration each, and start scripts |
| `server/` | programs that receive and process the data |
| `web/` | web interface and HTTP API (PHP 8) |
| `sql/` | database schemas |
| `third_party/`, `web/plugins/` | code of other projects, under their own licences |
| `docs/` | installation and known issues; run `doxygen` for a reference of the C and C++ code |

## Licence

EUPL-1.2, see [LICENSE](LICENSE). Some files have a different licence: `gateway/src/iec62056_srv/cSerial.c` and `cSerial.h` come from pvbrowser and are under the LGPL. [REUSE.toml](REUSE.toml) and the header of each file tell which licence applies.
