<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

define("REDGRID_PUBLIC", true);
require_once __DIR__ . "/db_connection.php";

$nickname = isset($_POST['nickname']) ? (string) $_POST['nickname'] : "";
$password = isset($_POST['password']) ? (string) $_POST['password'] : "";

$result = mysqli_query($conn, "SELECT name, password, email, kind FROM users WHERE name='" . db_escape($nickname) . "' AND verified='1'");
$user = mysqli_fetch_assoc($result);

// a fake hash keeps the answer time the same when the user does not exist
$hash = $user ? $user['password'] : '$2y$10$CCtJTVNPOjWcc9SOfaNApObf..NhNVAGZQNl96yp0qvPnDAB9oHkS';

if (password_verify($password, $hash) && $user) {
	session_regenerate_id(true);
	$_SESSION['nickname'] = $user['name'];
	$_SESSION['email'] = $user['email'];
	$_SESSION['userType'] = $user['kind'];
	header('Location: ../home.php');
	exit;
}

sleep(1); // slows down who tries many passwords
?>
<script>
	alert("Wrong credentials, or e-mail not confirmed");
	window.location.href = "../login.html";
</script>
