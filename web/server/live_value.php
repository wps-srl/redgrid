<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Reads the live values that the gateways send, from shared memory.
 */

/** Returns "data" (the value) or "time" (when it arrived) of a probe, "" if it is unknown. */
function live_value($node, $port, $what)
{
	$root = realpath(__DIR__ . "/..");
	$memory = $root . "/store/shm/" . $node . "_" . $port;

	if (!preg_match('/^[A-Za-z0-9_.-]{1,64}$/', $node . "_" . $port) || !is_file($memory))
		return "";

	$command = array($root . "/bin/sharedMemoryReader", $memory, $root . "/store/shm/mb_vm.mbx", "65536", $what);
	return trim((string) exec(implode(" ", array_map("escapeshellarg", $command))));
}
?>
