<!--
SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
SPDX-License-Identifier: EUPL-1.2
-->
# Known issues

## Security

- **No encryption or authentication between gateway and server.** Anyone who can reach port 5040 can send false data. Use a VPN or a firewall.
- **Old browser libraries**: jQuery 2.1.4, Bootstrap 3 and other plugins of the same period, some with published vulnerabilities.
- **The gateway code uses fixed size buffers** without checks in many places: configuration files and devices must be trusted.
- There is no limit to the login attempts, only a delay.
- Exported reports stay in `store/csv` until they are deleted. Who knows the address of one, which has a random part, can download it without logging in.

## Not finished

- There is no page to manage users, nor who receives the alarms.
- `aurora_srv` needs a separate program by Curtis Blank, which has its own licence and is not included.
- **Rules created in the Rules page do not reach the gateways.** They are saved on the server and queued in the table `actions`, but no gateway service reads that queue. Rules created with `api/set_rule_new.php` become files that `bin/sync_action` copies to the gateways.
- `printer_srv`, `vision_srv` and other services have no start script.
- The SMS function follows the HTTP service used by the first versions (Skebby), which may not exist any more.
- The offline alarm (`node_controller`) needs a service that knows the addresses of the gateways, see `vpn_lookup_url`.

## Limits

- The server database stores numbers only. Text readings, such as a machine state from OPC UA, are kept on the gateway and refused by the server.
- Modbus RTU writes one register or coil at a time, whole numbers only, without `CORR` and `OFFSET`.
- A failed Modbus TCP write is not reported or repeated.
- `opcua_srv` needs open62541 1.2: the programming interface changed in later versions.
- Installation paths are fixed.
- Older installations cannot be updated: names in the database, configuration keys and passwords have changed.

## Tested so far

With simulated devices and test servers: the path from a Modbus TCP device to the web API, with the server or the database stopped and restarted; OPC UA; Modbus RTU; weighing, vision and printer services; login, users, tree, rules, reports, e-mails and SMS; an alarm raised and cleared by `rule_service` through `com_srv`, up to the server database. Hostile values were sent to every web page and to the receiver.

**Nothing has been tested on real devices since the 2026 changes.** These have only been compiled or checked for syntax: `iec62056_srv`, `aurora_srv`, `virtual_srv`, `i_meter`, `distribution_srv`, `remote_srv`, `store_service`, `sync_action`, `check_ip.php`, the maps and the systemd units.
