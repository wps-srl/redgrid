<!--
SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
SPDX-License-Identifier: EUPL-1.2
-->
# Installation

Build first, as explained in the [README](../README.md). The paths are fixed: the gateway lives in `/opt/redGrid` and the server in `/var/www/html/redGrid`. Both can run on the same machine.

Running `install.sh` again updates the programs and keeps your configuration and data.

## Server

```sh
sudo apt install apache2 libapache2-mod-php php-mysql php-mbstring mariadb-server
sudo sh install.sh server
```

1. **Database.** Choose a password and use it below in place of `CHANGE_ME`:

   ```sh
   sudo mariadb -e "CREATE DATABASE redgrid;
     CREATE USER redgrid_user@localhost IDENTIFIED BY 'CHANGE_ME';
     GRANT ALL ON redgrid.* TO redgrid_user@localhost"
   sudo mariadb redgrid < sql/server_schema.sql
   ```

2. **Password.** Write it in `store/config.ini` and in the last line of `bin/cmd/dbParameters`, both under `/var/www/html/redGrid`.

3. **Web server.** Copy `docs/apache.conf.example` to `/etc/apache2/conf-available/redgrid.conf`, replace the address range with your network, then:

   ```sh
   sudo a2enconf redgrid && sudo systemctl reload apache2
   ```

   Do not skip this step: the `store` folder holds the database password and must not be served. With another web server, block `store` (except `store/csv`) and `bin` in the same way.

4. **First administrator.** The command asks for the password. Run it again to change it:

   ```sh
   sudo php /var/www/html/redGrid/bin/create_user.php admin admin@example.org administrator
   ```

   Administrators can change nodes, rules and settings; `standard` users can only look.

5. **Start the receiver.** The port is the first line of `bin/serverAddress.txt`, 5040 by default. Open it only to the gateways:

   ```sh
   sudo systemctl daemon-reload
   sudo systemctl enable --now redgrid-server
   ```

   It runs as `www-data`, the user of the web server: with another user, live values cannot be read. Without systemd, start `./socket_server` from its folder as that user.

The interface is at `http://<server>/redGrid/`.

### Optional settings

In `/var/www/html/redGrid/store/config.ini`:

| Key | Meaning |
|---|---|
| `url` | address of the site, used in the e-mails and in the rules sent to the gateways |
| `registration` | `on` lets anyone who can open the site ask for a `standard` account, confirmed by e-mail |
| `api_key` | lets other programs read `api/get_*` with the header `X-Api-Key`. Use a long random text |
| `google_maps_key` | shows the maps |
| `vpn_lookup_url` | web service that gives the address of a gateway from its VPN name, used by `bin/check_ip.php` |

**Alarms by e-mail and SMS.** Fill in `store/mailConfig.ini` (and `store/smsConfig.ini`), then `sudo systemctl enable --now redgrid-alarms.timer`. Who receives them is in the tables `event_users` and `event_user_rules`, which have no page yet.

**Rules sent to the gateways.** `bin/sync_action` copies with SSH the rules written in the web interface. It needs a key accepted by the gateways and their addresses in `nodes.ip_address`.

## Gateway

```sh
sudo apt install sqlite3 iputils-ping psmisc
sudo sh install.sh gateway
```

1. **General settings**, in `/opt/redGrid/config/GLOBAL.ini`:

   | Key | Meaning |
   |---|---|
   | `ID_NODE` | identifier of the gateway, 12 hexadecimal digits (normally its MAC address) |
   | `IP_SERVER`, `PORT_SERVER` | address of the server. It must answer to `ping` |
   | `STORE` | 0 nothing, 1 local database, 2 server, 3 both |
   | `ACQUISITION_TIMER` | seconds between readings |
   | `STORE_TIMER` | seconds between stored values |
   | `REALTIME_TIMER` | seconds between live values sent to the server |

2. **Devices.** Copy an example from `config/examples` to `config`. The start of the name tells which service uses the file:

   | Service | File name |
   |---|---|
   | `mb_rtu_srv` | `C_MB_RTU*` |
   | `mb_tcp_srv` | `C_MB_TCP*` |
   | `opcua_srv` | `C_OPCUA*` |
   | `iec62056_srv` | `C_IEC*` |
   | `aurora_srv` | `C_AURORA*` |
   | `weigher_srv` | `C_WEIGHER*` |

   Give each file its own `SHM_READ_PATH` and `SHM_WRITE_PATH`, in `/opt/redGrid/store/shm/reads` and `/opt/redGrid/store/shm/writes`. The services not listed here have no start script yet and must be started by hand, except the rules.

   **Rules.** Each file `config/C_RULE*` holds conditions and what to do when they are met: see the example. Set `RULE=1` in `GLOBAL.ini` to start them.

3. **Try one service** before starting everything. `noloop` reads once and exits:

   ```sh
   cd /opt/redGrid
   sudo ./bin/mb_tcp_srv config/C_MB_TCP_example.ini noloop
   sudo ./bin/shm_srv store/shm/reads/<file> r <PORT>
   ```

4. **Start and stop:**

   ```sh
   sudo /opt/redGrid/redgrid start
   sudo /opt/redGrid/redgrid stop
   ```

   To start it with the machine: `sudo systemctl enable redgrid-gateway`.

## Writing to a device

A write needs a `[Rn]` section with `FUN=2` (`FUN=5`, `6` or, for TCP only, `16` for Modbus). Once the service has run at least once:

```sh
sudo ./bin/shm_srv store/shm/writes/<file> w <PORT> <value>
```

The value is sent at the next cycle of the service. **Try it first on a device where a wrong value does no harm.**
