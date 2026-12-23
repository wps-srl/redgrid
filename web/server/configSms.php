<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/auth.php";
require_administrator();

$file = __DIR__ . "/../store/smsConfig.ini";
$values = @parse_ini_file($file, false, INI_SCANNER_RAW) ?: array();

foreach (array("USERNAME" => "u", "PASSWORD" => "p", "SERVICE" => "s") as $name => $parameter) {
	$value = isset($_POST[$parameter]) ? (string) $_POST[$parameter] : "";
	if (preg_match('/["\r\n]/', $value))
		exit("Quotes and new lines are not allowed");
	$values[$name] = $value;
}

$text = "";
foreach ($values as $name => $value) // the other settings of the file are kept
	$text .= $name . '="' . $value . "\"\n";

echo file_put_contents($file, $text) === false ? "The file cannot be written" : "ok";
?>
