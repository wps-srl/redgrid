-- SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
-- SPDX-License-Identifier: EUPL-1.2

CREATE TABLE "tab_event" (
	`id`	INTEGER PRIMARY KEY AUTOINCREMENT,
	`label`	TEXT NOT NULL,
	`uid_list`	TEXT NOT NULL DEFAULT '0',
	`type`	TEXT NOT NULL DEFAULT '0',
	`description`	TEXT NOT NULL DEFAULT '0',
	`insdate`	NUMERIC NOT NULL,
	`notify`	TEXT NOT NULL,
	`state`	TEXT NOT NULL,
	`sendto`	TEXT NOT NULL,
	`sent`	TEXT NOT NULL DEFAULT 'no',
	`sentServer`	TEXT
);

CREATE TABLE "tab_production" (
	`id`	INTEGER PRIMARY KEY AUTOINCREMENT,
	`port`	INTEGER NOT NULL,
	`value`	TEXT NOT NULL,
	`insdate`	NUMERIC NOT NULL,
	`sentServer`	TEXT
);

