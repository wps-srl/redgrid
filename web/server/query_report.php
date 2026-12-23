<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Creates the file with the readings chosen in the report page and returns its address.
 */

require_once __DIR__ . "/db_connection.php";

function parameter($name)
{
	return isset($_POST[$name]) ? (string) $_POST[$name] : "";
}

$from = parameter("f");
$to = parameter("t") !== "" ? parameter("t") : $from;
$node = parameter("group");
$port = parameter("reading");
$format = parameter("rFormat") === "txt" ? "txt" : "csv";

foreach (array($from, $to) as $day)
	if (!preg_match('/^\d{4}-\d{2}-\d{2}$/', $day)) {
		http_response_code(400);
		exit("The dates are not valid");
	}

$query = "SELECT s.node_code, p.name, s.port, s.measurement, s.inserted_at
	FROM signals s LEFT JOIN probe p ON p.node_code=s.node_code AND p.port_name=s.port
	WHERE s.inserted_at >= '" . db_escape($from) . " 00:00:00' AND s.inserted_at <= '" . db_escape($to) . " 23:59:59'";
if ($node !== "" && $node !== "none")
	$query .= " AND s.node_code='" . db_escape($node) . "'";
if ($port !== "" && $port !== "none")
	$query .= " AND s.port='" . db_escape($port) . "'";
$result = mysqli_query($conn, $query . " ORDER BY s.node_code, s.port, s.inserted_at");

// the random part keeps the file private: only who asked for it knows the address
$name = substr(preg_replace('/[^A-Za-z0-9_-]/', "", parameter("nFile")), 0, 60);
$path = "store/csv/" . ($name !== "" ? $name : "report") . "_" . bin2hex(random_bytes(8)) . "." . $format;

$file = fopen(__DIR__ . "/../" . $path, "w");
fwrite($file, "#Report created by redGrid\n\n#History from $from to $to\n\n#node;reading;value;date\n\n");
while ($row = mysqli_fetch_assoc($result)) {
	// a name that starts like a formula would be run by spreadsheets
	$reading = preg_replace('/^[=+@-]/', "'$0", str_replace(array(";", "\r", "\n"), " ", $row["name"] !== null ? $row["name"] : $row["port"]));
	fwrite($file, $row["node_code"] . ";" . $reading . ";" . round($row["measurement"], 2) . ";" . $row["inserted_at"] . "\n");
}
fclose($file);
echo $path;
?>
