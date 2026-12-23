<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/../server/auth.php";
require_once __DIR__ . "/../server/live_value.php";

// returns the last value of a probe and when it arrived, as value#time
$val = live_value($_GET["id"], $_GET["port"], "data");
$date = date_create(live_value($_GET["id"], $_GET["port"], "time"));
$time = $val !== "" && $date ? date_format($date, 'd-m-Y H:i:s') : "";

if (strpos($val, "x") !== false) { // more values in one reading: the average
	$arrayVal = array_map("floatval", explode("x", $val));
	$val = array_sum($arrayVal) / count($arrayVal);
}
echo $val . "#" . $time;
?>
