<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/../server/auth.php";
require_once __DIR__ . "/../server/live_value.php";

// returns the last value of a probe, 0 when it is unknown
$val = live_value($_GET["id"], $_GET["port"], "data");

if (strpos($val, "x") !== false) { // more values in one reading
	$arrayVal = explode("x", $val);
	echo $arrayVal[1];
} else
	echo is_numeric($val) ? $val : 0;
?>
