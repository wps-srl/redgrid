<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

define("REDGRID_PUBLIC", true);
require_once __DIR__ . "/db_connection.php";

$code = isset($_GET['key']) ? (string) $_GET['key'] : "";
$message = "This link is not valid";

// confirmed users have an empty code, which must never match
if (preg_match('/^[0-9a-f]{32}$/', $code)) {
	mysqli_query($conn, "UPDATE users SET verified='1', key_control='' WHERE key_control='" . db_escape($code) . "'");
	if (mysqli_affected_rows($conn) == 1)
		$message = "Registration confirmed! You can now log in";
}
?>
<script>
	alert("<?php echo $message; ?>");
	window.location.href = "../login.html";
</script>
