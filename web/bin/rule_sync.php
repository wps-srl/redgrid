<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Used by sync_action.
 *
 * php rule_sync.php address NODE   prints the address of a gateway, or of the one it is connected to
 * php rule_sync.php done RULE      records that a rule has reached its gateway
 */

require_once __DIR__ . "/../server/db_connection.php";

if ($argc != 3)
	exit(1);

if ($argv[1] === "done")
	mysqli_query($conn, "update rules set sync='yes' where id=" . db_number($argv[2]));
else {
	$row = mysqli_fetch_assoc(mysqli_query($conn, "select n.ip_address, p.ip_address as parent from nodes n
		left join node_tree t on t.child_code=n.node_id left join nodes p on p.node_id=t.parent_code and p.kind<>'server'
		where n.node_id='" . db_escape($argv[2]) . "'"));
	foreach (array("ip_address", "parent") as $field)
		if ($row && filter_var((string) $row[$field], FILTER_VALIDATE_IP)) {
			echo $row[$field];
			exit(0);
		}
	exit(1);
}
?>
