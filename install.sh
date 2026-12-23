#!/bin/sh
# SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
# SPDX-License-Identifier: EUPL-1.2
#
# usage: install.sh gateway | server
# Existing configuration files and data are never overwritten.
set -e
cd "$(dirname "$0")"
GATEWAY_DIR=/opt/redGrid
WEB_DIR=/var/www/html/redGrid
WEB_USER=${WEB_USER:-www-data}

need() { [ -x "$1" ] || { echo "$1 is missing: run sh build.sh first"; exit 1; }; }
units() { [ -d /etc/systemd/system ] && install -m 644 "$1"/* /etc/systemd/system/ || true; }
keep() { [ -e "$2" ] || cp "$1" "$2"; }

case "$1" in
gateway)
	need build/bin/store_srv
	command -v sqlite3 >/dev/null || { echo "sqlite3 is missing"; exit 1; }
	umask 027
	mkdir -p $GATEWAY_DIR/bin $GATEWAY_DIR/config/examples $GATEWAY_DIR/log $GATEWAY_DIR/store/csv \
		$GATEWAY_DIR/store/sqlite $GATEWAY_DIR/store/shm/reads $GATEWAY_DIR/store/shm/writes $GATEWAY_DIR/store/shm/send
	for dir in gateway/src/*/; do
		name=$(basename "$dir")
		[ -x "build/bin/$name" ] && install -m 755 "build/bin/$name" $GATEWAY_DIR/bin/
		for example in "$dir"*.example; do
			[ -f "$example" ] && cp "$example" "$GATEWAY_DIR/config/examples/$name-$(basename "$example" .example)"
		done
	done
	for script in gateway/scripts/redgrid gateway/scripts/start_*; do
		install -m 755 "$script" $GATEWAY_DIR/
	done
	keep gateway/scripts/GLOBAL.ini.example $GATEWAY_DIR/config/GLOBAL.ini
	keep gateway/scripts/INSTANT.ini.example $GATEWAY_DIR/config/INSTANT.ini
	[ -e $GATEWAY_DIR/store/sqlite/node_db ] || sqlite3 $GATEWAY_DIR/store/sqlite/node_db < sql/gateway_schema.sql
	units gateway/systemd
	echo "Gateway installed in $GATEWAY_DIR. Now edit $GATEWAY_DIR/config/GLOBAL.ini"
	;;
server)
	need build/bin/socket_server
	mkdir -p $WEB_DIR
	cp -r web/. $WEB_DIR/
	mkdir -p $WEB_DIR/bin/cmd $WEB_DIR/bin/jsonData
	for program in socket_server store_service node_controller sharedMemoryReader; do
		[ -x build/bin/$program ] && install -m 755 build/bin/$program $WEB_DIR/bin/
	done
	install -m 755 build/bin/cmd/* $WEB_DIR/bin/cmd/
	keep server/config/serverAddress.txt.example $WEB_DIR/bin/serverAddress.txt
	keep server/config/dbParameters.example $WEB_DIR/bin/cmd/dbParameters
	keep server/config/shmParameters.example $WEB_DIR/bin/cmd/shmParameters
	for example in $WEB_DIR/store/*.example; do keep "$example" "${example%.example}"; done
	chmod 600 $WEB_DIR/bin/cmd/dbParameters $WEB_DIR/store/*.ini
	# socket_server and the web server use the same user: root is never needed
	if id "$WEB_USER" >/dev/null 2>&1; then
		chown "$WEB_USER" $WEB_DIR/bin/cmd/dbParameters $WEB_DIR/bin/jsonData
		chown -R "$WEB_USER" $WEB_DIR/store
	fi
	units server/systemd
	echo "Server installed in $WEB_DIR. Next steps: docs/installation.md"
	;;
*)
	echo "usage: $0 gateway|server"
	exit 1
	;;
esac
