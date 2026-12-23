<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

define("REDGRID_PUBLIC", true);
require_once __DIR__ . "/db_connection.php";
require_once __DIR__ . "/mailer.php";

function answer($message, $page)
{
	echo "<script>alert(" . json_encode($message, JSON_HEX_TAG) . "); window.location.href = '../" . $page . "';</script>";
	exit;
}

if (redgrid_config("registration") !== "on")
	answer("Registration is closed: ask an administrator for an account", "login.html");

$nickname = isset($_POST['nickname']) ? trim((string) $_POST['nickname']) : "";
$password = isset($_POST['password']) ? (string) $_POST['password'] : "";
$email = isset($_POST['Email']) ? (string) $_POST['Email'] : "";

if (!preg_match('/^[\p{L}\p{N} ._-]{3,50}$/u', $nickname))
	answer("The name must have 3 to 50 letters, digits, spaces, dots or dashes", "registration.html");
if (strlen($password) < 8)
	answer("The password must have at least 8 characters", "registration.html");
if (!filter_var($email, FILTER_VALIDATE_EMAIL))
	answer("The e-mail address is not valid", "registration.html");

$result = mysqli_query($conn, "SELECT name FROM users WHERE name='" . db_escape($nickname) . "'");
if (mysqli_num_rows($result) != 0)
	answer("User name already taken", "registration.html");

$code = bin2hex(random_bytes(16));
$text = "Welcome,\r\nto confirm your registration open the following link:\r\n\r\n"
	. rtrim(redgrid_config("url"), "/") . "/server/activate_user.php?key=" . $code;

$error = send_mail($email, "redGrid registration", $text);
if ($error !== "") {
	error_log("redGrid registration e-mail: " . $error);
	answer("The confirmation e-mail could not be sent, try again later", "registration.html");
}

mysqli_query($conn, "INSERT INTO users (name, password, kind, email, key_control, verified) VALUES ('" . db_escape($nickname)
	. "', '" . db_escape(password_hash($password, PASSWORD_DEFAULT)) . "', 'standard', '" . db_escape($email) . "', '" . db_escape($code) . "', '0')");

answer("Thank you for registering! You will soon receive an e-mail with the link to confirm your registration", "login.html");
?>
